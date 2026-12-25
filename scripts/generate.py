#!/usr/bin/env python3
"""从 data/problems.json 生成 LeetCode 1–500 的 C++ 模板与本地测试。

设计目标：
* 每题一个可直接阅读/修改的文件；模板里保留 LeetCode 风格的类和方法签名；
* 免费题自动嵌入官方样例（输入来自题面，输出用于本地判题）；
* 会员题无题面时仍生成签名与可运行的手动核对样例；
* 所有 C++ 文件共享 include/lc.hpp，支持 ./lc run 与 ./lc bench；
* 数据库/Shell 题不伪造 C++ 模板，生成说明文档。

运行：python3 scripts/generate.py [--data data/problems.json] [--only 1,2,3]
"""
from __future__ import annotations

import argparse
import ast
import json
import re
import shutil
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DATA = ROOT / "data" / "problems.json"
PROBLEMS_DIR = ROOT / "problems"

TODO = "// TODO(leetcode): 在这里写你的解法"


# ===========================================================================
# 基础工具
# ===========================================================================

def zh_title(p: dict) -> str:
    return p.get("titleZh") or p.get("title") or "?"


def full_title(p: dict) -> str:
    zh = p.get("titleZh")
    en = p.get("title") or ""
    if zh and en and zh != en:
        return f"{zh} ({en})"
    return en or zh or "?"


def tags_text(p: dict) -> str:
    tags = []
    for t in p.get("topics") or []:
        if not isinstance(t, dict):
            continue
        name = t.get("nameZh") or t.get("translatedName") or t.get("name") or t.get("slug")
        if name:
            tags.append(str(name))
    return "、".join(tags)


def cpp_string_literal(value: str) -> str:
    """UTF-8 C++ 字符串字面量（保留 Unicode，转义控制字符）。"""
    out = ['"']
    for ch in value:
        code = ord(ch)
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch == "\t":
            out.append("\\t")
        elif code < 32 or code == 127:
            out.append(f"\\{code:03o}")
        else:
            out.append(ch)
    out.append('"')
    return "".join(out)


def cpp_char_literal(ch: str) -> str:
    if len(ch) != 1:
        ch = ch[0] if ch else " "
    if ch == "'":
        return "'\\''"
    if ch == "\\":
        return "'\\\\'"
    if ch == "\n":
        return "'\\n'"
    if ch == "\r":
        return "'\\r'"
    if ch == "\t":
        return "'\\t'"
    code = ord(ch)
    if code < 32 or code == 127:
        return f"'\\{code:03o}'"
    return f"'{ch}'"


def c_ident(name: str) -> str:
    """避免与 C++ 关键字及生成代码里的变量冲突。"""
    keywords = {
        "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
        "bool", "break", "case", "catch", "char", "class", "compl", "concept",
        "const", "consteval", "constexpr", "constinit", "const_cast", "continue",
        "co_await", "co_return", "co_yield", "decltype", "default", "delete",
        "do", "double", "dynamic_cast", "else", "enum", "explicit", "export",
        "extern", "false", "float", "for", "friend", "goto", "if", "inline",
        "int", "long", "mutable", "namespace", "new", "noexcept", "not", "not_eq",
        "nullptr", "operator", "or", "or_eq", "private", "protected", "public",
        "register", "reinterpret_cast", "requires", "return", "short", "signed",
        "sizeof", "static", "static_assert", "static_cast", "struct", "switch",
        "template", "this", "thread_local", "throw", "true", "try", "typedef",
        "typeid", "typename", "union", "unsigned", "using", "virtual", "void",
        "volatile", "wchar_t", "while", "xor", "xor_eq",
    }
    reserved = {
        "solver", "lc_result", "lc_out", "lc_value", "lc_first", "lc_append",
        "lc_k", "lc_nodes", "main", "std",
    }
    if not re.fullmatch(r"[A-Za-z_]\w*", name or ""):
        name = "arg"
    if name in keywords or name in reserved:
        name += "_"
    return name


# ===========================================================================
# 宽容输入/输出解析（支持单引号字符、true/false/null、中文逗号、尾随标点）
# ===========================================================================

class _TolerantParser:
    def __init__(self, text: str):
        self.s = text
        self.i = 0
        self.n = len(text)

    def skip(self) -> None:
        while self.i < self.n and self.s[self.i] in " \t\r\n":
            self.i += 1

    def parse(self) -> Any:
        self.skip()
        if self.i >= self.n:
            raise ValueError("输入意外结束")
        ch = self.s[self.i]
        if ch in "[{":
            return self._container()
        if ch in "\"'":
            start = self.i
            quote = ch
            self.i += 1
            while self.i < self.n and self.s[self.i] != quote:
                if self.s[self.i] == "\\":
                    self.i += 1
                self.i += 1
            if self.i >= self.n:
                raise ValueError("字符串没有结束引号")
            self.i += 1
            token = self.s[start:self.i]
            # 输入中可能出现 'A' 这类字符，ast 可处理大多数转义
            try:
                return ast.literal_eval(token)
            except Exception:
                return token[1:-1]
        for literal, value in (("true", True), ("false", False), ("null", None)):
            if self.s.startswith(literal, self.i) and (
                self.i + len(literal) >= self.n
                or not (self.s[self.i + len(literal)].isalnum() or self.s[self.i + len(literal)] == "_")
            ):
                self.i += len(literal)
                return value
        m = re.match(r"-?(?:\d+\.\d*|\.\d+|\d+)(?:[eE][+-]?\d+)?", self.s[self.i:])
        if m:
            token = m.group(0)
            self.i += len(token)
            return float(token) if ("." in token or "e" in token.lower()) else int(token)
        raise ValueError(f"无法解析输入（位置 {self.i}: {self.s[self.i:self.i + 20]!r}）")

    def _container(self) -> Any:
        opener = self.s[self.i]
        closer = "]" if opener == "[" else "}"
        self.i += 1
        self.skip()
        if self.i < self.n and self.s[self.i] == closer:
            self.i += 1
            return [] if opener == "[" else {}
        items: list[Any] = []
        while True:
            self.skip()
            if opener == "{":
                if self.s[self.i] in "\"'":
                    key = self.parse()
                else:
                    m = re.match(r"[A-Za-z_]\w*", self.s[self.i:])
                    if not m:
                        raise ValueError("对象键无效")
                    key = m.group(0)
                    self.i += len(key)
                self.skip()
                if self.i >= self.n or self.s[self.i] != ":":
                    raise ValueError("对象缺少冒号")
                self.i += 1
                items.append((key, self.parse()))
            else:
                items.append(self.parse())
            self.skip()
            if self.i < self.n and self.s[self.i] in ",，":
                self.i += 1
                self.skip()
                if self.i < self.n and self.s[self.i] == closer:
                    self.i += 1
                    break
                continue
            if self.i < self.n and self.s[self.i] == closer:
                self.i += 1
                break
            raise ValueError(f"数组/对象分隔符错误（位置 {self.i}）")
        if opener == "{":
            return dict(items)
        return items

    def parse_items(self) -> list[Any]:
        """解析参数列表（允许 name = value、空格/换行/逗号分隔）。"""
        items: list[Any] = []
        while True:
            self.skip()
            while self.i < self.n and self.s[self.i] in ",，;；.。":
                self.i += 1
                self.skip()
            if self.i >= self.n:
                break
            m = re.match(r"[A-Za-z_]\w*\s*=", self.s[self.i:])
            if m:
                self.i += m.end()
            items.append(self.parse())
        return items


def parse_input_items(text: str) -> list[Any]:
    return _TolerantParser(text).parse_items()


def parse_jsonish(text: str) -> Any:
    return _TolerantParser(text).parse()


def to_json_text(value: Any) -> str:
    """紧凑 JSON（供 C++ suite 的 expected 使用）。"""
    return json.dumps(value, ensure_ascii=False, separators=(",", ":"))


# ===========================================================================
# 类型系统
# ===========================================================================

CPP_TYPES = {
    "integer": "int",
    "integer[]": "vector<int>",
    "list<integer>": "vector<int>",
    "integer[][]": "vector<vector<int>>",
    "list<list<integer>>": "vector<vector<int>>",
    "string": "string",
    "string[]": "vector<string>",
    "list<string>": "vector<string>",
    "list<list<string>>": "vector<vector<string>>",
    "character": "char",
    "character[]": "vector<char>",
    "character[][]": "vector<vector<char>>",
    "boolean": "bool",
    "double": "double",
    "double[]": "vector<double>",
    "TreeNode": "TreeNode*",
    "TreeNode[]": "vector<TreeNode*>",
    "list<TreeNode>": "vector<TreeNode*>",
    "ListNode": "ListNode*",
    "ListNode[]": "vector<ListNode*>",
    "void": "void",
}

VECTOR_TYPES = {
    "integer[]", "list<integer>", "integer[][]", "list<list<integer>>",
    "string[]", "list<string>", "list<list<string>>", "character[]",
    "character[][]", "double[]", "TreeNode[]", "list<TreeNode>", "ListNode[]",
}
FLOAT_TYPES = {"double", "double[]"}
POINTER_TYPES = {"TreeNode", "ListNode"}


def cpp_base_type(t: str) -> str:
    if t not in CPP_TYPES:
        raise KeyError(f"未支持的元数据类型: {t}")
    return CPP_TYPES[t]


def cpp_param_type(t: str) -> str:
    base = cpp_base_type(t)
    if t in VECTOR_TYPES:
        return base + "&"
    return base


def cpp_signature(method_name: str, params: list[dict], ret_type: str | None) -> str:
    args = ", ".join(f"{cpp_param_type(p['type'])} {c_ident(p['name'])}" for p in params)
    if ret_type is None:
        return f"{method_name}({args})"
    return f"{cpp_base_type(ret_type)} {method_name}({args})"


def default_return(ret_type: str | None) -> str | None:
    if ret_type in (None, "void"):
        return None
    if ret_type == "integer":
        return "return 0;"
    if ret_type == "boolean":
        return "return false;"
    if ret_type == "double":
        return "return 0.0;"
    if ret_type == "string":
        return 'return "";'
    if ret_type == "character":
        return "return ' ';"
    if ret_type in ("TreeNode", "ListNode"):
        return "return nullptr;"
    if ret_type in VECTOR_TYPES or ret_type in ("list<TreeNode>", "list<NestedInteger>"):
        return "return {};"
    raise KeyError(f"无法为返回类型生成占位值: {ret_type}")


def is_double_type(t: str | None) -> bool:
    return t in FLOAT_TYPES


def cpp_expr(t: str, value: Any, name_hint: str = "") -> str:
    """把解析后的输入值转成 C++ 表达式。"""
    if t == "integer":
        if isinstance(value, bool) or not isinstance(value, int):
            raise ValueError(f"integer 类型收到 {value!r}")
        return str(value)
    if t == "boolean":
        return "true" if bool(value) else "false"
    if t == "double":
        return repr(float(value))
    if t == "string":
        if not isinstance(value, str):
            raise ValueError(f"string 类型收到 {value!r}")
        return cpp_string_literal(value)
    if t == "character":
        if isinstance(value, str):
            if len(value) != 1:
                raise ValueError(f"character 类型收到 {value!r}")
            return cpp_char_literal(value)
        raise ValueError(f"character 类型收到 {value!r}")
    if t == "integer[]" or t == "list<integer>":
        if not isinstance(value, list) or any(isinstance(x, bool) or not isinstance(x, int) for x in value):
            raise ValueError(f"{t} 类型收到 {value!r}")
        return "{" + ", ".join(str(x) for x in value) + "}"
    if t == "double[]":
        if not isinstance(value, list):
            raise ValueError(f"{t} 类型收到 {value!r}")
        return "{" + ", ".join(repr(float(x)) for x in value) + "}"
    if t == "string[]" or t == "list<string>":
        if not isinstance(value, list) or any(not isinstance(x, str) for x in value):
            raise ValueError(f"{t} 类型收到 {value!r}")
        return "{" + ", ".join(cpp_string_literal(x) for x in value) + "}"
    if t == "character[]":
        if not isinstance(value, list):
            raise ValueError(f"{t} 类型收到 {value!r}")
        return "{" + ", ".join(cpp_char_literal(str(x)) for x in value) + "}"
    if t in ("integer[][]", "list<list<integer>>"):
        rows = []
        for row in value:
            if not isinstance(row, list):
                raise ValueError(f"{t} 类型收到 {value!r}")
            rows.append("{" + ", ".join(str(x) for x in row) + "}")
        return "{" + ", ".join(rows) + "}"
    if t == "list<list<string>>":
        rows = []
        for row in value:
            if not isinstance(row, list) or any(not isinstance(x, str) for x in row):
                raise ValueError(f"{t} 类型收到 {value!r}")
            rows.append("{" + ", ".join(cpp_string_literal(x) for x in row) + "}")
        return "{" + ", ".join(rows) + "}"
    if t == "character[][]":
        rows = []
        for row in value:
            if not isinstance(row, list):
                raise ValueError(f"{t} 类型收到 {value!r}")
            rows.append("{" + ", ".join(cpp_char_literal(str(x)) for x in row) + "}")
        return "{" + ", ".join(rows) + "}"
    if t == "ListNode":
        if not isinstance(value, list) or any(isinstance(x, bool) or not isinstance(x, int) for x in value):
            raise ValueError(f"ListNode 类型收到 {value!r}")
        return "lc::make_list({" + ", ".join(str(x) for x in value) + "})"
    if t == "TreeNode":
        if value is None:
            value = []
        if not isinstance(value, list):
            raise ValueError(f"TreeNode 类型收到 {value!r}")
        items = []
        for x in value:
            if x is None:
                items.append("std::nullopt")
            elif isinstance(x, bool) or not isinstance(x, int):
                raise ValueError(f"TreeNode 类型收到 {value!r}")
            else:
                items.append(str(x))
        return "lc::make_tree({" + ", ".join(items) + "})"
    if t == "ListNode[]":
        if not isinstance(value, list):
            raise ValueError(f"ListNode[] 类型收到 {value!r}")
        parts = []
        for item in value:
            if not isinstance(item, list) or any(isinstance(x, bool) or not isinstance(x, int) for x in item):
                raise ValueError(f"ListNode[] 类型收到 {value!r}")
            parts.append("lc::make_list({" + ", ".join(str(x) for x in item) + "})")
        return "{" + ", ".join(parts) + "}"
    raise KeyError(f"无法构造类型 {t} 的输入")


def cpp_value_valid(t: str, v: Any) -> bool:
    """粗略检查一个样例输出/输入值是否符合元数据类型。"""
    if t == "integer":
        return isinstance(v, int) and not isinstance(v, bool)
    if t == "boolean":
        return isinstance(v, bool)
    if t == "double":
        return isinstance(v, (int, float)) and not isinstance(v, bool)
    if t in ("string", "character"):
        return isinstance(v, str)
    if t in (
        "integer[]", "integer[][]", "string[]", "list<integer>", "list<string>",
        "list<list<integer>>", "list<list<string>>", "list<TreeNode>", "TreeNode",
        "ListNode", "character[]", "character[][]", "double[]", "ListNode[]",
    ):
        return isinstance(v, list) or v is None
    return True


# ===========================================================================
# 数据准备
# ===========================================================================

@dataclass
class Sample:
    input_text: str
    input_values: list[Any]
    output_text: str | None = None
    output_value: Any = None
    name: str = "样例"
    source: str = ""


def function_samples(p: dict) -> list[Sample]:
    """为普通函数题准备样例（免费题用题面样例，会员题用输入做手动核对）。"""
    md = p["metaData"]
    params = md.get("params") or []
    n = len(params)
    samples: list[Sample] = []
    if not p.get("paidOnly") and p.get("examples"):
        for i, ex in enumerate(p["examples"]):
            raw_in = ex.get("input", "")
            try:
                vals = parse_input_items(raw_in)
            except Exception:
                continue
            if len(vals) != n:
                continue
            try:
                out_val = parse_jsonish(ex.get("output", ""))
            except Exception:
                out_val = None
                out_ok = False
            else:
                out_ok = True
            samples.append(Sample(
                input_text=raw_in, input_values=vals,
                output_text=ex.get("output"), output_value=out_val if out_ok else None,
                name=f"样例 {i + 1}", source="example",
            ))
            if not out_ok:
                samples[-1].output_text = None
        return samples
    # 会员题：只有输入，没有题面；仍然生成可运行的手动核对样例
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        try:
            vals = parse_input_items(raw)
        except Exception:
            continue
        if len(vals) != n:
            continue
        samples.append(Sample(
            input_text=raw, input_values=vals, name=f"样例 {i + 1}", source="manual",
        ))
    return samples


# ===========================================================================
# 模板头部 / 通用片段
# ===========================================================================

def file_header(p: dict, extra_notes: list[str] | None = None) -> str:
    lines = [
        "// ============================================================",
        f"// LeetCode {p['id']}. {full_title(p)}",
        f"// 难度：{p.get('difficultyZh') or p.get('difficulty')}    "
        f"标签：{tags_text(p) or '无'}",
        f"// 链接：https://leetcode.cn/problems/{p['slug']}/",
        "// ============================================================",
        f"// 用法：./lc run {p['id']}      编译并运行样例",
        f"//       ./lc bench {p['id']}    分析执行用时与内存消耗",
        f"//       ./lc show {p['id']} --statement   查看本地题面",
        "// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。",
    ]
    if p.get("paidOnly"):
        lines.append("// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。")
    for note in extra_notes or []:
        for i, part in enumerate(note.splitlines()):
            lines.append(f"// {part}")
    lines.extend([
        "// ============================================================",
        '#include "../../include/lc.hpp"',
        "",
        "using namespace std;",
        "",
    ])
    return "\n".join(lines)


def suite_title(p: dict) -> str:
    return f"{p['id']}. {full_title(p)}"


def cpp_sample_setup(p: dict, sample: Sample) -> tuple[list[str], list[str]]:
    """为普通函数题生成参数变量声明；返回 (声明代码行, 参数变量名)。"""
    md = p["metaData"]
    params = md.get("params") or []
    lines: list[str] = []
    names: list[str] = []
    for param, value in zip(params, sample.input_values):
        t = param["type"]
        name = c_ident(param["name"])
        try:
            expr = cpp_expr(t, value)
        except Exception as exc:
            raise ValueError(f"参数 {param['name']} 构造失败: {exc}") from exc
        if t in VECTOR_TYPES:
            lines.append(f"        {cpp_base_type(t)} {name} = {expr};")
        else:
            lines.append(f"        auto {name} = {expr};")
        names.append(name)
    return lines, names


def bool_compare(p: dict) -> str:
    """返回 lc::Compare::* 的表达式。"""
    md = p["metaData"]
    ret = (md.get("return") or {}).get("type")
    if is_double_type(ret):
        return "lc::Compare::Float"
    if p["id"] in UNORDERED_DEEP_IDS:
        return "lc::Compare::UnorderedDeep"
    if p["id"] in UNORDERED_IDS:
        return "lc::Compare::Unordered"
    return "lc::Compare::Exact"


# 由 LeetCode 的“任意顺序返回”/多解题意整理的比较方式
UNORDERED_IDS = {
    1, 15, 17, 18, 22, 30, 39, 40, 46, 47, 51, 77, 78, 90, 93, 95, 113, 126,
    131, 140, 187, 212, 216, 229, 241, 247, 249, 254, 257, 260, 267, 282, 301, 310,
    320, 336, 347, 349, 350, 373, 401, 417, 425, 438, 442, 448, 472, 491,
}
# 内层数组也不区分顺序（组合/子集题、异位词分组）；排列题不适用
UNORDERED_DEEP_IDS = {15, 18, 39, 40, 49, 77, 78, 90, 216, 254}
# 官方有多个合法答案，或输出不是可直接比较的 JSON；采用手动核对
FORCE_MANUAL_IDS = {5, 89, 108, 109, 162, 166, 210, 280, 324, 368, 450, 451}
# 返回值 + 原地修改前缀的题，单独生成
PREFIX_RETURN_IDS = {26, 27, 80, 443}
# 会员题无题面时注定的手动核对；随机输出题见后
MANUAL_ALWAYS_IDS = {281, 271, 426, 431, 428, 157, 158, 277, 277, 489, 339, 364}


# ===========================================================================
# 普通函数题生成
# ===========================================================================

def build_function_tests(p: dict) -> str:
    """生成函数题的 suite.add(...) 调用片段。"""
    md = p["metaData"]
    ret_type = (md.get("return") or {}).get("type")
    out_meta = md.get("output")
    method_name = md.get("name") or ""
    params = md.get("params") or []
    samples = function_samples(p)
    manual_all = p["id"] in FORCE_MANUAL_IDS or p["id"] in MANUAL_ALWAYS_IDS or p.get("paidOnly", False)
    chunks: list[str] = []
    if not samples:
        chunks.append(
            '    suite.add_manual("无法自动构造样例输入", "", []() -> std::string {\n'
            '        return "（请自行在 main 中调用 suite.add 添加测试）";\n'
            "    });"
        )
        return "\n".join(chunks)
    for idx, sample in enumerate(samples):
        try:
            setup_lines, arg_names = cpp_sample_setup(p, sample)
        except Exception:
            continue
        call_args = ", ".join(arg_names)
        # 判题方式
        is_manual = manual_all or sample.output_text is None
        expected_json = ""
        compare_expr = "lc::Compare::Exact"
        if not is_manual:
            out_val = sample.output_value
            # 类型粗校验
            target_type = None
            if out_meta:
                out_idx = out_meta.get("paramindex", 0)
                if out_meta.get("size") == "ret":
                    target_type = ret_type  # 本文件不处理前缀返回题
                else:
                    target_type = params[out_idx]["type"]
            elif ret_type == "void":
                target_type = None
            else:
                target_type = ret_type
            if target_type and not cpp_value_valid(target_type, out_val):
                is_manual = True
            if not is_manual:
                expected_json = to_json_text(out_val)
                compare_expr = bool_compare(p)

        # 构造调用体
        call_lines: list[str] = []
        if ret_type == "void":
            if out_meta:
                out_idx = out_meta.get("paramindex", 0)
                out_name = arg_names[out_idx]
                call_lines.append(
                    f"        lc::timed([&] {{ solver.{method_name}({call_args}); }});"
                )
                call_lines.append(f"        return lc::to_json({out_name});")
            else:
                call_lines.append(
                    f"        lc::timed([&] {{ solver.{method_name}({call_args}); }});"
                )
                call_lines.append('        return "null";')
        else:
            call_lines.append(
                f"        auto lc_result = lc::timed([&] {{ return solver.{method_name}({call_args}); }});"
            )
            call_lines.append("        return lc::to_json(lc_result);")

        body = ["        Solution solver;", *setup_lines, *call_lines]
        fn_body = "\n".join(body)
        inp_literal = cpp_string_literal(sample.input_text)
        name_literal = cpp_string_literal(sample.name)
        if is_manual:
            chunks.append(
                f"    suite.add_manual({name_literal}, {inp_literal}, []() -> std::string {{\n"
                f"{fn_body}\n"
                "    });"
            )
        else:
            exp_literal = cpp_string_literal(expected_json)
            chunks.append(
                f"    suite.add({name_literal}, {inp_literal}, {exp_literal}, []() -> std::string {{\n"
                f"{fn_body}\n"
                f"    }}, {compare_expr});"
            )
    if not chunks:
        chunks.append(
            '    suite.add_manual("无法自动构造样例输入", "", []() -> std::string {\n'
            '        return "（请自行在 main 中调用 suite.add 添加测试）";\n'
            "    });"
        )
    return "\n".join(chunks)


def class_code_function(p: dict, extra_notes: list[str] | None = None) -> str:
    md = p["metaData"]
    name = md.get("name") or ""
    params = md.get("params") or []
    ret_type = (md.get("return") or {}).get("type")
    if ret_type is None:
        raise KeyError("函数题缺少返回类型")
    sig = cpp_signature(name, params, ret_type)
    default = default_return(ret_type)
    lines = [
        "class Solution {",
        "public:",
        f"    {sig} {{",
        f"        {TODO}",
    ]
    if default:
        lines.append(f"        {default}")
    lines.extend(["    }", "};", ""])
    return "\n".join(lines)


def generate_function(p: dict) -> str:
    md = p["metaData"]
    params = md.get("params") or []
    ret_type = (md.get("return") or {}).get("type")
    for param in params:
        if param["type"] not in CPP_TYPES:
            raise KeyError(f"参数类型不在通用映射中: {param['type']}")
    if ret_type not in CPP_TYPES:
        raise KeyError(f"返回类型不在通用映射中: {ret_type}")
    notes: list[str] = []
    if p["id"] in FORCE_MANUAL_IDS:
        notes.append("说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。")
    if p.get("paidOnly"):
        notes.append("说明：会员题无本地题面/官方输出，样例输出为手动核对。")
    if p["id"] in UNORDERED_IDS or p["id"] in UNORDERED_DEEP_IDS:
        notes.append("判题：结果对顺序不敏感，本地会按多重集合比较。")
    if p["id"] in UNORDERED_DEEP_IDS:
        notes[-1] = "判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。"
    if p["id"] in FLOAT_IDS:
        notes.append("判题：浮点结果默认按 1e-5 容差比较。")
    code = file_header(p, notes)
    code += class_code_function(p, extra_notes=None)
    tests = build_function_tests(p)
    code += "\n// ============================================================\n"
    code += "// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）\n"
    code += "// ============================================================\n"
    code += "int main(int argc, char** argv) {\n"
    code += f"    lc::TestSuite suite({cpp_string_literal(suite_title(p))});\n"
    code += tests + "\n"
    code += "    return suite.run(argc, argv);\n"
    code += "}\n"
    return code


FLOAT_IDS = {4, 50, 399, 480}


# ===========================================================================
# 设计题生成
# ===========================================================================

def design_meta(p: dict) -> dict:
    md = p["metaData"]
    if not md or "classname" not in md or "methods" not in md:
        raise KeyError("缺少设计题元数据")
    return md


def is_c_only_param(param: dict) -> bool:
    """LeetCode 元数据里给 C 语言驱动的额外长度参数，C++ 签名没有。"""
    if param.get("lang") == "c":
        return True
    name = param.get("name") or ""
    return name in {
        "wordsSize", "dictionarySize", "numsSize", "matrixRowSize",
        "matrixColSize", "rectsSize",
    } or param.get("value") in {"size_1", "col_size_1"}


def design_params(params: list[dict]) -> list[dict]:
    return [x for x in params if not is_c_only_param(x)]


def class_code_design(p: dict) -> str:
    md = design_meta(p)
    cls = md["classname"]
    ctor_params = design_params((md.get("constructor") or {}).get("params") or [])
    methods = md.get("methods") or []
    lines = [f"class {cls} {{", "public:"]
    # 构造函数
    ctor_sig = f"{cls}(" + ", ".join(
        f"{cpp_param_type(x['type'])} {c_ident(x['name'])}" for x in ctor_params
    ) + ")"
    lines.extend([
        f"    {ctor_sig} {{",
        f"        {TODO}",
        "    }",
        "",
    ])
    for method in methods:
        ret = (method.get("return") or {}).get("type")
        sig = cpp_signature(method["name"], design_params(method.get("params") or []), ret)
        lines.append(f"    {sig} {{")
        lines.append(f"        {TODO}")
        default = default_return(ret)
        if default:
            lines.append(f"        {default}")
        lines.append("    }")
        lines.append("")
    lines[-1] = "};"
    lines.append("")
    return "\n".join(lines)


def cpp_design_arg_expr(t: str, value: Any) -> str:
    if t in VECTOR_TYPES:
        return f"{cpp_base_type(t)}{cpp_expr(t, value)}"
    return cpp_expr(t, value)


def design_sample_data(p: dict) -> tuple[list[str], list[list[Any]], str | None, Any] | None:
    raw_examples = p.get("jsonExampleTestcases") or []
    if not raw_examples:
        return None
    raw = raw_examples[0]
    lines = [x for x in raw.splitlines() if x.strip()]
    if len(lines) < 2:
        return None
    try:
        ops = parse_jsonish(lines[0])
        args = parse_jsonish("\n".join(lines[1:]))
    except Exception:
        return None
    if not isinstance(ops, list) or not isinstance(args, list) or len(ops) != len(args):
        return None
    expected_raw = None
    expected_val = None
    if p.get("examples"):
        expected_raw = p["examples"][0].get("output")
        try:
            expected_val = parse_jsonish(expected_raw) if expected_raw is not None else None
        except Exception:
            expected_raw = None
            expected_val = None
    return ops, args, expected_raw, expected_val


def build_design_tests(p: dict) -> str:
    md = design_meta(p)
    cls = md["classname"]
    methods = {m["name"]: m for m in md.get("methods") or []}
    ctor_params = design_params((md.get("constructor") or {}).get("params") or [])
    data = design_sample_data(p)
    if data is None:
        return (
            '    suite.add_manual("无法自动构造样例输入", "", []() -> std::string {\n'
            '        return "（请自行在 main 中调用 suite.add 添加测试）";\n'
            "    });"
        )
    ops, arg_lists, expected_raw, expected_val = data
    if ops[0] != cls:
        raise ValueError(f"设计题构造操作 {ops[0]} 与类名 {cls} 不一致")
    if len(arg_lists[0]) != len(ctor_params):
        raise ValueError("构造函数参数数量不一致")
    # 生成方法映射检查
    call_lines: list[str] = []
    # 初始化结果收集器声明由外层生成；这里生成 timed lambda 里的操作序列
    ctor_args: list[str] = []
    inner: list[str] = []
    # 构造参数变量
    for j, (param, value) in enumerate(zip(ctor_params, arg_lists[0])):
        t = param["type"]
        if t not in CPP_TYPES:
            raise KeyError(f"设计题构造参数不支持: {t}")
        var = f"lc_ctor_{j}"
        expr = cpp_design_arg_expr(t, value)
        if t in VECTOR_TYPES:
            inner.append(f"            {cpp_base_type(t)} {var} = {expr};")
        else:
            inner.append(f"            auto {var} = {expr};")
        ctor_args.append(var)
    if ctor_args:
        inner.append(f"            {cls} solver({', '.join(ctor_args)});")
    else:
        inner.append(f"            {cls} solver;")
    inner.append('            lc_append("null");')
    for op, argv in zip(ops[1:], arg_lists[1:]):
        if op not in methods:
            raise KeyError(f"设计题元数据缺少方法 {op}")
        method = methods[op]
        params = design_params(method.get("params") or [])
        if len(argv) != len(params):
            raise ValueError(f"{op} 参数数量不一致")
        ret = (method.get("return") or {}).get("type")
        call_args = []
        inner.append("            {")
        for j, (param, value) in enumerate(zip(params, argv)):
            t = param["type"]
            if t not in CPP_TYPES:
                raise KeyError(f"设计题方法参数不支持: {t}")
            var = f"lc_arg_{j}"
            expr = cpp_design_arg_expr(t, value)
            if t in VECTOR_TYPES:
                inner.append(f"                {cpp_base_type(t)} {var} = {expr};")
            else:
                inner.append(f"                auto {var} = {expr};")
            call_args.append(var)
        args_code = ", ".join(call_args)
        if ret == "void":
            inner.append(f"                solver.{op}({args_code});")
            inner.append('                lc_append("null");')
        else:
            if ret not in CPP_TYPES:
                raise KeyError(f"设计题方法返回类型不支持: {ret}")
            inner.append(f"                auto lc_value = solver.{op}({args_code});")
            inner.append("                lc_append(lc::to_json(lc_value));")
        inner.append("            }")
    lambda_body = "\n".join(inner)

    manual = bool(p.get("paidOnly")) or p["id"] in RANDOM_DESIGN_IDS
    expected_text = None
    compare_expr = "lc::Compare::Exact"
    if not manual and expected_val is not None:
        if not isinstance(expected_val, list) or len(expected_val) != len(ops):
            manual = True
        else:
            expected_text = to_json_text(expected_val)
            if any(is_double_type((m.get("return") or {}).get("type")) for m in methods.values()):
                compare_expr = "lc::Compare::Float"
    else:
        manual = True

    fn = (
        "    suite.%s(%s, %s, %s[]() -> std::string {\n"
        "        std::string lc_out = \"[\";\n"
        "        bool lc_first = true;\n"
        "        auto lc_append = [&](const std::string& piece) {\n"
        "            if (!lc_first) lc_out += \",\";\n"
        "            lc_first = false;\n"
        "            lc_out += piece;\n"
        "        };\n"
        "        lc::timed([&] {\n"
        "%s\n"
        "        });\n"
        "        lc_out += \"]\";\n"
        "        return lc_out;\n"
        "    }%s);"
    )
    inp_literal = cpp_string_literal(p["examples"][0]["input"] if p.get("examples") else (
        (p.get("jsonExampleTestcases") or [""])[0]
    ))
    if manual:
        return fn % ("add_manual", cpp_string_literal("样例 1"), inp_literal, "", lambda_body, "")
    return fn % (
        "add", cpp_string_literal("样例 1"), inp_literal,
        cpp_string_literal(expected_text) + ", ", lambda_body, f", {compare_expr}",
    )


RANDOM_DESIGN_IDS = {380, 381, 382, 384, 398, 432, 478, 497}


def generate_design(p: dict) -> str:
    md = design_meta(p)
    notes = []
    if p.get("paidOnly"):
        notes.append("说明：会员题无本地官方输出，样例结果需手动核对。")
    if p["id"] == 432:
        notes.append("说明：本题允许返回任意最大/最小 key，本地样例只运行并打印结果，请手动核对。")
    elif p["id"] in RANDOM_DESIGN_IDS:
        notes.append("说明：本题包含随机输出，本地样例只运行并打印结果，请手动核对或结合题意判断。")
    code = file_header(p, notes)
    code += class_code_design(p)
    tests = build_design_tests(p)
    code += "\n// ============================================================\n"
    code += "// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）\n"
    code += "// ============================================================\n"
    code += "int main(int argc, char** argv) {\n"
    code += f"    lc::TestSuite suite({cpp_string_literal(suite_title(p))});\n"
    code += tests + "\n"
    code += "    return suite.run(argc, argv);\n"
    code += "}\n"
    return code


# ===========================================================================
# 非 C++ 题占位文档
# ===========================================================================

def generate_placeholder(p: dict) -> str:
    kind_zh = "数据库（SQL）" if p["problemType"] == "database" else "Shell"
    body = f"""# {p['id']}. {full_title(p)}

- 难度：{p.get('difficultyZh') or p.get('difficulty')}
- 类型：{kind_zh}
- 链接：https://leetcode.cn/problems/{p['slug']}/

本题是 {kind_zh} 题，没有 C++ 算法函数签名，因此本工作区不为它生成可编译的 C++ 模板。
你可以在上面的链接中用 SQL/Shell 完成，或参考对应题解；工作区内保留此说明以维持 1–500 的完整编号。

## 原始题面（来自本地缓存）
"""
    text = html_to_text(p.get("contentZhHtml") or p.get("contentHtml") or "")
    body += "\n" + (text if text else "（本地无题面，请打开链接查看。）") + "\n"
    return body


def html_to_text(raw: str) -> str:
    if not raw:
        return ""
    text = raw
    text = re.sub(r"<br\s*/?>", "\n", text, flags=re.I)
    text = re.sub(r"</(?:p|div|pre|li|tr|h[1-6]|table|ul|ol)\s*>", "\n", text, flags=re.I)
    text = re.sub(r"<li[^>]*>", "- ", text, flags=re.I)
    text = re.sub(r"</t[dh]\s*>", "  ", text, flags=re.I)
    text = re.sub(r"<[^>]+>", "", text)
    text = html_unescape(text).replace("\u00a0", " ")
    text = re.sub(r"[ \t]+\n", "\n", text)
    text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip()


def html_unescape(text: str) -> str:
    import html as _html
    return _html.unescape(text)


# ===========================================================================
# 特殊题目入口（在后续代码中实现）
# ===========================================================================

SPECIAL_HANDLERS: dict[int, Any] = {}


def generate_one(p: dict) -> tuple[str, str]:
    """返回 (相对题目目录, 文件内容)。"""
    if p.get("problemType") != "algorithm":
        return "README.md", generate_placeholder(p)
    if p["id"] in SPECIAL_HANDLERS:
        return "solution.cpp", SPECIAL_HANDLERS[p["id"]](p)
    if p.get("isDesign") and p.get("metaData") and p["metaData"].get("methods") is not None:
        return "solution.cpp", generate_design(p)
    return "solution.cpp", generate_function(p)


def parse_only(values: list[str]) -> set[int] | None:
    if not values:
        return None
    out: set[int] = set()
    for token in values:
        for part in token.split(","):
            part = part.strip()
            m = re.fullmatch(r"(\d+)\s*-\s*(\d+)", part)
            if m:
                a, b = int(m.group(1)), int(m.group(2))
                out.update(range(min(a, b), max(a, b) + 1))
            elif part:
                out.add(int(part))
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="生成 LeetCode 1–500 的 C++ 模板与测试")
    ap.add_argument("--data", default=str(DEFAULT_DATA), help="data/problems.json 路径")
    ap.add_argument("--only", nargs="+", action="extend", default=[], help="只生成指定题号（如 1 或 1-10）")
    ap.add_argument("--force", action="store_true", help="覆盖已存在的文件（会丢弃你写过的代码，慎用）")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args(argv)

    data_path = Path(args.data)
    if not data_path.exists():
        print(f"错误: 找不到数据文件 {data_path}", file=sys.stderr)
        return 1
    with data_path.open(encoding="utf-8") as f:
        data = json.load(f)
    problems = sorted(data["problems"], key=lambda x: int(x["id"]))
    only = parse_only(args.only)
    generated = 0
    skipped = 0
    errors: list[tuple[int, str]] = []
    for p in problems:
        if only is not None and p["id"] not in only:
            continue
        try:
            filename, content = generate_one(p)
        except Exception as exc:
            errors.append((p["id"], str(exc)))
            continue
        directory = PROBLEMS_DIR / f"{int(p['id']):04d}-{p['slug']}"
        directory.mkdir(parents=True, exist_ok=True)
        target = directory / filename
        if target.exists() and not args.force:
            skipped += 1
            continue
        target.write_text(content, encoding="utf-8")
        generated += 1
        if not args.quiet:
            print(f"  {p['id']:>3}  {filename:<12} {full_title(p)}")
    if not errors:
        try:
            sys.path.insert(0, str(Path(__file__).resolve().parent))
            from generate_compile_commands import write_compile_commands

            _, db_count, db_missing = write_compile_commands(ROOT, problems=problems)
            if db_missing:
                errors.append((0, f"compile_commands.json 缺少 {len(db_missing)} 个模板文件: {db_missing[:10]}"))
            elif not args.quiet:
                print(f"  compile_commands.json: {db_count} 个 C++ 编译单元")
            else:
                print(f"compile_commands.json: {db_count} 条")
        except Exception as exc:  # noqa: BLE001 - 不让编译数据库失败悄悄被忽略
            errors.append((0, f"compile_commands.json 生成失败: {exc}"))
    print(f"完成: 生成 {generated}，跳过已存在 {skipped}，失败 {len(errors)}。")
    for pid, msg in errors:
        label = f"失败 {pid}" if pid else "错误"
        print(f"  {label}: {msg}", file=sys.stderr)
    return 1 if errors else 0



# ===========================================================================
# 特殊题目：公共装配
# ===========================================================================

def assemble_problem(
    p: dict,
    class_code: str,
    tests: str,
    pre_class: str = "",
    post_class: str = "",
    notes: list[str] | None = None,
) -> str:
    code = file_header(p, notes)
    if pre_class.strip():
        code += pre_class.rstrip() + "\n\n"
    code += class_code.rstrip() + "\n\n"
    if post_class.strip():
        code += post_class.rstrip() + "\n\n"
    code += "// ============================================================\n"
    code += "// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）\n"
    code += "// ============================================================\n"
    code += "int main(int argc, char** argv) {\n"
    code += f"    lc::TestSuite suite({cpp_string_literal(suite_title(p))});\n"
    code += tests.rstrip() + "\n"
    code += "    return suite.run(argc, argv);\n"
    code += "}\n"
    return code


def stub_method(name: str, params: list[dict] | None, ret_type: str | None, indent: str = "    ") -> str:
    params = params or []
    sig = cpp_signature(name, params, ret_type)
    lines = [f"{indent}{sig} {{", f"{indent}    {TODO}"]
    default = default_return(ret_type) if ret_type is not None else None
    if default:
        lines.append(f"{indent}    {default}")
    lines.append(f"{indent}}}")
    return "\n".join(lines)


# ===========================================================================
# 原地修改 + 返回长度的题（26 / 27 / 80 / 443）
# ===========================================================================

def _prefix_expected_from_output(output: str) -> tuple[int, list[int]]:
    m = re.match(r"\s*(\d+)\s*,", output)
    if not m:
        raise ValueError(f"无法解析返回长度: {output!r}")
    k = int(m.group(1))
    arr_match = re.search(r"\[([^\]]*)\]", output)
    if not arr_match:
        raise ValueError(f"无法解析数组: {output!r}")
    vals: list[int] = []
    for token in arr_match.group(1).split(","):
        token = token.strip()
        if re.fullmatch(r"-?\d+", token):
            vals.append(int(token))
        elif token in ("_", "…", "..."):
            break
    return k, vals[:k]


def _compress_chars(chars: list[str]) -> list[str]:
    out: list[str] = []
    i = 0
    while i < len(chars):
        j = i + 1
        while j < len(chars) and chars[j] == chars[i]:
            j += 1
        out.append(chars[i])
        cnt = j - i
        if cnt > 1:
            out.extend(list(str(cnt)))
        i = j
    return out


def generate_prefix_return(p: dict) -> str:
    pid = p["id"]
    md = p["metaData"]
    name = md["name"]
    params = md["params"]
    ret_type = (md.get("return") or {}).get("type")
    class_code = class_code_function(p)
    samples = function_samples(p)
    tests: list[str] = []
    for idx, sample in enumerate(samples):
        setup, names = cpp_sample_setup(p, sample)
        call = ", ".join(names)
        name_lit = cpp_string_literal(sample.name)
        inp_lit = cpp_string_literal(sample.input_text)
        if pid == 443:
            chars = sample.input_values[0]
            expected_comp = _compress_chars(list(chars))
            expected_json = to_json_text([len(expected_comp), "".join(expected_comp)])
            call_code = [
                "        vector<char> chars = " + cpp_expr("character[]", chars) + ";",
                f"        int lc_result = lc::timed([&] {{ return solver.{name}(chars); }});",
                "        int lc_len = lc_result < 0 ? 0 : lc_result;",
                "        if (lc_len > (int)chars.size()) lc_len = (int)chars.size();",
                "        std::string lc_compressed(chars.begin(), chars.begin() + lc_len);",
                '        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_compressed) + "]";',
            ]
        else:
            k, expected_vals = _prefix_expected_from_output(sample.output_text or "")
            if pid == 27:
                expected_vals = sorted(expected_vals)
            expected_json = to_json_text([k, expected_vals])
            arr_name = names[0]
            call_code = [
                f"        int lc_result = lc::timed([&] {{ return solver.{name}({call}); }});",
                f"        int lc_len = lc_result < 0 ? 0 : lc_result;",
                f"        if (lc_len > (int){arr_name}.size()) lc_len = (int){arr_name}.size();",
                f"        vector<int> lc_prefix({arr_name}.begin(), {arr_name}.begin() + lc_len);",
                *(["        std::sort(lc_prefix.begin(), lc_prefix.end());"] if pid == 27 else []),
                '        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_prefix) + "]";',
            ]
        if pid == 443:
            setup = []
        call_code = ["        Solution solver;", *call_code]
        body = "\n".join([*["        " + line.strip() for line in setup], *call_code])
        tests.append(
            f"    suite.add({name_lit}, {inp_lit}, {cpp_string_literal(expected_json)}, "
            f"[]() -> std::string {{\n{body}\n    }}, lc::Compare::Exact);"
        )
    notes = [
        "说明：本题按 LeetCode 判题方式检查“返回值 + 原地修改后的有效前缀”。",
        "本地输出格式为 [返回值, 有效前缀]；这能同时验证返回值与前缀内容。",
    ]
    if pid == 27:
        notes.append("移除元素后前缀顺序可以改变，因此比较时对前缀排序。")
    if pid == 443:
        notes.append("压缩后的字符串由本地根据输入推算期望值，返回长度与前缀需同时正确。")
    return assemble_problem(p, class_code, "\n".join(tests), notes=notes)


SPECIAL_HANDLERS.update({
    26: generate_prefix_return,
    27: generate_prefix_return,
    80: generate_prefix_return,
    443: generate_prefix_return,
})


# ===========================================================================
# 嵌套列表相关（339 / 341 / 364 / 385）
# ===========================================================================

NESTED_INTEGER_CPP = r'''
// 本地补全 LeetCode 提供的 NestedInteger 接口，界面与官方一致。
class NestedInteger {
    bool is_int_ = false;
    int value_ = 0;
    vector<NestedInteger> list_;

public:
    NestedInteger() = default;
    NestedInteger(int value) : is_int_(true), value_(value) {}

    bool isInteger() const { return is_int_; }
    int getInteger() const { return value_; }
    void setInteger(int value) {
        is_int_ = true;
        value_ = value;
        list_.clear();
    }
    void add(const NestedInteger& ni) {
        is_int_ = false;
        list_.push_back(ni);
    }
    const vector<NestedInteger>& getList() const { return list_; }
    vector<NestedInteger>& getList() { return list_; }
};

inline NestedInteger lc_ni(std::initializer_list<NestedInteger> items) {
    NestedInteger node;
    for (const auto& item : items) node.add(item);
    return node;
}

inline std::string lc_nested_json(const NestedInteger& ni) {
    if (ni.isInteger()) return std::to_string(ni.getInteger());
    std::string out = "[";
    bool first = true;
    for (const auto& child : ni.getList()) {
        if (!first) out += ",";
        first = false;
        out += lc_nested_json(child);
    }
    out += "]";
    return out;
}
'''


def _nested_expr(value: Any) -> str:
    if isinstance(value, bool):
        raise ValueError("嵌套列表中出现布尔值")
    if isinstance(value, int):
        return f"NestedInteger({value})"
    if isinstance(value, list):
        return "lc_ni({" + ", ".join(_nested_expr(x) for x in value) + "})"
    raise ValueError(f"嵌套列表中出现无法识别的值: {value!r}")


def _nested_vector_expr(items: list[Any]) -> str:
    return "vector<NestedInteger>{" + ", ".join(_nested_expr(x) for x in items) + "}"


def _nested_values(p: dict) -> list[tuple[str, list[Any], Any, str | None]]:
    """返回 (输入展示, 顶层数组, 期望值, 期望原文)；会员题期望按题意计算。"""
    pid = p["id"]
    result = []
    if p.get("examples"):
        for ex in p["examples"]:
            vals = parse_input_items(ex["input"])
            if len(vals) != 1 or not isinstance(vals[0], list):
                continue
            raw_out = ex.get("output")
            try:
                expected = parse_jsonish(raw_out) if raw_out is not None else None
            except Exception:
                expected = None
            result.append((ex["input"], vals[0], expected, raw_out))
        return result
    for raw in p.get("jsonExampleTestcases") or []:
        vals = parse_input_items(raw)
        if len(vals) != 1 or not isinstance(vals[0], list):
            continue
        nested = vals[0]
        if pid == 339:
            def ds(items, depth):
                total = 0
                for x in items:
                    if isinstance(x, list):
                        total += ds(x, depth + 1)
                    else:
                        total += x * depth
                return total
            expected = ds(nested, 1)
        elif pid == 364:
            pairs = []
            def collect(items, depth):
                for x in items:
                    if isinstance(x, list):
                        collect(x, depth + 1)
                    else:
                        pairs.append((x, depth))
            collect(nested, 1)
            max_depth = max((d for _, d in pairs), default=1)
            expected = sum(v * (max_depth - d + 1) for v, d in pairs)
        else:
            expected = None
        result.append((raw, nested, expected, None))
    return result


def generate_nested_sum(p: dict) -> str:
    name = p["metaData"]["name"]
    class_code = (
        "class Solution {\n"
        "public:\n"
        f"    int {name}(vector<NestedInteger>& nestedList) {{\n"
        f"        {TODO}\n"
        "        return 0;\n"
        "    }\n"
        "};\n"
    )
    tests = []
    for idx, (inp, nested, expected, _) in enumerate(_nested_values(p)):
        tests.append(
            f"    suite.add({cpp_string_literal(f'样例 {idx + 1}')}, {cpp_string_literal(inp)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n"
            f"        vector<NestedInteger> lc_nested_tmp = {_nested_vector_expr(nested)};\n"
            f"        Solution solver;\n"
            f"        auto lc_result = lc::timed([&] {{ return solver.{name}(lc_nested_tmp); }});\n"
            "        return lc::to_json(lc_result);\n"
            "    });"
        )
    notes = [
        "说明：本地补全了 NestedInteger 类；NestedInteger 的接口与 LeetCode 官方一致。",
    ]
    if p.get("paidOnly"):
        notes.append("说明：会员题无本地题面/官方输出，期望值由本地按题意计算，仍可自动判题。")
    return assemble_problem(p, class_code, "\n".join(tests), pre_class=NESTED_INTEGER_CPP, notes=notes)


def generate_mini_parser(p: dict) -> str:
    class_code = (
        "class Solution {\n"
        "public:\n"
        f"    NestedInteger deserialize(string s) {{\n"
        f"        {TODO}\n"
        "        return NestedInteger();\n"
        "    }\n"
        "};\n"
    )
    tests = []
    for idx, sample in enumerate(function_samples(p)):
        vals = sample.input_values
        if len(vals) != 1:
            continue
        s = vals[0]
        expected = parse_jsonish(sample.output_text or "")
        body = (
            f"        auto s = {cpp_string_literal(s)};\n"
            "        Solution solver;\n"
            "        auto lc_result = lc::timed([&] { return solver.deserialize(s); });\n"
            "        return lc_nested_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n"
            "    });"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=NESTED_INTEGER_CPP + """
inline std::string lc_nested_to_json(const NestedInteger& ni) { return lc_nested_json(ni); }
""",
        notes=["说明：本地补全了 NestedInteger 类；输出按 LeetCode 的序列化格式比较。"],
    )


def generate_nested_iterator(p: dict) -> str:
    class_code = r'''
class NestedIterator {
public:
    NestedIterator(vector<NestedInteger>& nestedList) {
        // TODO(leetcode): 在这里写你的解法
    }

    int next() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool hasNext() {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};
'''
    tests = []
    for idx, (inp, nested, expected, _) in enumerate(_nested_values(p)):
        tests.append(
            f"    suite.add({cpp_string_literal(f'样例 {idx + 1}')}, {cpp_string_literal(inp)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n"
            f"        vector<NestedInteger> lc_nested = {_nested_vector_expr(nested)};\n"
            "        vector<int> lc_out;\n"
            "        lc::timed([&] {\n"
            "            NestedIterator solver(lc_nested);\n"
            "            while (solver.hasNext()) lc_out.push_back(solver.next());\n"
            "        });\n"
            "        return lc::to_json(lc_out);\n"
            "    });"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=NESTED_INTEGER_CPP,
        notes=[
            "说明：本地补全了 NestedInteger 类；迭代器的返回值按题目要求收集为数组。",
        ],
    )


SPECIAL_HANDLERS.update({
    339: generate_nested_sum,
    364: generate_nested_sum,
    341: generate_nested_iterator,
    385: generate_mini_parser,
})


# ===========================================================================
# 编解码 / 迭代器（271 / 281 / 284 / 297 / 449）
# ===========================================================================

def generate_serialize_tree(p: dict) -> str:
    method = "serialize / deserialize"
    class_code = r'''
class Codec {
public:
    // 把二叉树编码为字符串（编码格式由你决定）。
    string serialize(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 把编码后的字符串还原为二叉树。
    TreeNode* deserialize(string data) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    # 供生成器静态检查用，避免未使用变量告警
    _ = method
    tests = []
    for idx, sample in enumerate(function_samples(p)):
        root = sample.input_values[0]
        expected = parse_jsonish(sample.output_text or "[]")
        tree_expr = cpp_expr("TreeNode", root)
        body = (
            f"        TreeNode* lc_root = {tree_expr};\n"
            "        Codec solver;\n"
            "        TreeNode* lc_decoded = nullptr;\n"
            "        lc::timed([&] {\n"
            "            std::string lc_encoded = solver.serialize(lc_root);\n"
            "            lc_decoded = solver.deserialize(lc_encoded);\n"
            "        });\n"
            "        return lc::to_json(lc_decoded);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        notes=[
            "说明：本地先 serialize 再 deserialize，并比较还原出的树结构。",
            "编码字符串的具体格式不限，只要能被你自己的 deserialize 正确还原。",
        ],
    )


def generate_encode_decode_strings(p: dict) -> str:
    class_code = r'''
class Codec {
public:
    // 把字符串列表编码为一个字符串（编码格式由你决定）。
    string encode(vector<string>& strs) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 把字符串还原为原始列表。
    vector<string> decode(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};
'''
    cases = [
        (["Hello", "World"], None),
        ([""], "空字符串元素"),
        (["abc", "def", "ghi"], None),
        (["", "a", "a,b", "a\nb", "a\\b"], "包含逗号、换行、反斜杠的边界用例"),
        (["LeetCode", "is", "fun", ""], None),
    ]
    tests = []
    for i, (strings, hint) in enumerate(cases, 1):
        label = f"本地用例 {i}" + (f"（{hint}）" if hint else "")
        expected = to_json_text(strings)
        displ = to_json_text(strings)
        arr = "{" + ", ".join(cpp_string_literal(x) for x in strings) + "}"
        tests.append(
            f"    suite.add({cpp_string_literal(label)}, {cpp_string_literal(displ)}, "
            f"{cpp_string_literal(expected)}, []() -> std::string {{\n"
            f"        vector<string> lc_strs = {arr};\n"
            "        Codec solver;\n"
            "        vector<string> lc_decoded;\n"
            "        lc::timed([&] {\n"
            "            std::string lc_encoded = solver.encode(lc_strs);\n"
            "            lc_decoded = solver.decode(lc_encoded);\n"
            "        });\n"
            "        return lc::to_json(lc_decoded);\n"
            "    });"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        notes=[
            "说明：会员题；本地构造了多组往返用例，验证 encode 后能被 decode 还原。",
            "编码字符串的具体格式不限，只要 decode(encode(strs)) == strs。",
        ],
    )


def generate_zigzag_iterator(p: dict) -> str:
    md = p["metaData"]
    cls = md.get("name") or "ZigzagIterator"
    class_code = f'''
class {cls} {{
public:
    {cls}(vector<int>& v1, vector<int>& v2) {{
        {TODO}
    }}

    int next() {{
        {TODO}
        return 0;
    }}

    bool hasNext() {{
        {TODO}
        return false;
    }}
}};
'''
    cases = [
        ([1, 2], [3, 4, 5, 6], [1, 3, 2, 4, 5, 6]),
        ([], [1], [1]),
        ([1, 2, 3], [], [1, 2, 3]),
        ([], [], []),
        ([1, 2, 3], [4, 5, 6, 7], [1, 4, 2, 5, 3, 6, 7]),
        ([-1, 0], [9], [-1, 9, 0]),
    ]
    tests = []
    for i, (v1, v2, expected) in enumerate(cases, 1):
        inp = to_json_text(v1) + ", " + to_json_text(v2)
        tests.append(
            f"    suite.add({cpp_string_literal(f'本地用例 {i}')}, {cpp_string_literal(inp)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n"
            f"        vector<int> lc_v1 = {cpp_expr('integer[]', v1)};\n"
            f"        vector<int> lc_v2 = {cpp_expr('integer[]', v2)};\n"
            "        vector<int> lc_out;\n"
            "        lc::timed([&] {\n"
            f"            {cls} solver(lc_v1, lc_v2);\n"
            "            while (solver.hasNext()) lc_out.push_back(solver.next());\n"
            "        });\n"
            "        return lc::to_json(lc_out);\n"
            "    });"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        notes=[
            "说明：会员题；本地构造了多组 v1/v2 用例，交替读取并比较完整输出序列。",
        ],
    )


def generate_peeking_iterator(p: dict) -> str:
    base_code = '''
// 本地补全 LeetCode 提供的 Iterator 基类，接口与官方一致。
class Iterator {
public:
    Iterator(const vector<int>& nums) : nums_(nums), index_(0) {}
    Iterator(const Iterator&) = default;

    int next() { return nums_[index_++]; }
    bool hasNext() const { return index_ < nums_.size(); }

private:
    vector<int> nums_;
    size_t index_;
};
'''
    class_code = '''
class PeekingIterator : public Iterator {
public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {
        // TODO(leetcode): 在这里写你的解法
        // 只能通过 Iterator 的接口访问元素（hasNext/next）。
    }

    // 返回下一个元素但不移动迭代器。
    int peek() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    // 返回当前元素并移动迭代器。
    int next() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool hasNext() const {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};
'''
    data = design_sample_data(p)
    if data is None:
        tests = '    suite.add_manual("无法解析样例", "", []() -> std::string { return "[]"; });'
    else:
        ops, arg_lists, expected_raw, expected_val = data
        inner: list[str] = []
        inner.append("        vector<int> lc_ctor_0 = " + cpp_expr("integer[]", arg_lists[0][0]) + ";")
        inner.append("        PeekingIterator solver(lc_ctor_0);")
        inner.append('        lc_append("null");')
        for op, argv in zip(ops[1:], arg_lists[1:]):
            if op not in ("next", "peek", "hasNext"):
                raise KeyError(f"未预期的操作: {op}")
            inner.append(f"        {{ auto lc_value = solver.{op}(); lc_append(lc::to_json(lc_value)); }}")
        lambda_body = "\n".join(inner)
        # 全部操作都在 timed 中；这里重新组织为 lambda 内代码
        inner_lines = [
            "        std::string lc_out = \"[\";",
            "        bool lc_first = true;",
            "        auto lc_append = [&](const std::string& piece) {",
            "            if (!lc_first) lc_out += \",\";",
            "            lc_first = false;",
            "            lc_out += piece;",
            "        };",
            "        lc::timed([&] {",
            "            " + inner[0].strip(),
            "            " + inner[1].strip(),
            "            " + inner[2].strip(),
        ]
        for line in inner[3:]:
            inner_lines.append("            " + line.strip())
        inner_lines += [
            "        });",
            "        lc_out += \"]\";",
            "        return lc_out;",
        ]
        body = "\n".join(inner_lines)
        tests = (
            f"    suite.add({cpp_string_literal('样例 1')}, "
            f"{cpp_string_literal(p['examples'][0]['input'])}, "
            f"{cpp_string_literal(to_json_text(expected_val))}, []() -> std::string {{\n"
            f"{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, tests, pre_class=base_code,
        notes=[
            "说明：本地补全了 Iterator 基类；PeekingIterator 只能通过基类接口读取元素。",
            "本地样例输出包含构造时的 null 以及每次方法调用的返回值。",
        ],
    )


SPECIAL_HANDLERS.update({
    271: generate_encode_decode_strings,
    281: generate_zigzag_iterator,
    284: generate_peeking_iterator,
    297: generate_serialize_tree,
    449: generate_serialize_tree,
})


# ===========================================================================
# 链表专项：141 / 142 / 160 / 237
# ===========================================================================

def _cycle_prefix_cpp(values: list[int], pos: int) -> str:
    vals_expr = ", ".join(str(x) for x in values)
    return (
        f"        vector<int> lc_values = {{{vals_expr}}};\n"
        "        ListNode* lc_head = lc::make_list(" + "{" + vals_expr + "});\n"
        "        vector<ListNode*> lc_nodes;\n"
        "        for (ListNode* lc_cur = lc_head; lc_cur != nullptr; lc_cur = lc_cur->next) lc_nodes.push_back(lc_cur);\n"
        f"        if ({pos} >= 0 && {pos} < (int)lc_nodes.size()) lc_nodes.back()->next = lc_nodes[{pos}];\n"
    )


def generate_cycle(p: dict) -> str:
    pid = p["id"]
    is_detect = pid == 142
    if is_detect:
        class_code = r'''
class Solution {
public:
    ListNode* detectCycle(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
        expected_type = "index"
    else:
        class_code = r'''
class Solution {
public:
    bool hasCycle(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};
'''
        expected_type = "bool"
    tests = []
    for idx, sample in enumerate(function_samples(p)):
        vals = sample.input_values
        if len(vals) < 2:
            continue
        arr, pos = vals[0], vals[1]
        if not isinstance(arr, list) or not isinstance(pos, int):
            continue
        prep = _cycle_prefix_cpp(arr, pos)
        if is_detect:
            body = prep + (
                "        Solution solver;\n"
                "        ListNode* lc_result = lc::timed([&] { return solver.detectCycle(lc_head); });\n"
                "        int lc_index = -1;\n"
                "        for (int i = 0; i < (int)lc_nodes.size(); ++i) if (lc_nodes[i] == lc_result) { lc_index = i; break; }\n"
                '        return lc_index >= 0 ? std::to_string(lc_index) : "null";'
            )
            expected = to_json_text(pos if pos >= 0 else None)
        else:
            body = prep + (
                "        Solution solver;\n"
                "        bool lc_result = lc::timed([&] { return solver.hasCycle(lc_head); });\n"
                "        return lc::to_json(lc_result);"
            )
            expected = to_json_text(pos >= 0)
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(expected)}, []() -> std::string {{\n{body}\n    }});"
        )
    notes = [
        "说明：本地根据样例的 pos 构造环形链表，并检查返回值。",
    ]
    if is_detect:
        notes.append("本地输出为入环节点的下标（无环输出 null），与 LeetCode 题面的自然语言输出形式不同。")
    return assemble_problem(p, class_code, "\n".join(tests), notes=notes)


def generate_intersection(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    tests = []
    helper = r'''
inline ListNode* lc_find_list_node(ListNode* head, int value) {
    for (ListNode* p = head; p != nullptr; p = p->next) {
        if (p->val == value) return p;
    }
    return nullptr;
}
'''
    for sample in function_samples(p):
        v = sample.input_values
        if len(v) != 5:
            continue
        intersect_val, list_a, list_b, skip_a, skip_b = v
        if not isinstance(list_a, list) or not isinstance(list_b, list):
            continue
        a_vals = ", ".join(str(x) for x in list_a)
        b_vals = ", ".join(str(x) for x in list_b)
        body = (
            f"        vector<int> lc_a_values = {{{a_vals}}};\n"
            f"        vector<int> lc_b_values = {{{b_vals}}};\n"
            f"        int lc_skip_a = {skip_a};\n"
            f"        int lc_skip_b = {skip_b};\n"
            "        vector<ListNode*> lc_a_nodes;\n"
            "        for (int x : lc_a_values) lc_a_nodes.push_back(new ListNode(x));\n"
            "        for (int i = 1; i < (int)lc_a_nodes.size(); ++i) lc_a_nodes[i - 1]->next = lc_a_nodes[i];\n"
            "        ListNode* lc_headA = lc_a_nodes.empty() ? nullptr : lc_a_nodes[0];\n"
            "        vector<ListNode*> lc_b_nodes;\n"
            "        for (int i = 0; i < lc_skip_b && i < (int)lc_b_values.size(); ++i) lc_b_nodes.push_back(new ListNode(lc_b_values[i]));\n"
            "        for (int i = 1; i < (int)lc_b_nodes.size(); ++i) lc_b_nodes[i - 1]->next = lc_b_nodes[i];\n"
            "        ListNode* lc_headB = lc_b_nodes.empty() ? nullptr : lc_b_nodes[0];\n"
            "        if (lc_skip_a >= 0 && lc_skip_a < (int)lc_a_nodes.size()) {\n"
            "            if (lc_b_nodes.empty()) lc_headB = lc_a_nodes[lc_skip_a];\n"
            "            else lc_b_nodes.back()->next = lc_a_nodes[lc_skip_a];\n"
            "        }\n"
            "        Solution solver;\n"
            "        ListNode* lc_result = lc::timed([&] { return solver.getIntersectionNode(lc_headA, lc_headB); });\n"
            "        if (lc_result == nullptr) return std::string(\"null\");\n"
            "        for (ListNode* lc_node : lc_a_nodes) {\n"
            "            if (lc_node == lc_result) return lc::to_json(lc_node->val);\n"
            "        }\n"
            '        return std::string("\\"unexpected_node\\"");'
        )
        expected = to_json_text(intersect_val if intersect_val else None)
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(expected)}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), post_class=helper,
        notes=[
            "说明：本地根据 intersectVal/skipA/skipB 构造共享尾部；返回值必须指向公共节点。",
            "本地把无交点输出为 null，有交点输出交点值（与 LeetCode 题面的自然语言输出不同）。",
        ],
    )


def generate_delete_node(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    void deleteNode(ListNode* node) {
        // TODO(leetcode): 在这里写你的解法
    }
};
'''
    tests = []
    for sample in function_samples(p):
        v = sample.input_values
        if len(v) != 2:
            continue
        head_vals, target = v
        if not isinstance(head_vals, list):
            continue
        arr = ", ".join(str(x) for x in head_vals)
        body = (
            "        vector<int> lc_values = {" + arr + "};\n"
            "        ListNode* lc_head = lc::make_list({" + arr + "});\n"
            "        ListNode* lc_node = lc_find_list_node(lc_head, " + str(target) + ");\n"
            "        Solution solver;\n"
            "        lc::timed([&] { solver.deleteNode(lc_node); });\n"
            "        return lc::to_json(lc_head);"
        )
        expected = parse_jsonish(sample.output_text or "[]")
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        post_class=r'''
inline ListNode* lc_find_list_node(ListNode* head, int value) {
    for (ListNode* p = head; p != nullptr; p = p->next) if (p->val == value) return p;
    return nullptr;
}
''',
        notes=["说明：本地根据输入找到待删除节点并传入 deleteNode；输出删除后的链表。"],
    )


# ===========================================================================
# 235 / 236：最近公共祖先
# ===========================================================================

def generate_lca(p: dict) -> str:
    cls_method = p["metaData"]["name"]
    class_code = f'''
class Solution {{
public:
    TreeNode* {cls_method}(TreeNode* root, TreeNode* p, TreeNode* q) {{
        {TODO}
        return nullptr;
    }}
}};
'''
    tests = []
    for sample in function_samples(p):
        v = sample.input_values
        if len(v) != 3:
            continue
        tree_vals, pv, qv = v
        tree_expr = cpp_expr("TreeNode", tree_vals)
        expected = parse_jsonish(sample.output_text or "null")
        body = (
            f"        TreeNode* lc_root = {tree_expr};\n"
            f"        TreeNode* lc_p = lc_find_tree_node(lc_root, {pv});\n"
            f"        TreeNode* lc_q = lc_find_tree_node(lc_root, {qv});\n"
            "        Solution solver;\n"
            "        TreeNode* lc_result = lc::timed([&] { return solver." + cls_method + "(lc_root, lc_p, lc_q); });\n"
            '        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);'
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        post_class=r'''
inline TreeNode* lc_find_tree_node(TreeNode* root, int value) {
    if (root == nullptr) return nullptr;
    if (root->val == value) return root;
    TreeNode* left = lc_find_tree_node(root->left, value);
    return left != nullptr ? left : lc_find_tree_node(root->right, value);
}
''',
        notes=[
            "说明：本地根据输入值找到 p、q 节点并传入；输出的是祖先节点的值（与 LeetCode 题面一致）。",
        ],
    )


SPECIAL_HANDLERS.update({
    141: generate_cycle,
    142: generate_cycle,
    160: generate_intersection,
    237: generate_delete_node,
    235: generate_lca,
    236: generate_lca,
})


# ===========================================================================
# 图 / 随机链表（133 / 138）
# ===========================================================================

def generate_clone_graph(p: dict) -> str:
    node_def = r'''
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0) {}
    explicit Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), neighbors(std::move(_neighbors)) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* cloneGraph(Node* node) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline Node* lc_build_graph(const vector<vector<int>>& adj) {
    if (adj.empty()) return nullptr;
    const int n = (int)adj.size();
    vector<Node*> nodes(n);
    for (int i = 0; i < n; ++i) nodes[i] = new Node(i + 1);
    for (int i = 0; i < n; ++i) {
        for (int v : adj[i]) {
            if (v >= 1 && v <= n) nodes[i]->neighbors.push_back(nodes[v - 1]);
        }
    }
    return nodes[0];
}

inline std::string lc_graph_serialize(Node* root, int n, Node* original) {
    if (original == nullptr) return root == nullptr ? "[]" : "\"__non_null_clone__\"";
    if (root == nullptr) return "[]";
    std::unordered_set<Node*> lc_original_nodes;
    {
        vector<Node*> stack{original};
        std::unordered_set<Node*> seen;
        while (!stack.empty()) {
            Node* cur = stack.back();
            stack.pop_back();
            if (!seen.insert(cur).second) continue;
            lc_original_nodes.insert(cur);
            for (Node* nb : cur->neighbors) if (nb != nullptr) stack.push_back(nb);
        }
    }
    std::unordered_set<Node*> seen;
    std::unordered_set<Node*> clone_nodes;
    vector<Node*> stack{root};
    while (!stack.empty()) {
        Node* cur = stack.back();
        stack.pop_back();
        if (cur == nullptr) return "\"__null_node__\"";
        if (lc_original_nodes.count(cur)) return "\"__shared_with_input__\"";
        if (!seen.insert(cur).second) continue;
        clone_nodes.insert(cur);
        for (Node* nb : cur->neighbors) {
            if (nb == nullptr) return "\"__null_neighbor__\"";
            stack.push_back(nb);
        }
    }
    if ((int)clone_nodes.size() != n) return "\"__wrong_node_count__\"";
    vector<vector<int>> out(n);
    for (Node* cur : clone_nodes) {
        if (cur->val < 1 || cur->val > n) return "\"__bad_value__\"";
        for (Node* nb : cur->neighbors) {
            if (nb->val < 1 || nb->val > n) return "\"__bad_neighbor__\"";
            out[cur->val - 1].push_back(nb->val);
        }
        std::sort(out[cur->val - 1].begin(), out[cur->val - 1].end());
    }
    return lc::to_json(out);
}
'''
    tests = []
    for sample in function_samples(p):
        if not sample.input_values:
            continue
        adj = sample.input_values[0]
        if not isinstance(adj, list):
            continue
        expected = parse_jsonish(sample.output_text or "[]")
        if isinstance(expected, list):
            expected = [sorted(x) if isinstance(x, list) else x for x in expected]
        body = (
            f"        vector<vector<int>> lc_adj = {cpp_expr('integer[][]', adj)};\n"
            "        Node* lc_input = lc_build_graph(lc_adj);\n"
            "        Solution solver;\n"
            "        Node* lc_result = lc::timed([&] { return solver.cloneGraph(lc_input); });\n"
            "        return lc_graph_serialize(lc_result, (int)lc_adj.size(), lc_input);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper,
        notes=[
            "说明：本地根据邻接表构造图；会检查克隆是否深拷贝（未复用原节点）以及邻接关系是否一致。",
            "本地输出会按节点值排序邻接表，因此与示例中的邻居顺序可能不同。",
        ],
    )


def generate_copy_random_list(p: dict) -> str:
    node_def = r'''
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    explicit Node(int _val) : val(_val), next(nullptr), random(nullptr) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* copyRandomList(Node* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline Node* lc_build_random_list(const vector<pair<int, std::optional<int>>>& data) {
    vector<Node*> nodes;
    nodes.reserve(data.size());
    for (const auto& item : data) nodes.push_back(new Node(item.first));
    for (size_t i = 0; i + 1 < nodes.size(); ++i) nodes[i]->next = nodes[i + 1];
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (data[i].second.has_value()) {
            int idx = *data[i].second;
            nodes[i]->random = (idx >= 0 && idx < (int)nodes.size()) ? nodes[idx] : nullptr;
        }
    }
    return nodes.empty() ? nullptr : nodes[0];
}

inline std::string lc_random_list_serialize(Node* head, Node* original) {
    if (head == nullptr) return original == nullptr ? "[]" : "[]";
    std::unordered_set<Node*> lc_original_nodes;
    for (Node* cur = original; cur != nullptr; cur = cur->next) lc_original_nodes.insert(cur);
    std::unordered_map<Node*, int> index;
    vector<Node*> nodes;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (index.count(cur)) return "\"__cycle_in_clone__\"";
        if (lc_original_nodes.count(cur)) return "\"__shared_with_input__\"";
        index[cur] = (int)nodes.size();
        nodes.push_back(cur);
    }
    std::string out = "[";
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (i) out += ",";
        out += "[" + lc::to_json(nodes[i]->val) + ",";
        Node* r = nodes[i]->random;
        if (r == nullptr) out += "null";
        else if (index.count(r)) out += std::to_string(index[r]);
        else return "\"__random_outside_list__\"";
        out += "]";
    }
    out += "]";
    return out;
}
'''
    tests = []
    for sample in function_samples(p):
        if not sample.input_values:
            continue
        pairs = sample.input_values[0]
        if not isinstance(pairs, list):
            continue
        cpp_pairs = []
        for item in pairs:
            if not isinstance(item, list) or len(item) != 2:
                cpp_pairs = []
                break
            val, rnd = item
            cpp_pairs.append("{" + str(int(val)) + ", " + ("std::nullopt" if rnd is None else str(int(rnd))) + "}")
        if not cpp_pairs:
            continue
        expected = parse_jsonish(sample.output_text or "[]")
        body = (
            "        vector<pair<int, std::optional<int>>> lc_data = {" + ", ".join(cpp_pairs) + "};\n"
            "        Node* lc_input = lc_build_random_list(lc_data);\n"
            "        Solution solver;\n"
            "        Node* lc_result = lc::timed([&] { return solver.copyRandomList(lc_input); });\n"
            "        return lc_random_list_serialize(lc_result, lc_input);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper,
        notes=[
            "说明：本地根据 [[值, random 下标], ...] 构造带随机指针的链表。",
            "会检查返回链表是否深拷贝且 next/random 指向正确。",
        ],
    )


SPECIAL_HANDLERS.update({
    133: generate_clone_graph,
    138: generate_copy_random_list,
})


# ===========================================================================
# 116 / 117：填充 next 指针
# ===========================================================================

def generate_next_pointers(p: dict) -> str:
    node_def = r'''
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(nullptr), right(nullptr), next(nullptr) {}
    explicit Node(int _val) : val(_val), left(nullptr), right(nullptr), next(nullptr) {}
    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* connect(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline Node* lc_node_from_tree(TreeNode* t) {
    if (t == nullptr) return nullptr;
    Node* n = new Node(t->val);
    n->left = lc_node_from_tree(t->left);
    n->right = lc_node_from_tree(t->right);
    return n;
}

// 按层序、沿着 next 指针输出 [1,#,2,3,#,...]；若 next 关系不正确则返回错误标记。
inline std::string lc_next_serialize(Node* root) {
    if (root == nullptr) return "[]";
    std::vector<std::string> tokens;
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        const int level_size = (int)q.size();
        vector<Node*> level;
        level.reserve(level_size);
        for (int i = 0; i < level_size; ++i) {
            Node* cur = q.front();
            q.pop();
            level.push_back(cur);
            if (cur->left != nullptr) q.push(cur->left);
            if (cur->right != nullptr) q.push(cur->right);
        }
        vector<Node*> chain;
        for (Node* cur = level.front(); cur != nullptr && (int)chain.size() <= level_size; cur = cur->next) {
            chain.push_back(cur);
        }
        if ((int)chain.size() != level_size) return "\"__bad_next_link__\"";
        for (int i = 0; i < level_size; ++i) {
            if (chain[i] != level[i]) return "\"__bad_next_order__\"";
            tokens.push_back(lc::to_json(chain[i]->val));
        }
        tokens.emplace_back("\"#\"");
    }
    std::string out = "[";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) out += ",";
        out += tokens[i];
    }
    out += "]";
    // 把带引号的 "#" 替换为不带引号的 #，得到 LeetCode 的展示格式
    std::string legacy;
    for (size_t i = 0; i < out.size(); ++i) {
        if (i + 2 < out.size() && out[i] == '"' && out[i + 1] == '#' && out[i + 2] == '"') {
            legacy.push_back('#');
            i += 2;
        } else {
            legacy.push_back(out[i]);
        }
    }
    return legacy;
}
'''
    tests = []
    for i, ex in enumerate(p.get("examples") or []):
        try:
            vals = parse_input_items(ex.get("input", ""))
        except Exception:
            continue
        if len(vals) != 1:
            continue
        root = vals[0]
        expected_raw = (ex.get("output") or "[]").replace(" ", "")
        body = (
            f"        TreeNode* lc_tree = {cpp_expr('TreeNode', root)};\n"
            "        Node* lc_root = lc_node_from_tree(lc_tree);\n"
            "        Solution solver;\n"
            "        Node* lc_result = lc::timed([&] { return solver.connect(lc_root); });\n"
            "        (void)lc_result;\n"
            "        return lc_next_serialize(lc_root);"
        )
        tests.append(
            f"    suite.add_custom({cpp_string_literal(f'样例 {i + 1}')}, {cpp_string_literal(ex.get('input', ''))}, "
            f"{cpp_string_literal(expected_raw)}, []() -> std::string {{\n{body}\n    }}, "
            "[](const std::string& a, const std::string& e) { return a == e; });"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper,
        notes=[
            "说明：本地按 LeetCode 的层序格式输出 [1,#,2,3,#,...]，并在生成过程中校验 next 指针。",
            "输出中的 # 表示一层结束；根节点为空时输出 []。",
        ],
    )


SPECIAL_HANDLERS.update({
    116: generate_next_pointers,
    117: generate_next_pointers,
})


# ===========================================================================
# 树工具（Python 侧）：按 LeetCode 层序数组计算中序等
# ===========================================================================

class _PyTree:
    __slots__ = ("val", "left", "right")

    def __init__(self, val: int):
        self.val = val
        self.left: _PyTree | None = None
        self.right: _PyTree | None = None


def _py_make_tree(values: list[Any]) -> _PyTree | None:
    if not values or values[0] is None:
        return None
    root = _PyTree(int(values[0]))
    q = [root]
    i = 1
    head = 0
    while i < len(values) and head < len(q):
        node = q[head]
        head += 1
        if i < len(values):
            if values[i] is not None:
                node.left = _PyTree(int(values[i]))
                q.append(node.left)
            i += 1
        if i < len(values):
            if values[i] is not None:
                node.right = _PyTree(int(values[i]))
                q.append(node.right)
            i += 1
    return root


def _py_inorder(root: _PyTree | None) -> list[int]:
    out: list[int] = []
    stack: list[_PyTree] = []
    cur = root
    while cur is not None or stack:
        while cur is not None:
            stack.append(cur)
            cur = cur.left
        cur = stack.pop()
        out.append(cur.val)
        cur = cur.right
    return out


def _py_tree_size(root: _PyTree | None) -> int:
    if root is None:
        return 0
    return 1 + _py_tree_size(root.left) + _py_tree_size(root.right)


def generate_bst_to_dll(p: dict) -> str:
    node_def = r'''
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node() : val(0), left(nullptr), right(nullptr) {}
    explicit Node(int _val) : val(_val), left(nullptr), right(nullptr) {}
    Node(int _val, Node* _left, Node* _right) : val(_val), left(_left), right(_right) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* treeToDoublyList(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline Node* lc_dll_node_from_tree(TreeNode* t) {
    if (t == nullptr) return nullptr;
    Node* n = new Node(t->val);
    n->left = lc_dll_node_from_tree(t->left);
    n->right = lc_dll_node_from_tree(t->right);
    return n;
}

inline std::string lc_dll_serialize(Node* head, int n) {
    if (n == 0) return head == nullptr ? "[]" : "\"__non_null_for_empty__\"";
    if (head == nullptr) return "[]";
    vector<Node*> nodes;
    Node* cur = head;
    for (int i = 0; i <= n; ++i) {
        if (cur == nullptr) return "\"__null_next__\"";
        if (i == n) {
            if (cur != head) return "\"__not_circular__\"";
            break;
        }
        nodes.push_back(cur);
        cur = cur->right;
    }
    for (int i = 0; i < n; ++i) {
        Node* expected_prev = (i == 0) ? nodes[n - 1] : nodes[i - 1];
        if (nodes[i]->left != expected_prev) return "\"__bad_prev__\"";
        if (nodes[i]->right != (i + 1 == n ? nodes[0] : nodes[i + 1])) return "\"__bad_next__\"";
    }
    return lc::to_json(nodes, [](Node* x) { return x->val; });
}
'''
    # 上一行使用泛型 lambda 不方便；实际在下面替换为更简单的显式序列化
    helper = helper.replace(
        "    return lc::to_json(nodes, [](Node* x) { return x->val; });",
        "    std::string out = \"[\";\n"
        "    for (int i = 0; i < n; ++i) {\n"
        "        if (i) out += \",\";\n"
        "        out += std::to_string(nodes[i]->val);\n"
        "    }\n"
        "    out += \"]\";\n"
        "    return out;",
    )
    tests = []
    for sample in function_samples(p):
        if not sample.input_values:
            continue
        tree_vals = sample.input_values[0]
        if not isinstance(tree_vals, list):
            continue
        py_tree = _py_make_tree(tree_vals)
        expected = _py_inorder(py_tree)
        n = _py_tree_size(py_tree)
        body = (
            f"        TreeNode* lc_tree = {cpp_expr('TreeNode', tree_vals)};\n"
            "        Node* lc_root = lc_dll_node_from_tree(lc_tree);\n"
            "        Solution solver;\n"
            "        Node* lc_head = lc::timed([&] { return solver.treeToDoublyList(lc_root); });\n"
            f"        return lc_dll_serialize(lc_head, {n});"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper,
        notes=[
            "说明：会员题；本地按题意把二叉树转为排序的循环双向链表。",
            "本地输出为中序遍历值数组，并检查双向/循环指针是否全部正确。",
        ],
    )


SPECIAL_HANDLERS[426] = generate_bst_to_dll


# ===========================================================================
# 427：建立四叉树
# ===========================================================================

def generate_quad_tree(p: dict) -> str:
    node_def = r'''
// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() : val(false), isLeaf(false), topLeft(nullptr), topRight(nullptr), bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf)
        : val(_val), isLeaf(_isLeaf), topLeft(nullptr), topRight(nullptr), bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight)
        : val(_val), isLeaf(_isLeaf), topLeft(_topLeft), topRight(_topRight), bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* construct(vector<vector<int>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline std::string lc_quad_serialize(Node* root) {
    if (root == nullptr) return "[]";
    vector<std::string> tokens;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        if (cur == nullptr) {
            tokens.emplace_back("null");
            continue;
        }
        if (cur->isLeaf) tokens.push_back(std::string("[1,") + (cur->val ? "1" : "0") + "]");
        else tokens.emplace_back("[0,0]");
        // LeetCode 的四叉树层序格式会为每个节点保留 4 个子节点槽位；
        // 叶子节点的 4 个槽位都是 null（尾部 null 最后统一裁剪）。
        if (cur->isLeaf) {
            q.push(nullptr);
            q.push(nullptr);
            q.push(nullptr);
            q.push(nullptr);
        } else {
            q.push(cur->topLeft);
            q.push(cur->topRight);
            q.push(cur->bottomLeft);
            q.push(cur->bottomRight);
        }
    }
    while (!tokens.empty() && tokens.back() == "null") tokens.pop_back();
    std::string out = "[";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) out += ",";
        out += tokens[i];
    }
    out += "]";
    return out;
}
'''
    tests = []
    for sample in function_samples(p):
        if not sample.input_values:
            continue
        grid = sample.input_values[0]
        expected = parse_jsonish(sample.output_text or "[]")
        # 四叉树内部节点的 val 允许任意值；统一归一化为 [0,0] 后再比较
        if isinstance(expected, list):
            expected = [[0, 0] if (isinstance(tok, list) and len(tok) == 2 and tok[0] == 0) else tok
                        for tok in expected]
        body = (
            f"        vector<vector<int>> lc_grid = {cpp_expr('integer[][]', grid)};\n"
            "        Solution solver;\n"
            "        Node* lc_result = lc::timed([&] { return solver.construct(lc_grid); });\n"
            "        return lc_quad_serialize(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper,
        notes=[
            "说明：本地按 LeetCode 的层序格式输出四叉树（[isLeaf,val] 与 null），再与官方样例比较。",
        ],
    )


SPECIAL_HANDLERS[427] = generate_quad_tree


# ===========================================================================
# N 叉树（428 / 429 / 431）
# ===========================================================================

class _PyNary:
    __slots__ = ("val", "children")

    def __init__(self, val: int):
        self.val = val
        self.children: list[_PyNary] = []


def _py_nary_from_level(tokens: list[Any]) -> _PyNary | None:
    if not tokens or tokens[0] is None:
        return None
    root = _PyNary(int(tokens[0]))
    q = [root]
    i = 1
    if i < len(tokens) and tokens[i] is None:
        i += 1
    head = 0
    while i < len(tokens) and head < len(q):
        parent = q[head]
        head += 1
        while i < len(tokens) and tokens[i] is not None:
            child = _PyNary(int(tokens[i]))
            parent.children.append(child)
            q.append(child)
            i += 1
        if i < len(tokens) and tokens[i] is None:
            i += 1
    return root


def _py_nary_canon(node: _PyNary | None) -> str:
    if node is None:
        return "null"
    return "[" + str(node.val) + "".join(_py_nary_canon(c) for c in node.children) + "]"


NARY_NODE_CPP = r'''
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() : val(0) {}
    explicit Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _children) : val(_val), children(std::move(_children)) {}
};

inline Node* lc_nary_from_level(std::initializer_list<std::optional<int>> values) {
    if (values.size() == 0) return nullptr;
    auto it = values.begin();
    if (!it->has_value()) return nullptr;
    Node* root = new Node(it->value());
    ++it;
    queue<Node*> q;
    q.push(root);
    if (it != values.end() && !it->has_value()) ++it;
    while (!q.empty() && it != values.end()) {
        Node* parent = q.front();
        q.pop();
        while (it != values.end() && it->has_value()) {
            Node* child = new Node(it->value());
            parent->children.push_back(child);
            q.push(child);
            ++it;
        }
        if (it != values.end() && !it->has_value()) ++it;
    }
    return root;
}

inline std::string lc_nary_canon(Node* node) {
    if (node == nullptr) return "null";
    std::string out = "[" + std::to_string(node->val);
    for (Node* child : node->children) out += lc_nary_canon(child);
    out += "]";
    return out;
}
'''


def _nary_tokens_expr(tokens: list[Any]) -> str:
    items = []
    for x in tokens:
        if x is None:
            items.append("std::nullopt")
        else:
            items.append(str(int(x)))
    return "lc_nary_from_level({" + ", ".join(items) + "})"


def generate_nary_level_order(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    vector<vector<int>> levelOrder(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};
'''
    tests = []
    for sample in function_samples(p):
        if not sample.input_values:
            continue
        tokens = sample.input_values[0]
        expected = parse_jsonish(sample.output_text or "[]")
        body = (
            f"        Node* lc_root = {_nary_tokens_expr(tokens)};\n"
            "        Solution solver;\n"
            "        auto lc_result = lc::timed([&] { return solver.levelOrder(lc_root); });\n"
            "        return lc::to_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=NARY_NODE_CPP,
        notes=["说明：本地补全了 N 叉树的 Node 定义，并按输入构造 N 叉树。"],
    )


def _nary_codec_samples(p: dict) -> list[tuple[str, list[Any]]]:
    out = []
    for raw in p.get("jsonExampleTestcases") or []:
        vals = parse_input_items(raw)
        if len(vals) == 1 and isinstance(vals[0], list):
            out.append((raw, vals[0]))
    return out


def generate_nary_codec(p: dict) -> str:
    is_encode_binary = p["id"] == 431
    if is_encode_binary:
        class_code = r'''
class Codec {
public:
    // 将 N 叉树编码为二叉树。
    TreeNode* encode(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }

    // 将二叉树还原为 N 叉树。
    Node* decode(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
        body_tpl = (
            "        Node* lc_root = %s;\n"
            "        Codec solver;\n"
            "        Node* lc_decoded = nullptr;\n"
            "        lc::timed([&] {\n"
            "            TreeNode* lc_binary = solver.encode(lc_root);\n"
            "            lc_decoded = solver.decode(lc_binary);\n"
            "        });\n"
            "        return lc_nary_canon(lc_decoded);"
        )
    else:
        class_code = r'''
class Codec {
public:
    // 将 N 叉树编码为字符串（编码格式由你决定）。
    string serialize(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 将字符串还原为 N 叉树。
    Node* deserialize(string data) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
        body_tpl = (
            "        Node* lc_root = %s;\n"
            "        Codec solver;\n"
            "        Node* lc_decoded = nullptr;\n"
            "        lc::timed([&] {\n"
            "            std::string lc_encoded = solver.serialize(lc_root);\n"
            "            lc_decoded = solver.deserialize(lc_encoded);\n"
            "        });\n"
            "        return lc_nary_canon(lc_decoded);"
        )
    tests = []
    for i, (raw, tokens) in enumerate(_nary_codec_samples(p)):
        expected_canon = _py_nary_canon(_py_nary_from_level(tokens))
        body = body_tpl % _nary_tokens_expr(tokens)
        tests.append(
            f"    suite.add_custom({cpp_string_literal(f'样例 {i + 1}')}, {cpp_string_literal(raw)}, "
            f"{cpp_string_literal(expected_canon)}, []() -> std::string {{\n{body}\n    }}, "
            "[](const std::string& a, const std::string& e) { return a == e; });"
        )
    if not tests:
        tests.append(
            '    suite.add_manual("无法自动构造样例输入", "", []() -> std::string {\n'
            '        return "（请自行在 main 中调用 suite.add 添加测试）";\n'
            "    });"
        )
    kinds = (
        "encode/decode 往返；二叉树中间结构不限，只需能还原原始 N 叉树"
        if is_encode_binary
        else "serialize/deserialize 往返；编码字符串格式不限，只需能还原原始 N 叉树"
    )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=NARY_NODE_CPP,
        notes=[
            f"说明：会员题；本地测试 {kinds}。",
            "本地输出为方便核对而使用递归括号格式，如 [1[3[5][6]][2][4]]。",
        ],
    )


SPECIAL_HANDLERS.update({
    428: generate_nary_codec,
    429: generate_nary_level_order,
    431: generate_nary_codec,
})


# ===========================================================================
# 430：扁平化多级双向链表
# ===========================================================================

def _flatten_build_code(top: list[int], child_map: dict[int, list[int]]) -> tuple[str, int]:
    """生成显式构造多级链表的 C++ 代码；返回 (代码, 节点总数)。"""
    all_nodes: list[int] = []
    for v in top:
        if v not in all_nodes:
            all_nodes.append(v)
    for parent in child_map:
        for v in child_map[parent]:
            if v not in all_nodes:
                all_nodes.append(v)
    lines = []
    for v in all_nodes:
        lines.append(f"        Node* lc_n{v} = new Node({v});")
    def link_list(values: list[int]) -> None:
        for a, b in zip(values, values[1:]):
            lines.append(f"        lc_n{a}->next = lc_n{b}; lc_n{b}->prev = lc_n{a};")
    link_list(top)
    for parent in child_map:
        children = child_map[parent]
        link_list(children)
        lines.append(f"        lc_n{parent}->child = lc_n{children[0]};")
    head = "nullptr" if not top else f"lc_n{top[0]}"
    lines.append(f"        Node* lc_head = {head};")
    return "\n".join(lines), len(all_nodes)


def generate_flatten_multilevel(p: dict) -> str:
    node_def = r'''
// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
    Node() : val(0), prev(nullptr), next(nullptr), child(nullptr) {}
    explicit Node(int _val) : val(_val), prev(nullptr), next(nullptr), child(nullptr) {}
};
'''
    class_code = r'''
class Solution {
public:
    Node* flatten(Node* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    helper = r'''
inline std::string lc_flatten_serialize(Node* head, int n) {
    if (n == 0) return head == nullptr ? "[]" : "\"__non_null_for_empty__\"";
    if (head == nullptr) return "[]";
    vector<int> vals;
    Node* prev = nullptr;
    Node* cur = head;
    for (int i = 0; i < n; ++i) {
        if (cur == nullptr) return "\"__short_list__\"";
        if (cur->prev != prev) return "\"__bad_prev_pointer__\"";
        vals.push_back(cur->val);
        prev = cur;
        cur = cur->next;
    }
    if (cur != nullptr) return "\"__too_long__\"";
    return lc::to_json(vals);
}
'''
    specs = [
        ([1, 2, 3, 4, 5, 6], {3: [7, 8, 9, 10], 8: [11, 12]}),
        ([1, 2], {1: [3]}),
        ([], {}),
    ]
    tests = []
    expected_inputs = [
        "head = [1,2,3,4,5,6,null,null,null,7,8,9,10,null,null,11,12]",
        "head = [1,2,null,3]",
        "head = []",
    ]
    for idx, sample in enumerate(function_samples(p)):
        if idx >= len(specs) or sample.input_text.strip() != expected_inputs[idx]:
            raise ValueError("430 的多级链表样例结构与硬编码结构不一致，请更新 generate_flatten_multilevel 的 specs")
        top, child_map = specs[idx]
        build_code, total = _flatten_build_code(top, child_map)
        # 去掉冗余变量警告
        body = (
            build_code + "\n"
            "        Solution solver;\n"
            "        Node* lc_result = lc::timed([&] { return solver.flatten(lc_head); });\n"
            f"        return lc_flatten_serialize(lc_result, {total});"
        )
        expected = parse_jsonish(sample.output_text or "[]")
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    notes = [
        "说明：本地按题目的多级链表格式构造样例，并检查 next/prev 指针与扁平化结果。",
        "输出为扁平化后从头到尾的节点值数组。",
    ]
    return assemble_problem(p, class_code, "\n".join(tests), pre_class=node_def, post_class=helper, notes=notes)


SPECIAL_HANDLERS[430] = generate_flatten_multilevel


# ===========================================================================
# 交互式 API：157 / 158 / 277 / 278 / 374 / 470 / 489
# ===========================================================================

READ4_API_CPP = r'''
// 本地补全 read4 API，模拟一个只能通过 read4 读取的文件。
namespace lc_read4 {
inline std::string file;
inline int pos = 0;
}

inline int read4(char* buf4) {
    int k = 0;
    while (k < 4 && lc_read4::pos < (int)lc_read4::file.size()) {
        buf4[k++] = lc_read4::file[lc_read4::pos++];
    }
    return k;
}
'''


def generate_read4(p: dict) -> str:
    is_multi = p["id"] == 158
    class_code = r'''
class Solution {
public:
    int read(char *buf, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};
'''
    tests = []
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        vals = parse_input_items(raw)
        if len(vals) == 1:
            file_s, n = vals[0], None  # 不太可能
        elif len(vals) == 2:
            file_s, n = vals[0], vals[1]
        else:
            continue
        if not isinstance(file_s, str):
            continue
        name = f"样例 {i + 1}"
        if not is_multi:
            if not isinstance(n, int):
                continue
            k = min(max(n, 0), len(file_s))
            expected = to_json_text([k, file_s[:k]])
            body = (
                f"        lc_read4::file = {cpp_string_literal(file_s)};\n"
                "        lc_read4::pos = 0;\n"
                f"        int lc_n = {n};\n"
                "        vector<char> lc_buf(lc_n > 0 ? lc_n : 1);\n"
                "        Solution solver;\n"
                "        int lc_k = lc::timed([&] { return solver.read(lc_buf.data(), lc_n); });\n"
                "        if (lc_k < 0 || lc_k > lc_n) lc_k = 0;\n"
                "        std::string lc_out(lc_buf.data(), lc_k);\n"
                '        return "[" + std::to_string(lc_k) + "," + lc::to_json(lc_out) + "]";'
            )
        else:
            queries = n
            if not isinstance(queries, list):
                continue
            # 期望：顺序读取，每次最多读取 n 个字符
            chunks = []
            pos = 0
            for q in queries:
                take = min(max(q, 0), len(file_s) - pos)
                chunks.append(file_s[pos:pos + take])
                pos += take
            expected = to_json_text(chunks)
            q_code = ", ".join(str(int(x)) for x in queries)
            body = (
                f"        lc_read4::file = {cpp_string_literal(file_s)};\n"
                "        lc_read4::pos = 0;\n"
                f"        vector<int> lc_queries = {{{q_code}}};\n"
                "        Solution solver;\n"
                "        vector<string> lc_chunks;\n"
                "        lc::timed([&] {\n"
                "            for (int lc_n : lc_queries) {\n"
                "                vector<char> lc_buf(lc_n > 0 ? lc_n : 1);\n"
                "                int lc_k = solver.read(lc_buf.data(), lc_n);\n"
                "                if (lc_k < 0 || lc_k > lc_n) lc_k = 0;\n"
                "                lc_chunks.emplace_back(lc_buf.data(), lc_k);\n"
                "            }\n"
                "        });\n"
                "        return lc::to_json(lc_chunks);"
            )
        tests.append(
            f"    suite.add({cpp_string_literal(name)}, {cpp_string_literal(raw)}, "
            f"{cpp_string_literal(expected)}, []() -> std::string {{\n{body}\n    }});"
        )
    notes = [
        "说明：会员题；本地补全了 read4 API，样例输入来自官方示例的 file/queries 数据。",
        "本地会同时检查返回值 k 与写入 buf 的内容（157/158 的返回结果用 [k, 内容] 或字符串数组表示）。",
    ]
    if is_multi:
        notes[1] = "说明：会员题；本地补全了 read4 API，并连续多次调用 read 来检查内部状态。"
    return assemble_problem(p, class_code, "\n".join(tests), pre_class=READ4_API_CPP, notes=notes)


def generate_first_bad_version(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    int firstBadVersion(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};
'''
    api = r'''
namespace lc_api {
inline int bad_version = 1;
}
inline bool isBadVersion(int version) { return version >= lc_api::bad_version; }
'''
    tests = []
    for sample in function_samples(p):
        v = sample.input_values
        if len(v) != 2:
            continue
        n, bad = v
        body = (
            f"        int lc_n = {n};\n"
            f"        lc_api::bad_version = {bad};\n"
            "        Solution solver;\n"
            "        int lc_result = lc::timed([&] { return solver.firstBadVersion(lc_n); });\n"
            "        return lc::to_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(sample.output_text or str(bad))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=api,
        notes=[
            "说明：本地补全了 isBadVersion API；每个样例会设置对应的 bad 值。",
        ],
    )


def generate_guess_number(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    int guessNumber(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};
'''
    api = r'''
namespace lc_api {
inline int picked = 1;
}
inline int guess(int num) {
    if (num > lc_api::picked) return -1;
    if (num < lc_api::picked) return 1;
    return 0;
}
'''
    tests = []
    for sample in function_samples(p):
        v = sample.input_values
        if len(v) != 2:
            continue
        n, picked = v
        body = (
            f"        int lc_n = {n};\n"
            f"        lc_api::picked = {picked};\n"
            "        Solution solver;\n"
            "        int lc_result = lc::timed([&] { return solver.guessNumber(lc_n); });\n"
            "        return lc::to_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(sample.output_text or str(picked))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=api,
        notes=["说明：本地补全了 guess API；每个样例会设置对应的 pick 值。"],
    )


def generate_celebrity(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    int findCelebrity(int n) {
        // TODO(leetcode): 在这里写你的解法
        return -1;
    }
};
'''
    api = r'''
namespace lc_api {
inline vector<vector<int>> relation;
}
inline bool knows(int a, int b) { return lc_api::relation[a][b] != 0; }
'''
    tests = []
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        vals = parse_input_items(raw)
        if len(vals) != 1 or not isinstance(vals[0], list):
            continue
        graph = vals[0]
        n = len(graph)
        expected = -1
        for cand in range(n):
            if all(i == cand or graph[i][cand] == 1 for i in range(n)) and all(
                j == cand or graph[cand][j] == 0 for j in range(n)
            ):
                expected = cand
                break
        body = (
            f"        lc_api::relation = {cpp_expr('integer[][]', graph)};\n"
            f"        int lc_n = {n};\n"
            "        Solution solver;\n"
            "        int lc_result = lc::timed([&] { return solver.findCelebrity(lc_n); });\n"
            "        return lc::to_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(f'样例 {i + 1}')}, {cpp_string_literal(raw)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=api,
        notes=[
            "说明：会员题；本地补全了 knows API，并从输入关系矩阵计算期望的名人编号（无名人时为 -1）。",
        ],
    )


def generate_rand10(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    int rand10() {
        // TODO(leetcode): 在这里写你的解法
        return 1;
    }
};
'''
    api = r'''
#include <random>
inline int rand7() {
    static std::mt19937 rng(123456789u);
    static std::uniform_int_distribution<int> dist(1, 7);
    return dist(rng);
}
'''
    tests = []
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        vals = parse_input_items(raw)
        if len(vals) != 1:
            continue
        n = int(vals[0])
        body = (
            f"        int lc_n = {n};\n"
            "        Solution solver;\n"
            "        vector<int> lc_out;\n"
            "        lc::timed([&] { for (int i = 0; i < lc_n; ++i) lc_out.push_back(solver.rand10()); });\n"
            "        return lc::to_json(lc_out);"
        )
        tests.append(
            f"    suite.add_manual({cpp_string_literal('本地用例 ' + str(i + 1))}, {cpp_string_literal(raw)}, "
            f"[]() -> std::string {{\n{body}\n    }});"
        )
    tests.append(
        '    suite.add_manual("范围检查（人工观察）", "200 次调用", []() -> std::string {\n'
        "        Solution solver;\n"
        "        vector<int> lc_out;\n"
        "        lc::timed([&] { for (int i = 0; i < 200; ++i) lc_out.push_back(solver.rand10()); });\n"
        "        return lc::to_json(lc_out);\n"
        "    });"
    )
    return assemble_problem(
        p, class_code, "\n".join(tests), pre_class=api,
        notes=[
            "说明：rand7 的随机序列不可复现，官方示例输出也只是示意；本地用手动核对模式展示结果。",
            "正确性要求：rand10 每次返回 [1,10] 内的整数，且分布均匀；本地样例不做精确序列比较。",
        ],
    )


def generate_robot(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    void cleanRoom(Robot& robot) {
        // TODO(leetcode): 在这里写你的解法
    }
};
'''
    api = r'''
// 本地补全扫地机器人 API；与 LeetCode 的 Robot 接口一致。
class Robot {
public:
    vector<vector<int>> room;
    int row;
    int col;
    int dir;
    int cleaned = 0;

    Robot(const vector<vector<int>>& room_, int row_, int col_)
        : room(room_), row(row_), col(col_), dir(0) {}

    bool move() {
        static const int dr[4] = {-1, 0, 1, 0};
        static const int dc[4] = {0, 1, 0, -1};
        int nr = row + dr[dir];
        int nc = col + dc[dir];
        if (nr < 0 || nc < 0 || nr >= (int)room.size() || nc >= (int)room[0].size()) return false;
        if (room[nr][nc] == 0) return false;
        row = nr;
        col = nc;
        return true;
    }
    void turnLeft() { dir = (dir + 3) % 4; }
    void turnRight() { dir = (dir + 1) % 4; }
    void clean() {
        if (room[row][col] == 1) {
            room[row][col] = 2;
            ++cleaned;
        }
    }
};
'''
    tests = []
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        vals = parse_input_items(raw)
        if len(vals) != 3:
            continue
        room, row, col = vals
        if not isinstance(room, list) or not room:
            continue
        # 只统计从起点可达的可通行格子（正常 LeetCode 数据中整个房间连通）
        if not (0 <= row < len(room) and 0 <= col < len(room[row])) or room[row][col] != 1:
            continue
        total = 0
        seen = {(row, col)}
        queue = [(row, col)]
        while queue:
            r, c = queue.pop()
            total += 1
            for nr, nc in ((r - 1, c), (r + 1, c), (r, c - 1), (r, c + 1)):
                if 0 <= nr < len(room) and 0 <= nc < len(room[nr]) and room[nr][nc] == 1 and (nr, nc) not in seen:
                    seen.add((nr, nc))
                    queue.append((nr, nc))
        body = (
            f"        vector<vector<int>> lc_room = {cpp_expr('integer[][]', room)};\n"
            f"        Robot lc_robot(lc_room, {row}, {col});\n"
            "        Solution solver;\n"
            "        lc::timed([&] { solver.cleanRoom(lc_robot); });\n"
            "        return lc::to_json(lc_robot.cleaned);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(f'样例 {i + 1}')}, {cpp_string_literal(raw)}, "
            f"{cpp_string_literal(to_json_string(total))}, []() -> std::string {{\n{body}\n    }});"
        )
    notes = [
        "说明：会员题；本地按题意实现 Robot 模拟器（0=墙，1=可通行且未清洁，2=已清洁）。",
        "本地输出为本次 cleanRoom 调用中机器人实际清洁过的格子数；全部可通行格子都被清洁才算通过。",
        "机器人初始朝上；cleanRoom 可以通过 Robot 的 move/turnLeft/turnRight/clean 接口完成搜索。",
    ]
    return assemble_problem(p, class_code, "\n".join(tests), pre_class=api, notes=notes)


SPECIAL_HANDLERS.update({
    157: generate_read4,
    158: generate_read4,
    277: generate_celebrity,
    278: generate_first_bad_version,
    374: generate_guess_number,
    470: generate_rand10,
    489: generate_robot,
})


def to_json_string(value: Any) -> str:
    return json.dumps(value, ensure_ascii=False, separators=(",", ":"))



# ===========================================================================
# 285：二叉搜索树中的中序后继（会员题，metaData 的 p 是节点值）
# ===========================================================================

def generate_inorder_successor(p: dict) -> str:
    class_code = r'''
class Solution {
public:
    TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};
'''
    tests = []
    for i, raw in enumerate(p.get("jsonExampleTestcases") or []):
        vals = parse_input_items(raw)
        if len(vals) != 2:
            continue
        tree_vals, target = vals
        if not isinstance(tree_vals, list):
            continue
        py_tree = _py_make_tree(tree_vals)
        order = _py_inorder(py_tree)
        succ = None
        for x in order:
            if x > target:
                succ = x
                break
        body = (
            f"        TreeNode* lc_root = {cpp_expr('TreeNode', tree_vals)};\n"
            f"        TreeNode* lc_p = lc_find_tree_node(lc_root, {int(target)});\n"
            "        Solution solver;\n"
            "        TreeNode* lc_result = lc::timed([&] { return solver.inorderSuccessor(lc_root, lc_p); });\n"
            '        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);'
        )
        tests.append(
            f"    suite.add({cpp_string_literal(f'样例 {i + 1}')}, {cpp_string_literal(raw)}, "
            f"{cpp_string_literal(to_json_text(succ))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        post_class=r'''
inline TreeNode* lc_find_tree_node(TreeNode* root, int value) {
    if (root == nullptr) return nullptr;
    if (root->val == value) return root;
    TreeNode* left = lc_find_tree_node(root->left, value);
    return left != nullptr ? left : lc_find_tree_node(root->right, value);
}
''',
        notes=[
            "说明：会员题；本地补全了“metaData 里的 p 实际是节点值”这一签名差异，并按中序遍历计算后继值。",
            "本地输出为后继节点的值；不存在时输出 null。",
        ],
    )


SPECIAL_HANDLERS[285] = generate_inorder_successor


# ===========================================================================
# 68：文本左右对齐（题面 HTML 的连续空格会丢失，期望值由输入计算）
# ===========================================================================

def _text_justify(words: list[str], max_width: int) -> list[str]:
    lines: list[str] = []
    i = 0
    n = len(words)
    while i < n:
        j = i
        length = len(words[j])
        while j + 1 < n and length + 1 + len(words[j + 1]) <= max_width:
            j += 1
            length += 1 + len(words[j])
        line_words = words[i:j + 1]
        if j == n - 1:
            line = " ".join(line_words)
            line += " " * (max_width - len(line))
        elif len(line_words) == 1:
            line = line_words[0] + " " * (max_width - len(line_words[0]))
        else:
            gaps = len(line_words) - 1
            total = max_width - sum(len(w) for w in line_words)
            base, extra = divmod(total, gaps)
            parts: list[str] = []
            for k, w in enumerate(line_words):
                parts.append(w)
                if k < gaps:
                    parts.append(" " * (base + (1 if k < extra else 0)))
            line = "".join(parts)
        lines.append(line)
        i = j + 1
    return lines


def generate_text_justification(p: dict) -> str:
    class_code = class_code_function(p)
    tests = []
    for sample in function_samples(p):
        if len(sample.input_values) != 2:
            continue
        words, max_width = sample.input_values
        if not isinstance(words, list) or not isinstance(max_width, int):
            continue
        expected = _text_justify([str(x) for x in words], max_width)
        body = (
            f"        vector<string> words = {cpp_expr('string[]', words)};\n"
            f"        int maxWidth = {max_width};\n"
            "        Solution solver;\n"
            "        auto lc_result = lc::timed([&] { return solver.fullJustify(words, maxWidth); });\n"
            "        return lc::to_json(lc_result);"
        )
        tests.append(
            f"    suite.add({cpp_string_literal(sample.name)}, {cpp_string_literal(sample.input_text)}, "
            f"{cpp_string_literal(to_json_text(expected))}, []() -> std::string {{\n{body}\n    }});"
        )
    return assemble_problem(
        p, class_code, "\n".join(tests),
        notes=[
            "说明：题面中的连续空格在 HTML 抽取时会被压缩，因此本地期望输出由输入按题目规则重新计算。",
            "比较结果时会保留每行空格数，能正确验证左右对齐与末行左对齐。",
        ],
    )


SPECIAL_HANDLERS[68] = generate_text_justification

if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from toolchain import configure_utf8_stdio

    configure_utf8_stdio()
    sys.exit(main())
