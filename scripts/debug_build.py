#!/usr/bin/env python3
"""编译当前正在编辑的 LeetCode 题目，生成带调试符号的可执行文件。

供 VS Code 的 .vscode/tasks.json 在按 F5 前调用：
    python3 scripts/debug_build.py problems/0001-two-sum/solution.cpp

输出固定到：
    build/debug/problems/<题号-slug>/solution

这样 .vscode/launch.json 可以用
${workspaceFolder}/build/debug/${relativeFileDirname}/solution 启动调试。
"""
from __future__ import annotations

import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path
from typing import NoReturn

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DEBUG_FLAGS = "-std=c++17 -O0 -g -fno-omit-frame-pointer"


def die(message: str, code: int = 2) -> NoReturn:
    print(f"错误: {message}", file=sys.stderr)
    raise SystemExit(code)


def main(argv: list[str] | None = None) -> int:
    args = list(sys.argv[1:] if argv is None else argv)
    if len(args) != 1 or args[0] in ("-h", "--help"):
        print("用法: python3 scripts/debug_build.py <problems/.../solution.cpp>")
        return 0 if args and args[0] in ("-h", "--help") else 2

    source = Path(args[0]).expanduser()
    try:
        source = source.resolve()
        root = ROOT.resolve()
        rel = source.relative_to(root)
    except (OSError, ValueError):
        die("请在项目根目录的 problems/<题目>/solution.cpp 中按 F5 调试。\n"
            f"  当前文件: {args[0]}\n"
            f"  项目根目录: {ROOT}")
    if rel.parts[:1] != ("problems",) or len(rel.parts) != 3 or rel.name != "solution.cpp":
        die("F5 调试只支持 problems/<题号-slug>/solution.cpp。\n"
            f"  当前文件: {rel}\n"
            "  请先打开要调试的题目文件，再按 F5。")
    if not source.is_file():
        die(f"源文件不存在: {rel}")

    cxx = os.environ.get("CXX") or "g++"
    compiler = shutil.which(cxx)
    if compiler is None:
        die(f"找不到 C++ 编译器 {cxx!r}。请安装 g++，或设置环境变量 CXX。")
    flags = shlex.split(os.environ.get("LC_DEBUG_CXXFLAGS", DEFAULT_DEBUG_FLAGS))
    out_dir = root / "build" / "debug" / rel.parent
    out_dir.mkdir(parents=True, exist_ok=True)
    executable = out_dir / "solution"
    cmd = [
        compiler,
        *flags,
        "-fdiagnostics-color=never",
        "-I", str(root / "include"),
        str(source),
        "-o", str(executable),
    ]
    print(f"调试构建: {rel}")
    proc = subprocess.run(cmd, cwd=str(root))
    if proc.returncode != 0:
        print("\n调试构建失败，无法启动调试。请先修复上面的编译错误。", file=sys.stderr)
        return proc.returncode
    print(f"调试程序: {executable.relative_to(root)}")
    print("按 F5 后由 gdb 启动；在代码行号左侧点击可设置断点。")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
