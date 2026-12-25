#!/usr/bin/env python3
"""为 LeetCode 1–500 的 C++ 模板生成 clangd 使用的 compile_commands.json。

用法：
    python3 scripts/generate_compile_commands.py
    python3 scripts/generate_compile_commands.py --debug
    ./lc compdb
    lc.cmd compdb

环境变量：
    CXX               编译器（Windows 默认自动查找 MSVC，Linux 默认 g++）
    LC_CXXFLAGS       编译参数（默认使用当前工具链的优化参数）
    LC_DEBUG_CXXFLAGS --debug 时的编译参数

生成的是 JSON Compilation Database 标准格式；clangd/VSCode clangd 插件会从
工作区根目录自动读取。文件路径采用绝对路径，工作区移动后请重新生成。
在 Windows 上参数为 cl.exe 形式；若 clangd 无法找到 MSVC 系统头文件，可以改用
C/C++ 扩展的 IntelliSense，或让 clangd 使用已初始化的 MSVC 开发环境。
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path
from typing import Any

try:
    from toolchain import (
        ROOT,
        Toolchain,
        ToolchainError,
        configure_utf8_stdio,
        resolve_toolchain,
        split_flags,
    )
except ModuleNotFoundError:  # 支持 python -m scripts.generate_compile_commands
    from scripts.toolchain import (
        ROOT,
        Toolchain,
        ToolchainError,
        configure_utf8_stdio,
        resolve_toolchain,
        split_flags,
    )

DEFAULT_DATA = ROOT / "data" / "problems.json"
DEFAULT_OUTPUT = ROOT / "compile_commands.json"
CLI_NAME = "lc.cmd" if os.name == "nt" else "./lc"


def build_entries(
    problems: list[dict[str, Any]],
    root: Path = ROOT,
    compiler: str | None = None,
    flags: list[str] | None = None,
    toolchain: Toolchain | None = None,
) -> tuple[list[dict[str, Any]], list[int]]:
    """构造编译数据库条目；返回 (entries, 缺失的题号)。"""
    root = root.resolve()
    include_dir = root / "include"
    tc = toolchain or resolve_toolchain(compiler_override=compiler)
    compile_flags = list(flags) if flags is not None else list(tc.compdb_flags)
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
            "arguments": tc.compile_only_command(source, include_dir, compile_flags),
        })
    return entries, missing


def write_compile_commands(
    root: Path = ROOT,
    problems: list[dict[str, Any]] | None = None,
    data_path: Path | None = None,
    output_path: Path | None = None,
    compiler: str | None = None,
    flags: list[str] | None = None,
    toolchain: Toolchain | None = None,
) -> tuple[Path, int, list[int]]:
    """读取数据并写入 compile_commands.json，返回 (路径, 条目数, 缺失题号)。"""
    root = root.resolve()
    if problems is None:
        source = Path(data_path) if data_path is not None else DEFAULT_DATA
        with source.open(encoding="utf-8") as f:
            data = json.load(f)
        problems = data["problems"]
    entries, missing = build_entries(
        problems, root=root, compiler=compiler, flags=flags, toolchain=toolchain
    )
    target = Path(output_path) if output_path is not None else root / "compile_commands.json"
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("w", encoding="utf-8", newline="\n") as f:
        json.dump(entries, f, ensure_ascii=False, indent=2)
        f.write("\n")
    return target, len(entries), missing


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="生成 clangd 使用的 compile_commands.json（覆盖全部 C++ 题目模板）",
    )
    parser.add_argument("--data", default=str(DEFAULT_DATA), help="数据文件（默认 data/problems.json）")
    parser.add_argument("--output", default=str(DEFAULT_OUTPUT), help="输出路径（默认 compile_commands.json）")
    parser.add_argument(
        "--compiler",
        help="编译器路径（默认 MSVC：Windows；g++：Linux；也读取环境变量 CXX）",
    )
    mode_group = parser.add_mutually_exclusive_group()
    mode_group.add_argument(
        "--debug",
        action="store_true",
        help="生成 Debug 模式参数（MSVC: /Od /Zi；g++: -O0 -g；可用 LC_DEBUG_CXXFLAGS 覆盖）",
    )
    mode_group.add_argument(
        "--cxxflags",
        help="自定义编译参数（默认使用当前工具链的优化参数或环境变量 LC_CXXFLAGS）",
    )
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

    try:
        toolchain = resolve_toolchain(compiler_override=args.compiler)
        if args.debug:
            flags = list(toolchain.debug_flags)
        elif args.cxxflags is not None:
            flags = split_flags(args.cxxflags)
        else:
            flags = list(toolchain.compdb_flags)
    except ToolchainError as exc:
        print(f"错误: {exc}", file=sys.stderr)
        return 1

    try:
        target, count, missing = write_compile_commands(
            root=ROOT,
            problems=problems,
            output_path=Path(args.output),
            compiler=args.compiler,
            flags=flags,
            toolchain=toolchain,
        )
    except (OSError, ToolchainError) as exc:
        print(f"错误: 无法生成编译数据库: {exc}", file=sys.stderr)
        return 1

    try:
        shown = target.resolve().relative_to(ROOT.resolve())
    except ValueError:
        shown = target.resolve()
    print(f"已生成 {shown}: {count} 个 C++ 编译单元")
    print(f"  工具链: {'MSVC (x64)' if toolchain.is_msvc else 'gcc 兼容编译器'}")
    print(f"  编译器: {toolchain.compiler}")
    print(f"  模式: {'Debug' if args.debug else '默认'}")
    include_flag = "/I" if toolchain.is_msvc else "-I"
    print(f"  参数: {' '.join(flags)} + {include_flag} include")
    if args.debug:
        print(f"  提示: 需要恢复默认数据库时运行 {CLI_NAME} compdb；"
              "想同时保留两份可用 -o 指定另一路径。")
    if missing:
        print(f"  警告: {len(missing)} 个模板文件缺失: {missing[:10]}"
              + (" ..." if len(missing) > 10 else ""), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    configure_utf8_stdio()
    sys.exit(main())
