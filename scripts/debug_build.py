#!/usr/bin/env python3
"""用当前工具链编译正在编辑的 LeetCode 题目，生成带调试符号的可执行文件。

供 VS Code 的 .vscode/tasks.json 在按 F5 前调用：
    python3 scripts/debug_build.py problems/0001-two-sum/solution.cpp   # Linux
    py -3 scripts\\debug_build.py problems\\0001-two-sum\\solution.cpp   # Windows

Linux + g++ 输出到 build/debug/problems/<题目目录>/solution；
Windows + MSVC 输出到 build/msvc-x64/debug/problems/<题目目录>/solution.exe。
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path
from typing import NoReturn

try:
    from toolchain import (
        ToolchainError,
        build_lock,
        configure_utf8_stdio,
        ensure_platform_object,
        format_command,
        resolve_toolchain,
    )
except ModuleNotFoundError:  # 支持 python -m scripts.debug_build
    from scripts.toolchain import (
        ToolchainError,
        build_lock,
        configure_utf8_stdio,
        ensure_platform_object,
        format_command,
        resolve_toolchain,
    )

ROOT = Path(__file__).resolve().parent.parent


def die(message: str, code: int = 2) -> NoReturn:
    print(f"错误: {message}", file=sys.stderr)
    raise SystemExit(code)


def main(argv: list[str] | None = None) -> int:
    args = list(sys.argv[1:] if argv is None else argv)
    if len(args) != 1 or args[0] in ("-h", "--help"):
        print("用法: python scripts/debug_build.py <problems/.../solution.cpp>")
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

    try:
        toolchain = resolve_toolchain()
        platform_object = ensure_platform_object(toolchain, root, debug=True)
    except ToolchainError as exc:
        die(str(exc))

    executable = toolchain.debug_executable(root, rel.parent)
    executable.parent.mkdir(parents=True, exist_ok=True)
    cmd = toolchain.compile_command(
        root,
        source,
        executable,
        debug=True,
        platform_object=platform_object,
        extra_flags=() if toolchain.is_msvc else ("-fdiagnostics-color=never",),
    )
    print(f"调试构建: {rel}")
    print(f"编译器: {toolchain.compiler}")
    try:
        with build_lock(executable.parent / "build.lock"):
            proc = subprocess.run(
                cmd,
                cwd=str(root),
                env=dict(toolchain.env) if toolchain.env is not None else None,
            )
    except ToolchainError as exc:
        die(str(exc))
    except OSError as exc:
        die(f"无法启动编译器: {exc}")
    if proc.returncode != 0:
        print("\n调试构建失败，无法启动调试。请先修复上面的编译错误。", file=sys.stderr)
        print(f"编译命令: {format_command(cmd)}", file=sys.stderr)
        return proc.returncode
    print(f"调试程序: {executable.relative_to(root)}")
    if toolchain.is_msvc:
        print("按 F5 后由 MSVC 调试器（cppvsdbg）启动；在代码行号左侧点击可设置断点。")
    else:
        print("按 F5 后由 gdb 启动；在代码行号左侧点击可设置断点。")
    return 0


if __name__ == "__main__":
    configure_utf8_stdio()
    raise SystemExit(main())
