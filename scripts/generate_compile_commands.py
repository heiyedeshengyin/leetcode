#!/usr/bin/env python3
"""为 LeetCode 1–500 的 C++ 模板生成 clangd 使用的 compile_commands.json。

用法：
    python3 scripts/generate_compile_commands.py
    python3 scripts/generate_compile_commands.py --debug
    ./lc compdb
    ./lc compdb --debug

环境变量：
    CXX           编译器（默认 g++）
    LC_CXXFLAGS   编译参数（默认 "-std=c++17 -O2"）
    LC_DEBUG_CXXFLAGS  --debug 时的编译参数
                       （默认 "-std=c++17 -O0 -g -fno-omit-frame-pointer"）

生成的是 JSON Compilation Database 标准格式；clangd/VSCode clangd 插件会从
工作区根目录自动读取。文件路径采用绝对路径，工作区移动后请重新生成。
"""
from __future__ import annotations

import argparse
import json
import os
import shlex
import shutil
import sys
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DATA = ROOT / "data" / "problems.json"
DEFAULT_OUTPUT = ROOT / "compile_commands.json"
DEFAULT_FLAGS = "-std=c++17 -O2"
# 与 scripts/debug_build.py 使用的调试参数保持一致
DEFAULT_DEBUG_FLAGS = "-std=c++17 -O0 -g -fno-omit-frame-pointer"


def _compiler_path() -> str:
    name = os.environ.get("CXX") or "g++"
    found = shutil.which(name)
    return str(Path(found).resolve()) if found else name


def _flag_list(cxxflags: str | None = None, debug: bool = False) -> list[str]:
    if debug:
        raw = os.environ.get("LC_DEBUG_CXXFLAGS", DEFAULT_DEBUG_FLAGS)
    elif cxxflags is not None:
        raw = cxxflags
    else:
        raw = os.environ.get("LC_CXXFLAGS", DEFAULT_FLAGS)
    flags = shlex.split(raw)
    return flags or []


def build_entries(
    problems: list[dict[str, Any]],
    root: Path = ROOT,
    compiler: str | None = None,
    flags: list[str] | None = None,
) -> tuple[list[dict[str, Any]], list[int]]:
    """构造编译数据库条目；返回 (entries, 缺失的题号)。"""
    root = root.resolve()
    include_dir = root / "include"
    cxx = compiler if compiler is not None else _compiler_path()
    compile_flags = list(flags) if flags is not None else _flag_list()
    entries: list[dict[str, Any]] = []
    missing: list[int] = []
    for problem in sorted(problems, key=lambda p: int(p["id"])):
        if problem.get("problemType") != "algorithm" and not problem.get("isAlgorithm", False):
            continue
        pid = int(problem["id"])
        source = root / "problems" / f"{pid:04d}-{problem['slug']}" / "solution.cpp"
        if not source.exists():
            missing.append(pid)
            continue
        entries.append({
            "directory": str(root),
            "file": str(source),
            "arguments": [
                cxx,
                *compile_flags,
                "-I", str(include_dir),
                "-c", str(source),
            ],
        })
    return entries, missing


def write_compile_commands(
    root: Path = ROOT,
    problems: list[dict[str, Any]] | None = None,
    data_path: Path | None = None,
    output_path: Path | None = None,
    compiler: str | None = None,
    flags: list[str] | None = None,
) -> tuple[Path, int, list[int]]:
    """读取数据并写入 compile_commands.json，返回 (路径, 条目数, 缺失题号)。"""
    root = root.resolve()
    if problems is None:
        source = Path(data_path) if data_path is not None else DEFAULT_DATA
        with source.open(encoding="utf-8") as f:
            data = json.load(f)
        problems = data["problems"]
    entries, missing = build_entries(problems, root=root, compiler=compiler, flags=flags)
    target = Path(output_path) if output_path is not None else root / "compile_commands.json"
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("w", encoding="utf-8") as f:
        json.dump(entries, f, ensure_ascii=False, indent=2)
        f.write("\n")
    return target, len(entries), missing


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="生成 clangd 使用的 compile_commands.json（覆盖全部 C++ 题目模板）",
    )
    parser.add_argument("--data", default=str(DEFAULT_DATA), help="数据文件（默认 data/problems.json）")
    parser.add_argument("--output", default=str(DEFAULT_OUTPUT), help="输出路径（默认 compile_commands.json）")
    parser.add_argument("--compiler", help="编译器路径（默认为环境变量 CXX 或 g++）")
    mode_group = parser.add_mutually_exclusive_group()
    mode_group.add_argument(
        "--debug",
        action="store_true",
        help='生成 Debug 模式参数（默认 "-O0 -g -fno-omit-frame-pointer"，可用 LC_DEBUG_CXXFLAGS 覆盖）',
    )
    mode_group.add_argument("--cxxflags", help='自定义编译参数（默认环境变量 LC_CXXFLAGS 或 "-std=c++17 -O2"）')
    parser.add_argument("--quiet", action="store_true", help="只输出摘要")
    args = parser.parse_args(argv)

    data_path = Path(args.data)
    if not data_path.exists():
        print(f"错误: 找不到数据文件 {data_path}", file=sys.stderr)
        return 1
    try:
        with data_path.open(encoding="utf-8") as f:
            data = json.load(f)
    except (OSError, json.JSONDecodeError) as exc:
        print(f"错误: 无法读取 {data_path}: {exc}", file=sys.stderr)
        return 1
    problems = data.get("problems")
    if not isinstance(problems, list):
        print(f"错误: {data_path} 缺少 problems 数组", file=sys.stderr)
        return 1

    flags = _flag_list(args.cxxflags, debug=args.debug)
    try:
        target, count, missing = write_compile_commands(
            root=ROOT,
            problems=problems,
            output_path=Path(args.output),
            compiler=args.compiler,
            flags=flags,
        )
    except OSError as exc:
        print(f"错误: 无法写入编译数据库: {exc}", file=sys.stderr)
        return 1

    try:
        shown = target.resolve().relative_to(ROOT.resolve())
    except ValueError:
        shown = target.resolve()
    compiler = args.compiler or _compiler_path()
    print(f"已生成 {shown}: {count} 个 C++ 编译单元")
    print(f"  编译器: {compiler}")
    print(f"  模式: {'Debug' if args.debug else '默认'}")
    print(f"  参数: {' '.join(flags)} + -I include")
    if args.debug:
        print("  提示: 需要恢复默认（-O2）数据库时运行 ./lc compdb；"
              "想同时保留两份可用 -o 指定另一路径。")
    if missing:
        print(f"  警告: {len(missing)} 个模板文件缺失: {missing[:10]}"
              + (" ..." if len(missing) > 10 else ""), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
