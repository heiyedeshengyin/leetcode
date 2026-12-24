#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Fetch and normalize LeetCode China (leetcode.cn) problems 1-500.

Usage (run from anywhere):
    python3 scripts/fetch_data.py                 # fetch missing raw data, then normalize
    python3 scripts/fetch_data.py --refresh-catalog
    python3 scripts/fetch_data.py --refresh-details
    python3 scripts/fetch_data.py --cache-only    # never touch the network

Raw cache layout (safe to keep in git / re-normalize offline):
    data/raw/catalog.json              raw GET https://leetcode.cn/api/problems/all/
    data/raw/questions/0001.json       raw GraphQL response for question 1
    data/raw/failures.json             ids that failed during the last run

Normalized output:
    data/problems.json                 only written when all 500 questions are available
    data/problems.partial.json         written instead when some questions are missing

Design notes
------------
* Requests are polite: at most 4 concurrent workers, a small random delay before
  every request, exponential backoff on failures and Retry-After support.
* Each GraphQL response is cached immediately (atomic write), so an interrupted
  run resumes from the cache and never loses completed questions.
* Missing data is never invented:
    - paid-only questions keep contentHtml=null (the CN API really returns null);
    - database / shell questions have no C++ snippet and signatureAvailable=false;
    - metaData is kept exactly as returned (parsed JSON) or null;
    - examples are only exposed when the content parser is confident. Otherwise
      `examples` stays [] and `examplesStatus` explains why.
* `exampleAlignment` records how well parsed content examples line up with the
  official `jsonExampleTestcases` (matched / count-mismatch / value-mismatch /
  unverified / no-content / no-testcases / not-applicable).
"""

from __future__ import annotations

import argparse
import json
import os
import random
import re
import sys
import threading
import time
import urllib.error
import urllib.request
from concurrent.futures import ThreadPoolExecutor, as_completed
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
RAW_DIR = DATA_DIR / "raw"
QUESTION_DIR = RAW_DIR / "questions"
CATALOG_CACHE = RAW_DIR / "catalog.json"
FAILURES_CACHE = RAW_DIR / "failures.json"
PROBLEMS_JSON = DATA_DIR / "problems.json"
PARTIAL_JSON = DATA_DIR / "problems.partial.json"

CATALOG_URL = "https://leetcode.cn/api/problems/all/"
GRAPHQL_URL = "https://leetcode.cn/graphql/"
USER_AGENT = (
    "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 "
    "(KHTML, like Gecko) Chrome/125.0.0.0 Safari/537.36"
)
TARGET_IDS = list(range(1, 501))
MAX_WORKERS = 4

GRAPHQL_QUERY = """query questionData($titleSlug: String!) {
  question(titleSlug: $titleSlug) {
    questionId
    questionFrontendId
    title
    titleSlug
    translatedTitle
    difficulty
    content
    translatedContent
    exampleTestcases
    jsonExampleTestcases
    sampleTestCase
    metaData
    hints
    isPaidOnly
    enableRunCode
    enableTestMode
    judgeType
    status
    categoryTitle
    topicTags { name slug translatedName }
    codeSnippets { lang langSlug code }
  }
}"""

DIFFICULTY_ZH = {"Easy": "简单", "Medium": "中等", "Hard": "困难"}
CATALOG_DIFFICULTY_BY_LEVEL = {1: "Easy", 2: "Medium", 3: "Hard"}
CATEGORY_TO_TYPE = {
    "Algorithms": "algorithm",
    "Database": "database",
    "Shell": "shell",
}

_log_lock = threading.Lock()


def log(message: str) -> None:
    with _log_lock:
        print(f"[{time.strftime('%H:%M:%S')}] {message}", flush=True)


def now_iso() -> str:
    return datetime.now(timezone.utc).replace(microsecond=0).isoformat().replace("+00:00", "Z")


def mtime_iso(path: Path) -> Optional[str]:
    try:
        return datetime.fromtimestamp(path.stat().st_mtime, timezone.utc).replace(
            microsecond=0
        ).isoformat().replace("+00:00", "Z")
    except OSError:
        return None


def atomic_write_text(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_text(text, encoding="utf-8")
    os.replace(tmp, path)


def atomic_write_json(path: Path, obj: Any) -> None:
    atomic_write_text(path, json.dumps(obj, ensure_ascii=False, indent=2) + "\n")


def question_cache_path(pid: int) -> Path:
    return QUESTION_DIR / f"{pid:04d}.json"


class FetchError(RuntimeError):
    def __init__(self, message: str, retry_after: Optional[float] = None):
        super().__init__(message)
        self.retry_after = retry_after


# ---------------------------------------------------------------------------
# HTTP layer
# ---------------------------------------------------------------------------


def _headers(slug: Optional[str] = None) -> Dict[str, str]:
    headers = {
        "User-Agent": USER_AGENT,
        "Accept": "application/json, text/plain, */*",
        "Accept-Language": "zh-CN,zh;q=0.9,en;q=0.8",
        "Origin": "https://leetcode.cn",
    }
    if slug:
        headers["Referer"] = f"https://leetcode.cn/problems/{slug}/"
    return headers


def request_json(
    url: str,
    payload: Optional[Dict[str, Any]] = None,
    slug: Optional[str] = None,
    timeout: float = 30.0,
) -> Any:
    headers = _headers(slug)
    data = None
    if payload is not None:
        data = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        headers["Content-Type"] = "application/json"
    request = urllib.request.Request(
        url, data=data, headers=headers, method="POST" if data is not None else "GET"
    )
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            raw = response.read()
            status = response.status
    except urllib.error.HTTPError as exc:
        retry_after = None
        try:
            value = exc.headers.get("Retry-After") if exc.headers else None
            if value:
                retry_after = float(value)
        except (TypeError, ValueError):
            retry_after = None
        try:
            body = exc.read(240).decode("utf-8", "replace")
        except Exception:
            body = ""
        raise FetchError(
            f"HTTP {exc.code} for {url}" + (f" body={body!r}" if body else ""),
            retry_after=retry_after,
        ) from exc
    except urllib.error.URLError as exc:
        raise FetchError(f"network error for {url}: {exc.reason}") from exc
    except (TimeoutError, OSError) as exc:
        raise FetchError(f"request failed for {url}: {type(exc).__name__}: {exc}") from exc
    if status != 200:
        raise FetchError(f"unexpected HTTP status {status} for {url}")
    try:
        return json.loads(raw.decode("utf-8"))
    except (UnicodeDecodeError, json.JSONDecodeError) as exc:
        head = raw[:160].lstrip()
        if head.startswith(b"<") or b"aliyungf" in raw[:4000] or b"<html" in head.lower():
            raise FetchError(
                f"anti-bot HTML challenge page from {url} (expected JSON); "
                "use the existing cache or retry later"
            ) from exc
        raise FetchError(f"invalid JSON from {url}: {exc}") from exc


def backoff_seconds(attempt: int, base: float = 1.5, cap: float = 30.0) -> float:
    return min(cap, base * (2 ** (attempt - 1))) + random.uniform(0.0, 0.5)


# ---------------------------------------------------------------------------
# Catalog
# ---------------------------------------------------------------------------


def index_catalog(catalog: Any) -> Dict[int, Dict[str, Any]]:
    """Build an id -> catalog entry mapping for frontend ids 1-500.

    Supports both the full /api/problems/all/ response (`stat_status_pairs`) and
    a reduced mapping (`{"catalog": [{"id": 1, "slug": "two-sum"}, ...]}`).
    In the reduced form fields the mapping does not know (paidOnly,
    difficultyLevel, internalId, title) are None and cross-checks are skipped.
    """
    if not isinstance(catalog, dict):
        raise FetchError("catalog response is not a JSON object")
    pairs = catalog.get("stat_status_pairs")
    entries: Dict[int, Dict[str, Any]] = {}
    duplicates: Dict[int, List[str]] = {}
    reduced = catalog.get("catalog")
    if isinstance(pairs, list):
        for pair in pairs:
            if not isinstance(pair, dict):
                continue
            stat = pair.get("stat") or {}
            fid = stat.get("frontend_question_id")
            number: Optional[int] = None
            if isinstance(fid, int):
                number = fid
            elif isinstance(fid, str) and fid.strip().isdigit():
                number = int(fid.strip())
            if number is None or number < 1 or number > 500:
                continue
            slug = stat.get("question__title_slug")
            if not isinstance(slug, str) or not slug.strip():
                raise FetchError(f"catalog entry #{number} has no slug")
            entry = {
                "id": number,
                "slug": slug.strip(),
                "title": stat.get("question__title"),
                "internalId": stat.get("question_id"),
                "difficultyLevel": (pair.get("difficulty") or {}).get("level"),
                "paidOnly": bool(pair.get("paid_only")),
            }
            if number in entries:
                duplicates.setdefault(number, [entries[number]["slug"]]).append(
                    entry["slug"]
                )
            else:
                entries[number] = entry
    elif isinstance(reduced, list):
        for item in reduced:
            if not isinstance(item, dict):
                continue
            raw_id = item.get("id")
            number = None
            if isinstance(raw_id, int):
                number = raw_id
            elif isinstance(raw_id, str) and raw_id.strip().isdigit():
                number = int(raw_id.strip())
            if number is None or number < 1 or number > 500:
                continue
            slug = item.get("slug")
            if not isinstance(slug, str) or not slug.strip():
                raise FetchError(f"catalog mapping entry #{number} has no slug")
            entry = {
                "id": number,
                "slug": slug.strip(),
                "title": item.get("title"),
                "internalId": item.get("internalId"),
                "difficultyLevel": item.get("difficultyLevel"),
                "paidOnly": item.get("paidOnly"),
            }
            if number in entries:
                duplicates.setdefault(number, [entries[number]["slug"]]).append(
                    entry["slug"]
                )
            else:
                entries[number] = entry
    else:
        raise FetchError(
            "catalog response has neither stat_status_pairs nor a reduced catalog list"
        )
    if duplicates:
        raise FetchError(f"catalog has duplicate frontend ids 1-500: {duplicates}")
    missing = [pid for pid in TARGET_IDS if pid not in entries]
    if missing:
        raise FetchError(f"catalog is missing ids in 1-500: {missing}")
    if len(entries) != 500:
        raise FetchError(f"catalog maps {len(entries)} ids in 1-500, expected 500")
    return entries


def catalog_is_stale(path: Path, stale_days: Optional[float]) -> bool:
    if not path.is_file():
        return True
    if stale_days is None:
        return False
    age_seconds = time.time() - path.stat().st_mtime
    return age_seconds > stale_days * 86400


def ensure_catalog(args: argparse.Namespace) -> Dict[int, Dict[str, Any]]:
    RAW_DIR.mkdir(parents=True, exist_ok=True)
    cached = None
    if CATALOG_CACHE.is_file() and not args.refresh_catalog:
        try:
            cached = json.loads(CATALOG_CACHE.read_text(encoding="utf-8"))
            index_catalog(cached)
        except (OSError, json.JSONDecodeError, FetchError) as exc:
            log(f"[catalog] cached catalog unusable ({exc}); will refetch")
            cached = None
    if cached is not None and not catalog_is_stale(CATALOG_CACHE, args.stale_days):
        log(f"[catalog] using cache {CATALOG_CACHE.relative_to(ROOT)}")
        return index_catalog(cached)
    if args.cache_only:
        if cached is None:
            raise FetchError("--cache-only but data/raw/catalog.json is missing or invalid")
        return index_catalog(cached)

    last_error: Optional[FetchError] = None
    for attempt in range(1, args.retries + 1):
        try:
            log(f"[catalog] GET {CATALOG_URL} (attempt {attempt}/{args.retries})")
            catalog = request_json(CATALOG_URL, timeout=args.timeout)
            index_catalog(catalog)
            atomic_write_text(
                CATALOG_CACHE,
                json.dumps(catalog, ensure_ascii=False, separators=(",", ":")),
            )
            log(f"[catalog] saved {CATALOG_CACHE.relative_to(ROOT)}")
            return index_catalog(catalog)
        except FetchError as exc:
            last_error = exc
            if attempt < args.retries:
                wait = exc.retry_after if exc.retry_after else backoff_seconds(attempt)
                wait = min(max(wait, 0.5), 60.0)
                log(f"[catalog] attempt {attempt} failed: {exc}; sleeping {wait:.1f}s")
                time.sleep(wait)
    raise FetchError(f"could not fetch catalog after {args.retries} attempts: {last_error}")


# ---------------------------------------------------------------------------
# Question detail cache / fetching
# ---------------------------------------------------------------------------


def load_cached_question(pid: int, slug: Optional[str] = None) -> Optional[Dict[str, Any]]:
    path = question_cache_path(pid)
    if not path.is_file():
        return None
    try:
        response = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None
    if not isinstance(response, dict):
        return None
    question = (response.get("data") or {}).get("question")
    if not isinstance(question, dict):
        return None
    if slug is not None and question.get("titleSlug") != slug:
        return None
    try:
        frontend_id = int(str(question.get("questionFrontendId", "")).strip())
    except (TypeError, ValueError):
        return None
    if frontend_id != pid:
        return None
    return response


def cache_usable(
    pid: int,
    slug: str,
    stale_days: Optional[float],
    refresh_details: bool,
) -> bool:
    if refresh_details:
        return False
    path = question_cache_path(pid)
    if not path.is_file():
        return False
    if stale_days is not None:
        age_seconds = time.time() - path.stat().st_mtime
        if age_seconds > stale_days * 86400:
            return False
    return load_cached_question(pid, slug) is not None


def fetch_question(entry: Dict[str, Any], args: argparse.Namespace) -> Dict[str, Any]:
    pid = entry["id"]
    slug = entry["slug"]
    payload = {
        "operationName": "questionData",
        "variables": {"titleSlug": slug},
        "query": GRAPHQL_QUERY,
    }
    last_error: Optional[FetchError] = None
    for attempt in range(1, args.retries + 1):
        if args.delay > 0:
            time.sleep(random.uniform(args.delay * 0.5, args.delay * 1.5))
        try:
            response = request_json(GRAPHQL_URL, payload, slug=slug, timeout=args.timeout)
            if not isinstance(response, dict):
                raise FetchError("GraphQL response is not a JSON object")
            question = (response.get("data") or {}).get("question")
            errors = response.get("errors")
            if question is None:
                detail = f": {errors}" if errors else ""
                raise FetchError(f"GraphQL returned no question{detail}")
            if errors:
                log(
                    f"[warn] #{pid} {slug}: GraphQL returned partial data with errors: "
                    f"{str(errors)[:240]}"
                )
            return response
        except FetchError as exc:
            last_error = exc
            if attempt < args.retries:
                wait = exc.retry_after if exc.retry_after else backoff_seconds(attempt)
                wait = min(max(wait, 0.5), 60.0)
                log(
                    f"[retry] #{pid} {slug}: attempt {attempt}/{args.retries} failed: "
                    f"{str(exc)[:200]}; sleeping {wait:.1f}s"
                )
                time.sleep(wait)
        except Exception as exc:  # defensive: never let one oddity kill the pool
            last_error = FetchError(f"{type(exc).__name__}: {exc}")
            if attempt < args.retries:
                wait = backoff_seconds(attempt)
                log(
                    f"[retry] #{pid} {slug}: unexpected {type(exc).__name__}: {exc}; "
                    f"sleeping {wait:.1f}s"
                )
                time.sleep(wait)
    raise FetchError(f"failed after {args.retries} attempts: {last_error}")


def fetch_and_store(entry: Dict[str, Any], args: argparse.Namespace) -> None:
    response = fetch_question(entry, args)
    path = question_cache_path(entry["id"])
    atomic_write_json(path, response)


def load_failures() -> Dict[str, Any]:
    if not FAILURES_CACHE.is_file():
        return {}
    try:
        value = json.loads(FAILURES_CACHE.read_text(encoding="utf-8"))
        return value if isinstance(value, dict) else {}
    except (OSError, json.JSONDecodeError):
        return {}


def save_failures(failures: Dict[str, Any]) -> None:
    if failures:
        atomic_write_json(
            FAILURES_CACHE, {"updatedAt": now_iso(), "failures": failures}
        )
    elif FAILURES_CACHE.exists():
        try:
            FAILURES_CACHE.unlink()
        except OSError:
            pass


def fetch_all_questions(
    entries: Dict[int, Dict[str, Any]], args: argparse.Namespace
) -> List[int]:
    QUESTION_DIR.mkdir(parents=True, exist_ok=True)
    failures = load_failures().get("failures") or {}
    if not isinstance(failures, dict):
        failures = {}

    cached_count = 0
    tasks: List[Dict[str, Any]] = []
    for pid in TARGET_IDS:
        entry = entries[pid]
        if cache_usable(pid, entry["slug"], args.stale_days, args.refresh_details):
            cached_count += 1
            failures.pop(str(pid), None)
        else:
            tasks.append(entry)

    log(
        f"[fetch] target ids 1-500: {cached_count} usable cached, "
        f"{len(tasks)} to fetch (workers={args.workers}, delay={args.delay}s, "
        f"retries={args.retries})"
    )
    if args.cache_only:
        if tasks:
            missing = [entry["id"] for entry in tasks]
            raise FetchError(
                f"--cache-only but {len(missing)} question cache file(s) are missing/invalid: "
                f"{missing[:20]}{'...' if len(missing) > 20 else ''}"
            )
        return []

    fetched_count = 0
    failed_count = 0
    total = len(tasks)
    progress_every = max(1, total // 20) if total else 1
    if tasks:
        with ThreadPoolExecutor(max_workers=args.workers) as executor:
            future_to_entry = {
                executor.submit(fetch_and_store, entry, args): entry for entry in tasks
            }
            for future in as_completed(future_to_entry):
                entry = future_to_entry[future]
                pid = entry["id"]
                try:
                    future.result()
                    fetched_count += 1
                    failures.pop(str(pid), None)
                except Exception as exc:
                    failed_count += 1
                    failures[str(pid)] = {
                        "id": pid,
                        "slug": entry["slug"],
                        "error": str(exc),
                        "lastAttemptAt": now_iso(),
                    }
                    log(f"[error] #{pid} {entry['slug']}: {str(exc)[:300]}")
                done = fetched_count + failed_count
                if done % progress_every == 0 or done == total:
                    log(
                        f"[fetch] {done}/{total} fetched={fetched_count} "
                        f"failed={failed_count}"
                    )
    save_failures(failures)

    missing = [
        pid
        for pid in TARGET_IDS
        if load_cached_question(pid, entries[pid]["slug"]) is None
    ]
    if missing:
        log(
            f"[fetch] {len(missing)} question(s) still missing: "
            f"{missing[:30]}{'...' if len(missing) > 30 else ''}"
        )
    else:
        log("[fetch] all 500 question detail responses are cached")
    return missing


# ---------------------------------------------------------------------------
# HTML -> text and example extraction
# ---------------------------------------------------------------------------


def html_to_text(html: str) -> str:
    """Convert LeetCode content HTML to text while keeping example line breaks."""
    text = html or ""
    text = re.sub(
        r"<(script|style)\b[^>]*>.*?</\1>", "", text, flags=re.S | re.I
    )
    text = re.sub(
        r'<img\b[^>]*alt="([^"]*)"[^>]*>', r" [image:\1] ", text, flags=re.I
    )
    text = re.sub(r"<img\b[^>]*>", " [image] ", text, flags=re.I)
    text = re.sub(r"<br\s*/?>", "\n", text, flags=re.I)
    text = re.sub(
        r"</(?:p|div|pre|li|ul|ol|h[1-6]|tr|table|blockquote|section|article)>",
        "\n",
        text,
        flags=re.I,
    )
    text = re.sub(r"<li\b[^>]*>", "\n", text, flags=re.I)
    text = re.sub(r"</t[dh]>", "\t", text, flags=re.I)
    text = re.sub(r"<[^>]+>", "", text)
    text = _html_unescape(text)
    text = (
        text.replace("\xa0", " ")
        .replace("\u200b", "")
        .replace("\u200c", "")
        .replace("\u200d", "")
        .replace("\ufeff", "")
    )
    lines: List[str] = []
    for raw_line in text.split("\n"):
        line = re.sub(r"[ \t]+", " ", raw_line).strip()
        if line:
            lines.append(line)
    return "\n".join(lines)


def _html_unescape(value: str) -> str:
    import html as html_module

    return html_module.unescape(value)


BARE_OR_COLON = r"(?:\s*[:：]\s*(.*)|\s*)$"
INPUT_LABEL = re.compile(r"^(?:\*\*)?(?:输入|Input)(?:\*\*)?\s*" + BARE_OR_COLON, re.I)
OUTPUT_LABEL = re.compile(r"^(?:\*\*)?(?:输出|Output)(?:\*\*)?\s*" + BARE_OR_COLON, re.I)
EXPLANATION_LABEL = re.compile(
    r"^(?:\*\*)?(?:解释|说明|Explanation)(?:\*\*)?\s*" + BARE_OR_COLON, re.I
)
STOP_LABEL = re.compile(
    r"^(?:\*\*)?(?:提示|注意|Constraints|Note|Follow\s*up|Follow-up|进阶|Advanced)(?:\*\*)?"
    r"\s*(?:[:：]\s*.*)?$",
    re.I,
)
EXAMPLE_HEADING = re.compile(
    r"^(?:\*\*)?(?:示例|Example)(?:\s*(\d+))?\s*(?:[:：]\s*(.*)|\s*)$", re.I
)


def parse_examples_html(html: Optional[str]) -> Dict[str, Any]:
    """Parse Input/Output/Explanation blocks from one content HTML string.

    Supports both `输入：...` and the older bare `<strong>输入</strong>` layout
    where the value is on the following line.
    """
    result: Dict[str, Any] = {
        "status": "no-content",
        "examples": [],
        "complete": 0,
        "incomplete": 0,
        "orphan_outputs": 0,
        "headings": 0,
        "saw_label": False,
        "reliable": False,
    }
    if not html or not html.strip():
        return result
    text = html_to_text(html)
    if not text.strip():
        result["status"] = "none"
        return result

    examples: List[Dict[str, str]] = []
    incomplete = 0
    orphan_outputs = 0
    headings = 0
    saw_label = False

    current: Optional[Dict[str, Any]] = None
    active: Optional[str] = None
    stopped = False

    def new_current() -> Dict[str, Any]:
        return {"input": [], "output": [], "explanation": [], "has_input": False}

    def finalize() -> None:
        nonlocal current, incomplete
        if current is None:
            return
        if current["has_input"]:
            input_value = "\n".join(current["input"]).strip()
            output_value = "\n".join(current["output"]).strip()
            if input_value and output_value:
                example = {"input": input_value, "output": output_value}
                explanation = "\n".join(current["explanation"]).strip()
                if explanation:
                    example["explanation"] = explanation
                examples.append(example)
            else:
                incomplete += 1
        current = None

    for raw_line in text.split("\n"):
        line = raw_line.strip()
        if not line:
            continue

        heading = EXAMPLE_HEADING.match(line)
        if heading:
            finalize()
            active = None
            stopped = False
            headings += 1
            remainder = (heading.group(2) or "").strip()
            if not remainder:
                continue
            line = remainder

        if STOP_LABEL.match(line):
            finalize()
            active = None
            stopped = True
            continue

        match = INPUT_LABEL.match(line)
        if match:
            finalize()
            current = new_current()
            current["has_input"] = True
            active = "input"
            saw_label = True
            stopped = False
            value = (match.group(1) or "").strip()
            if value:
                current["input"].append(value)
            continue

        match = OUTPUT_LABEL.match(line)
        if match:
            saw_label = True
            if current is None or not current["has_input"]:
                orphan_outputs += 1
                active = None
                continue
            active = "output"
            stopped = False
            value = (match.group(1) or "").strip()
            if value:
                current["output"].append(value)
            continue

        match = EXPLANATION_LABEL.match(line)
        if match:
            if current is not None and current["has_input"]:
                active = "explanation"
                stopped = False
                value = (match.group(1) or "").strip()
                if value:
                    current["explanation"].append(value)
            else:
                active = None
            continue

        if active is not None and current is not None and not stopped:
            current[active].append(line)

    finalize()

    complete = len(examples)
    reliable = False
    if complete == 0:
        status = "failed" if (saw_label or headings > 0) else "none"
    else:
        heading_ok = headings == 0 or headings == complete
        reliable = heading_ok and incomplete == 0 and orphan_outputs == 0
        status = "parsed" if reliable else "partial"

    result.update(
        {
            "status": status,
            "examples": examples if reliable else [],
            "complete": complete,
            "incomplete": incomplete,
            "orphan_outputs": orphan_outputs,
            "headings": headings,
            "saw_label": saw_label,
            "reliable": reliable,
        }
    )
    return result


def build_examples(
    content_zh: Optional[str],
    content_en: Optional[str],
    problem_type: str,
    json_testcases: List[str],
    is_design: bool,
) -> Dict[str, Any]:
    """Parse content examples and pick the source that matches official sample inputs.

    Chinese and English statements are parsed independently. Chinese examples are
    preferred when they align with `jsonExampleTestcases`. The CN statement often
    contains extra/reordered examples, so when only the English examples align we
    expose those and set examplesSource="en"; the Chinese statement itself is
    always preserved in contentZhHtml.
    """
    out: Dict[str, Any] = {
        "examples": [],
        "status": "not-applicable",
        "reliable": False,
        "source": None,
        "alignment": "not-applicable",
    }
    if problem_type != "algorithm":
        return out
    if not content_zh and not content_en:
        out["status"] = "no-content"
        out["alignment"] = "no-content"
        return out

    parsed: Dict[str, Dict[str, Any]] = {}
    if content_zh:
        parsed["zh"] = parse_examples_html(content_zh)
    if content_en:
        parsed["en"] = parse_examples_html(content_en)
    for item in parsed.values():
        if item["reliable"]:
            item["alignment"] = compute_alignment(
                item["examples"], json_testcases, problem_type, True, is_design
            )
        else:
            item["alignment"] = None

    zh = parsed.get("zh")
    en = parsed.get("en")
    chosen: Optional[Tuple[str, Dict[str, Any]]] = None
    if zh and zh["reliable"] and zh.get("alignment") == "matched":
        chosen = ("zh", zh)
    elif en and en["reliable"] and en.get("alignment") == "matched":
        chosen = ("en", en)
    elif zh and zh["reliable"]:
        chosen = ("zh", zh)
    elif en and en["reliable"]:
        chosen = ("en", en)
    if chosen is not None:
        source, item = chosen
        out.update(
            {
                "examples": item["examples"],
                "status": "parsed",
                "reliable": True,
                "source": source,
                "alignment": item["alignment"] or "unverified",
            }
        )
        return out

    # No reliable parse: keep examples empty and report the most informative status.
    priority = {"partial": 3, "failed": 2, "none": 1, "no-content": 0}
    best_source = None
    best_item = None
    for source in ("zh", "en"):
        item = parsed.get(source)
        if item is None:
            continue
        if best_item is None or priority.get(item["status"], -1) > priority.get(
            best_item["status"], -1
        ):
            best_source, best_item = source, item
    if best_item is not None:
        out.update(
            {
                "examples": [],
                "status": best_item["status"],
                "reliable": False,
                "source": best_source,
                "alignment": compute_alignment(
                    [],
                    json_testcases,
                    problem_type,
                    bool(content_zh or content_en),
                    is_design,
                ),
            }
        )
    return out


# ---------------------------------------------------------------------------
# Example / testcase alignment helpers
# ---------------------------------------------------------------------------


def normalize_value(value: str) -> str:
    value = value.replace("\u00a0", " ")
    value = (
        value.replace("\uff0c", ",")
        .replace("\uff1a", ":")
        .replace("\uff1b", ";")
        .replace("\u201c", '"')
        .replace("\u201d", '"')
        .replace("\u2018", "'")
        .replace("\u2019", "'")
    )
    # Content sometimes renders char arrays with single quotes while the official
    # testcase uses JSON double quotes; unify quote style and whitespace.
    value = value.replace("'", '"')
    value = re.sub(r"\s+", "", value)
    value = re.sub(r",+$", "", value)
    return value


def parse_content_values(input_text: str) -> Optional[List[str]]:
    """Split `a = ..., b = ...` content input into raw argument values.

    Handles missing leading parameter names, full-width commas and stray trailing
    commas (seen in older CN statements). Returns None when the input is empty.
    """
    text = input_text.replace("\uff0c", ",")
    if "=" not in text:
        stripped = text.strip()
        return [stripped] if stripped else None
    parts = re.split(r",\s*(?=[A-Za-z_][A-Za-z0-9_]*\s*=)", text)
    values: List[str] = []
    for part in parts:
        part = part.strip()
        match = re.match(r"^[A-Za-z_][A-Za-z0-9_]*\s*=\s*(.*)$", part, re.S)
        value = match.group(1).strip() if match else part
        value = re.sub(r",\s*$", "", value).strip()
        if not value:
            return None
        values.append(value)
    return values or None


def compute_alignment(
    examples: List[Dict[str, str]],
    json_testcases: List[str],
    problem_type: str,
    has_content: bool,
    is_design: bool,
) -> str:
    if problem_type != "algorithm":
        return "not-applicable"
    if not has_content:
        return "no-content"
    if not json_testcases:
        return "no-testcases"
    if not examples:
        return "unverified"
    if len(examples) != len(json_testcases):
        return "count-mismatch"

    content_sigs: List[Tuple[str, ...]] = []
    testcase_sigs: List[Tuple[str, ...]] = []
    for example, testcase in zip(examples, json_testcases):
        content_input = example["input"]
        if is_design and "=" not in content_input:
            # Design-style examples are a call sequence plus an argument list and
            # usually have no `name = value` assignments.
            content_sigs.append(
                tuple(
                    normalize_value(part)
                    for part in content_input.split("\n")
                    if part.strip()
                )
            )
            testcase_sigs.append(
                tuple(
                    normalize_value(part)
                    for part in testcase.split("\n")
                    if part.strip()
                )
            )
            continue
        testcase_args = testcase.split("\n")
        values = parse_content_values(content_input)
        if values is None:
            return "value-mismatch"
        if len(values) != len(testcase_args):
            # Last resort for raw inputs without parameter names.
            if normalize_value(content_input) == normalize_value(testcase):
                content_sigs.append((normalize_value(content_input),))
                testcase_sigs.append((normalize_value(testcase),))
                continue
            return "value-mismatch"
        content_sigs.append(tuple(normalize_value(value) for value in values))
        testcase_sigs.append(
            tuple(normalize_value(value) for value in testcase_args)
        )
    if content_sigs == testcase_sigs:
        return "matched"
    if sorted(content_sigs) == sorted(testcase_sigs):
        return "order-mismatch"
    return "value-mismatch"


# ---------------------------------------------------------------------------
# Problem normalization
# ---------------------------------------------------------------------------


HELPER_CLASS_NAMES = {"Node", "TreeNode", "ListNode", "NestedInteger", "QuadTree"}


def strip_cpp_comments(code: str) -> str:
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    return code


def detect_design(
    meta: Optional[Dict[str, Any]],
    cpp: Optional[str],
    topic_slugs: Any = (),
) -> Tuple[bool, Optional[str]]:
    """Return (isDesign, cppClassName)."""
    cpp_class = None
    if cpp and cpp.strip():
        code = strip_cpp_comments(cpp)
        names = re.findall(r"\bclass\s+([A-Za-z_]\w*)\b", code)
        primary = next((name for name in names if name not in HELPER_CLASS_NAMES), None)
        if primary is None:
            primary = names[0] if names else None
        cpp_class = primary
    meta_classname = None
    if isinstance(meta, dict):
        candidate = meta.get("classname")
        if isinstance(candidate, str) and candidate:
            meta_classname = candidate
        if isinstance(meta.get("methods"), list) and meta["methods"]:
            return True, meta_classname or cpp_class
        if isinstance(meta.get("constructor"), dict):
            return True, meta_classname or cpp_class
    if cpp_class and cpp_class != "Solution":
        return True, cpp_class
    if cpp_class == "Solution":
        code = strip_cpp_comments(cpp or "")
        if re.search(r"\bSolution\s*\(", code):
            return True, cpp_class
    # Paid design problems have no C++ snippet and sometimes only a Design topic
    # tag or a CodecDriver metadata name (271/281/428/431).
    if "design" in set(topic_slugs):
        return True, meta_classname or cpp_class
    if isinstance(meta, dict) and meta.get("name") == "CodecDriver":
        return True, cpp_class
    return False, meta_classname or cpp_class


def clean_text(value: Any) -> Optional[str]:
    if not isinstance(value, str):
        return None
    stripped = value.strip()
    return stripped if stripped else None


def parse_meta_data(raw: Any) -> Tuple[Optional[Dict[str, Any]], Optional[str]]:
    if raw is None:
        return None, None
    if isinstance(raw, dict):
        return raw, None
    if not isinstance(raw, str):
        return None, f"metaData has unexpected type {type(raw).__name__}"
    if not raw.strip():
        return None, None
    try:
        value = json.loads(raw)
    except json.JSONDecodeError as exc:
        return None, f"metaData is not valid JSON: {exc}"
    if value is None:
        return None, None
    if not isinstance(value, dict):
        return None, f"metaData JSON is {type(value).__name__}, expected object"
    return value, None


def parse_json_testcases(raw: Any) -> Tuple[List[str], Optional[str]]:
    if raw is None:
        return [], None
    if isinstance(raw, list):
        return [item for item in raw if isinstance(item, str)], None
    if not isinstance(raw, str):
        return [], f"jsonExampleTestcases has unexpected type {type(raw).__name__}"
    if not raw.strip():
        return [], None
    try:
        value = json.loads(raw)
    except json.JSONDecodeError as exc:
        return [], f"jsonExampleTestcases is not valid JSON: {exc}"
    if not isinstance(value, list):
        return [], f"jsonExampleTestcases JSON is {type(value).__name__}, expected array"
    return [item for item in value if isinstance(item, str)], None


def meta_has_signature(meta: Optional[Dict[str, Any]]) -> bool:
    if not isinstance(meta, dict):
        return False
    if isinstance(meta.get("methods"), list) and meta["methods"]:
        return True
    if isinstance(meta.get("constructor"), dict) and meta.get("classname"):
        return True
    if "params" in meta and isinstance(meta.get("params"), list):
        if meta.get("name") or meta.get("classname") or isinstance(
            meta.get("return"), dict
        ):
            return True
    return False


def signature_information(
    has_cpp: bool, meta: Optional[Dict[str, Any]]
) -> Tuple[bool, str, bool]:
    """Return (signatureAvailable, signatureSource, signatureReliable).

    A real C++ snippet is the most trustworthy signature source. For paid
    problems metaData is the only option: class interfaces (constructor/methods)
    are reliable, while `manual` function metadata describes driver/judge
    arguments (e.g. 278's `bad`, 374's `pick`, 277's `graph`) and must not be
    turned into a C++ signature without manual adaptation.
    """
    if has_cpp:
        return True, "cppSnippet", True
    if not isinstance(meta, dict):
        return False, "none", False
    if (
        isinstance(meta.get("methods"), list)
        and meta["methods"]
    ) or isinstance(meta.get("constructor"), dict):
        return True, "metaData", True
    if meta_has_signature(meta):
        return True, "metaData", not bool(meta.get("manual"))
    return False, "none", False


def normalize_problem(
    entry: Dict[str, Any], response: Dict[str, Any]
) -> Tuple[Dict[str, Any], List[str]]:
    pid = entry["id"]
    warnings: List[str] = []
    question = (response.get("data") or {}).get("question")
    if not isinstance(question, dict):
        raise ValueError("cached response has no question object")

    slug = clean_text(question.get("titleSlug"))
    if slug != entry["slug"]:
        raise ValueError(
            f"slug mismatch: catalog={entry['slug']!r} detail={slug!r}"
        )
    try:
        detail_id = int(str(question.get("questionFrontendId", "")).strip())
    except (TypeError, ValueError) as exc:
        raise ValueError(f"bad questionFrontendId: {question.get('questionFrontendId')!r}") from exc
    if detail_id != pid:
        raise ValueError(
            f"questionFrontendId mismatch: expected {pid}, got {detail_id}"
        )

    title = clean_text(question.get("title")) or clean_text(entry.get("title")) or ""
    if not title:
        raise ValueError("problem has no English title")
    title_zh_raw = clean_text(question.get("translatedTitle"))
    title_zh = title_zh_raw or title

    difficulty_raw = clean_text(question.get("difficulty"))
    if difficulty_raw not in DIFFICULTY_ZH:
        fallback = CATALOG_DIFFICULTY_BY_LEVEL.get(entry.get("difficultyLevel"))
        if fallback is None:
            raise ValueError(f"unknown difficulty {question.get('difficulty')!r}")
        warnings.append(
            f"difficulty {question.get('difficulty')!r} missing; fell back to catalog {fallback}"
        )
        difficulty = fallback
    else:
        difficulty = difficulty_raw
    catalog_difficulty = CATALOG_DIFFICULTY_BY_LEVEL.get(entry.get("difficultyLevel"))
    if catalog_difficulty and catalog_difficulty != difficulty:
        warnings.append(
            f"catalog difficulty {catalog_difficulty} != detail difficulty {difficulty}"
        )

    paid_only = bool(question.get("isPaidOnly"))
    if entry.get("paidOnly") is not None and bool(entry.get("paidOnly")) != paid_only:
        warnings.append(
            f"catalog paidOnly={entry.get('paidOnly')} != detail isPaidOnly={paid_only}"
        )

    category_title = clean_text(question.get("categoryTitle"))
    meta, meta_error = parse_meta_data(question.get("metaData"))
    if meta_error:
        warnings.append(meta_error)

    problem_type = CATEGORY_TO_TYPE.get(category_title or "")
    if problem_type is None:
        if isinstance(meta, dict) and meta.get("database"):
            problem_type = "database"
        elif isinstance(meta, dict) and meta.get("shell"):
            problem_type = "shell"
        else:
            problem_type = "other"

    content_en = clean_text(question.get("content"))
    content_zh = clean_text(question.get("translatedContent"))
    content_html = content_zh or content_en
    content_source = "zh" if content_zh else ("en" if content_en else None)
    if paid_only and content_html:
        warnings.append("paidOnly problem unexpectedly has content")

    topics: List[Dict[str, Optional[str]]] = []
    for tag in question.get("topicTags") or []:
        if not isinstance(tag, dict):
            continue
        topic_name = clean_text(tag.get("name"))
        topic_slug = clean_text(tag.get("slug"))
        if not topic_name and not topic_slug:
            continue
        topics.append(
            {
                "name": topic_name,
                "slug": topic_slug,
                "nameZh": clean_text(tag.get("translatedName")),
            }
        )

    hints_raw = question.get("hints")
    hints = [item for item in hints_raw if isinstance(item, str)] if isinstance(hints_raw, list) else []

    snippets_map: Dict[str, str] = {}
    for snippet in question.get("codeSnippets") or []:
        if not isinstance(snippet, dict):
            continue
        lang_slug = clean_text(snippet.get("langSlug"))
        code = snippet.get("code")
        if lang_slug and isinstance(code, str):
            snippets_map[lang_slug] = code
    cpp_snippet_raw = snippets_map.get("cpp")
    has_cpp = bool(cpp_snippet_raw and cpp_snippet_raw.strip())
    cpp_snippet = cpp_snippet_raw if has_cpp else None

    json_testcases, json_error = parse_json_testcases(
        question.get("jsonExampleTestcases")
    )
    if json_error:
        warnings.append(json_error)
    raw_examples = question.get("exampleTestcases")
    example_testcases = raw_examples if isinstance(raw_examples, str) else None
    raw_sample = question.get("sampleTestCase")
    sample_testcase = raw_sample if isinstance(raw_sample, str) else None

    topic_slugs = [topic["slug"] for topic in topics if topic["slug"]]
    is_design, cpp_class = detect_design(meta, cpp_snippet, topic_slugs)
    if not has_cpp and isinstance(meta, dict):
        meta_class = clean_text(meta.get("classname"))
        if meta_class and not cpp_class:
            cpp_class = meta_class

    meta_name = clean_text(meta.get("name")) if isinstance(meta, dict) else None
    meta_manual = bool(meta.get("manual")) if isinstance(meta, dict) else False

    signature_available, signature_source, signature_reliable = (
        signature_information(has_cpp, meta)
    )

    example_info = build_examples(
        content_zh,
        content_en,
        problem_type,
        json_testcases,
        is_design,
    )
    examples = example_info["examples"]
    alignment = example_info["alignment"]

    problem: Dict[str, Any] = {
        "id": pid,
        "slug": slug,
        "questionId": (
            question.get("questionId")
            if question.get("questionId") is not None
            else entry.get("internalId")
        ),
        "title": title,
        "titleZh": title_zh,
        "titleZhAvailable": title_zh_raw is not None,
        "difficulty": difficulty,
        "difficultyZh": DIFFICULTY_ZH[difficulty],
        "paidOnly": paid_only,
        "categoryTitle": category_title,
        "problemType": problem_type,
        "isAlgorithm": problem_type == "algorithm",
        "topics": topics,
        "hints": hints,
        "contentHtml": content_html,
        "contentZhHtml": content_zh,
        "contentEnHtml": content_en,
        "contentSource": content_source,
        "exampleTestcases": example_testcases,
        "jsonExampleTestcases": json_testcases,
        "sampleTestCase": sample_testcase,
        "metaData": meta,
        "manual": meta_manual,
        "codeSnippets": snippets_map,
        "cppSnippet": cpp_snippet,
        "hasCppSnippet": has_cpp,
        "isDesign": is_design,
        "cppClassName": cpp_class,
        "metaDataName": meta_name,
        "signatureAvailable": signature_available,
        "signatureSource": signature_source,
        "signatureReliable": signature_reliable,
        "examples": examples,
        "examplesStatus": example_info["status"],
        "examplesReliable": example_info["reliable"],
        "examplesSource": example_info["source"],
        "exampleAlignment": alignment,
    }
    return problem, warnings


def build_summary(problems: List[Dict[str, Any]]) -> Dict[str, Any]:
    by_difficulty: Dict[str, int] = {}
    by_type: Dict[str, int] = {}
    examples_status: Dict[str, int] = {}
    example_sources: Dict[str, int] = {}
    alignment: Dict[str, int] = {}
    for problem in problems:
        by_difficulty[problem["difficulty"]] = by_difficulty.get(problem["difficulty"], 0) + 1
        by_type[problem["problemType"]] = by_type.get(problem["problemType"], 0) + 1
        examples_status[problem["examplesStatus"]] = (
            examples_status.get(problem["examplesStatus"], 0) + 1
        )
        source_key = problem["examplesSource"] or "none"
        example_sources[source_key] = example_sources.get(source_key, 0) + 1
        alignment[problem["exampleAlignment"]] = (
            alignment.get(problem["exampleAlignment"], 0) + 1
        )
    return {
        "total": len(problems),
        "byDifficulty": dict(sorted(by_difficulty.items())),
        "byProblemType": dict(sorted(by_type.items())),
        "paidOnly": sum(1 for p in problems if p["paidOnly"]),
        "hasCppSnippet": sum(1 for p in problems if p["hasCppSnippet"]),
        "missingCppSnippet": sum(1 for p in problems if not p["hasCppSnippet"]),
        "signatureAvailable": sum(1 for p in problems if p["signatureAvailable"]),
        "signatureReliable": sum(1 for p in problems if p["signatureReliable"]),
        "isDesign": sum(1 for p in problems if p["isDesign"]),
        "hasContent": sum(1 for p in problems if p["contentHtml"]),
        "hasChineseContent": sum(1 for p in problems if p["contentZhHtml"]),
        "missingMetaData": sum(1 for p in problems if p["metaData"] is None),
        "manual": sum(1 for p in problems if p["manual"]),
        "examplesStatus": dict(sorted(examples_status.items())),
        "examplesSource": dict(sorted(example_sources.items())),
        "examplesReliable": sum(1 for p in problems if p["examplesReliable"]),
        "exampleAlignment": dict(sorted(alignment.items())),
    }


ANCHOR_SLUGS = {
    1: "two-sum",
    2: "add-two-numbers",
    146: "lru-cache",
    208: "implement-trie-prefix-tree",
    480: "sliding-window-median",
    500: "keyboard-row",
}
ALLOWED_ALIGNMENTS = {
    "matched",
    "order-mismatch",
    "count-mismatch",
    "value-mismatch",
    "unverified",
    "no-content",
    "no-testcases",
    "not-applicable",
}


def validate_problems(problems: List[Dict[str, Any]], require_complete: bool) -> List[str]:
    errors: List[str] = []
    ids = [problem["id"] for problem in problems]
    if len(ids) != len(set(ids)):
        errors.append("duplicate problem ids in output")
    if require_complete and ids != TARGET_IDS:
        missing = sorted(set(TARGET_IDS) - set(ids))
        extra = sorted(set(ids) - set(TARGET_IDS))
        errors.append(f"ids are not exactly 1-500 (missing={missing[:20]}, extra={extra[:20]})")
    by_id = {problem["id"]: problem for problem in problems}
    for pid, expected in ANCHOR_SLUGS.items():
        if pid in by_id and by_id[pid]["slug"] != expected:
            errors.append(
                f"anchor slug mismatch: #{pid} expected {expected!r}, "
                f"got {by_id[pid]['slug']!r}"
            )
    for problem in problems:
        pid = problem["id"]
        if not isinstance(pid, int) or isinstance(pid, bool):
            errors.append(f"#{pid!r} id is not an int")
        if problem.get("questionId") is not None and not isinstance(
            problem["questionId"], int
        ):
            errors.append(f"#{pid} questionId is not an int/null")
        if not isinstance(problem["jsonExampleTestcases"], list) or not all(
            isinstance(item, str) for item in problem["jsonExampleTestcases"]
        ):
            errors.append(f"#{pid} jsonExampleTestcases is not a list of strings")
        if not isinstance(problem["examples"], list):
            errors.append(f"#{pid} examples is not a list")
        for index, example in enumerate(problem["examples"]):
            if not isinstance(example.get("input"), str) or not example["input"]:
                errors.append(f"#{pid} example {index} has empty input")
            if not isinstance(example.get("output"), str) or not example["output"]:
                errors.append(f"#{pid} example {index} has empty output")
        if not isinstance(problem["topics"], list):
            errors.append(f"#{pid} topics is not a list")
        for topic in problem["topics"]:
            if not isinstance(topic, dict) or not topic.get("slug"):
                errors.append(f"#{pid} topic is malformed")
        if not isinstance(problem["codeSnippets"], dict):
            errors.append(f"#{pid} codeSnippets is not a map")
        if problem["metaData"] is not None and not isinstance(problem["metaData"], dict):
            errors.append(f"#{pid} metaData is not an object/null")
        if problem["difficulty"] not in DIFFICULTY_ZH:
            errors.append(f"#{problem['id']} invalid difficulty")
        if not problem["slug"] or not re.fullmatch(
            r"[a-z0-9]+(?:-[a-z0-9]+)*", problem["slug"]
        ):
            errors.append(f"#{problem['id']} invalid slug {problem['slug']!r}")
        if not problem["title"]:
            errors.append(f"#{problem['id']} missing title")
        if not problem["titleZh"]:
            errors.append(f"#{problem['id']} missing titleZh")
        if not isinstance(problem["paidOnly"], bool):
            errors.append(f"#{problem['id']} paidOnly is not a bool")
        if not isinstance(problem["isDesign"], bool):
            errors.append(f"#{problem['id']} isDesign is not a bool")
        if not isinstance(problem["hasCppSnippet"], bool):
            errors.append(f"#{problem['id']} hasCppSnippet is not a bool")
        if not isinstance(problem["signatureAvailable"], bool):
            errors.append(f"#{problem['id']} signatureAvailable is not a bool")
        if not isinstance(problem["signatureReliable"], bool):
            errors.append(f"#{problem['id']} signatureReliable is not a bool")
        if problem["exampleAlignment"] not in ALLOWED_ALIGNMENTS:
            errors.append(
                f"#{problem['id']} invalid exampleAlignment {problem['exampleAlignment']!r}"
            )
        if problem["contentSource"] not in (None, "zh", "en"):
            errors.append(f"#{problem['id']} invalid contentSource")
        if problem["hasCppSnippet"] != bool(problem["cppSnippet"]):
            errors.append(f"#{problem['id']} hasCppSnippet/cppSnippet inconsistent")
        if problem["paidOnly"] and problem["contentHtml"] is not None:
            errors.append(f"#{problem['id']} paid problem has content")
        if problem["isAlgorithm"] != (problem["problemType"] == "algorithm"):
            errors.append(f"#{problem['id']} isAlgorithm/problemType inconsistent")
        if problem["examples"] and not problem["examplesReliable"]:
            errors.append(f"#{problem['id']} unreliable examples are exposed")
        if problem["examplesReliable"] and problem["examplesStatus"] != "parsed":
            errors.append(f"#{problem['id']} reliable examples have non-parsed status")
        if bool(problem["examples"]) != bool(problem["examplesReliable"]):
            errors.append(f"#{problem['id']} examples/reliable mismatch")
    return errors


def normalize_all(
    entries: Dict[int, Dict[str, Any]], args: argparse.Namespace
) -> Tuple[List[int], List[Dict[str, Any]], List[str]]:
    problems: List[Dict[str, Any]] = []
    all_warnings: List[str] = []
    missing: List[int] = []
    for pid in TARGET_IDS:
        response = load_cached_question(pid, entries[pid]["slug"])
        if response is None:
            missing.append(pid)
            continue
        try:
            problem, warnings = normalize_problem(entries[pid], response)
        except Exception as exc:
            log(f"[normalize] #{pid} failed: {type(exc).__name__}: {exc}")
            missing.append(pid)
            continue
        problems.append(problem)
        for warning in warnings:
            all_warnings.append(f"#{pid}: {warning}")
        if len(problems) % 100 == 0:
            log(f"[normalize] {len(problems)} problems normalized")
    return missing, problems, all_warnings


def write_outputs(
    problems: List[Dict[str, Any]],
    missing: List[int],
    warnings: List[str],
    entries: Dict[int, Dict[str, Any]],
    args: argparse.Namespace,
) -> int:
    complete = len(missing) == 0 and len(problems) == 500
    summary = build_summary(problems)
    if complete:
        target = PROBLEMS_JSON
    elif args.allow_missing:
        target = PROBLEMS_JSON
    else:
        target = PARTIAL_JSON

    question_times = []
    for pid in TARGET_IDS:
        path = question_cache_path(pid)
        if path.is_file():
            question_times.append(path.stat().st_mtime)
    source: Dict[str, Any] = {
        "site": "leetcode.cn",
        "catalogUrl": CATALOG_URL,
        "questionEndpoint": GRAPHQL_URL,
        "languagePreference": "zh-CN translated content/title when available, English fallback",
        "rawCacheDir": "data/raw",
        "catalogFetchedAt": mtime_iso(CATALOG_CACHE),
    }
    if question_times:
        source["questionCacheOldestAt"] = datetime.fromtimestamp(
            min(question_times), timezone.utc
        ).replace(microsecond=0).isoformat().replace("+00:00", "Z")
        source["questionCacheNewestAt"] = datetime.fromtimestamp(
            max(question_times), timezone.utc
        ).replace(microsecond=0).isoformat().replace("+00:00", "Z")

    payload: Dict[str, Any] = {
        "schemaVersion": 1,
        "generatedAt": now_iso(),
        "source": source,
        "count": len(problems),
        "idRange": [1, 500],
        "complete": complete,
        "missingIds": sorted(missing),
        "summary": summary,
        "warnings": warnings[:500],
        "problems": problems,
    }
    errors = validate_problems(problems, require_complete=complete)
    if errors:
        log(f"[validate] {len(errors)} validation error(s): {errors[:10]}")
        return 1
    if not complete and not args.allow_missing:
        target = PARTIAL_JSON
        atomic_write_json(target, payload)
        log(
            f"[output] incomplete data (missing {len(missing)}); wrote "
            f"{target.relative_to(ROOT)} instead of {PROBLEMS_JSON.relative_to(ROOT)}"
        )
        return 1
    atomic_write_json(target, payload)
    suffix = "" if complete else " (INCOMPLETE, --allow-missing)"
    log(
        f"[output] wrote {target.relative_to(ROOT)}: {len(problems)} problems"
        f"{suffix}; summary={json.dumps(summary, ensure_ascii=False)}"
    )
    if not complete:
        return 1
    return 0


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------


def parse_args(argv: Optional[List[str]] = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Fetch and normalize LeetCode CN problems 1-500 with a raw disk cache."
    )
    parser.add_argument(
        "--refresh-catalog",
        action="store_true",
        help="refetch /api/problems/all/ even if the cache is valid",
    )
    parser.add_argument(
        "--refresh-details",
        action="store_true",
        help="refetch every question detail instead of using cached responses",
    )
    parser.add_argument(
        "--stale-days",
        type=float,
        default=None,
        metavar="N",
        help="refetch catalog/question cache entries older than N days (default: never)",
    )
    parser.add_argument(
        "--cache-only",
        "--offline",
        dest="cache_only",
        action="store_true",
        help="never touch the network; fail if any raw cache file is missing/invalid",
    )
    parser.add_argument(
        "--workers",
        type=int,
        default=4,
        help=f"concurrent detail requests (1-{MAX_WORKERS}, default 4)",
    )
    parser.add_argument(
        "--delay",
        type=float,
        default=0.2,
        help="base polite delay in seconds before each request (default 0.2)",
    )
    parser.add_argument(
        "--retries",
        type=int,
        default=4,
        help="attempts per HTTP request (default 4)",
    )
    parser.add_argument(
        "--timeout",
        type=float,
        default=30.0,
        help="HTTP timeout in seconds (default 30)",
    )
    parser.add_argument(
        "--allow-missing",
        action="store_true",
        help="allow writing an incomplete data/problems.json (exit code stays 1)",
    )
    args = parser.parse_args(argv)
    if args.workers < 1 or args.workers > MAX_WORKERS:
        parser.error(f"--workers must be between 1 and {MAX_WORKERS}")
    if args.retries < 1:
        parser.error("--retries must be >= 1")
    if args.delay < 0:
        parser.error("--delay must be >= 0")
    return args


def main(argv: Optional[List[str]] = None) -> int:
    args = parse_args(argv)
    try:
        entries = ensure_catalog(args)
        missing = fetch_all_questions(entries, args)
        missing_from_normalize, problems, warnings = normalize_all(entries, args)
        missing_all = sorted(set(missing) | set(missing_from_normalize))
        for warning in warnings[:30]:
            log(f"[warn] {warning}")
        if len(warnings) > 30:
            log(f"[warn] ... and {len(warnings) - 30} more warning(s)")
        return write_outputs(problems, missing_all, warnings, entries, args)
    except FetchError as exc:
        log(f"[fatal] {exc}")
        return 1
    except KeyboardInterrupt:
        log("[fatal] interrupted; completed raw responses are kept in data/raw/questions")
        return 130


if __name__ == "__main__":
    sys.exit(main())
