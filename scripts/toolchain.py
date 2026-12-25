#!/usr/bin/env python3
"""共享的 C++ 工具链适配层。

Linux 默认使用 g++，Windows 默认使用 MSVC（x64）。``lc``、调试构建脚本和
编译数据库脚本都通过这里取得编译器、参数、产物路径与环境，避免各自维护
一套平台判断。
"""
from __future__ import annotations

import atexit
import ctypes
import errno
import hashlib
import json
import locale
import ntpath
import os
import shlex
import shutil
import subprocess
import sys
import threading
import time
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Iterator, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
INCLUDE_DIR = ROOT / "include"
HEADER = INCLUDE_DIR / "lc.hpp"
PLATFORM_HELPER = INCLUDE_DIR / "lc_platform_win.cpp"

IS_WINDOWS = os.name == "nt"
MSVC_STACK_RESERVE = "8388608"

GCC_RELEASE_FLAGS = ("-std=c++17", "-O2", "-pipe")
GCC_COMPDB_FLAGS = ("-std=c++17", "-O2")
GCC_DEBUG_FLAGS = ("-std=c++17", "-O0", "-g", "-fno-omit-frame-pointer")

MSVC_RELEASE_FLAGS = ("/std:c++17", "/O2", "/EHsc", "/utf-8")
MSVC_DEBUG_FLAGS = ("/std:c++17", "/Od", "/Zi", "/EHsc", "/utf-8")


class ToolchainError(RuntimeError):
    """编译器不可用、环境初始化失败或平台支持文件编译失败。"""


@dataclass(frozen=True)
class Toolchain:
    kind: str
    name: str
    compiler: str
    env: Mapping[str, str] | None
    release_flags: tuple[str, ...]
    compdb_flags: tuple[str, ...]
    debug_flags: tuple[str, ...]
    exe_suffix: str
    env_source: str = ""

    @property
    def is_msvc(self) -> bool:
        return self.kind == "msvc"

    def include_args(self, include_dir: Path) -> list[str]:
        flag = "/I" if self.is_msvc else "-I"
        return [flag, str(include_dir)]

    def build_signature(self, *, debug: bool = False) -> str:
        flags = self.debug_flags if debug else self.release_flags
        return json.dumps(
            {
                "kind": self.kind,
                "compiler": self.compiler,
                "flags": list(flags),
                "mode": "debug" if debug else "release",
            },
            ensure_ascii=False,
            sort_keys=True,
        )

    def artifact_signature(self, root: Path, *, debug: bool = False) -> str:
        """可执行文件/平台支持文件的缓存签名。

        除工具链与参数外，MSVC 还纳入 lc_platform_win.cpp 的内容哈希，确保
        修改平台支持文件（即使修改时间未变化）后，已链接旧 helper 的题解会重编。
        """
        signature = self.build_signature(debug=debug)
        if not self.is_msvc:
            return signature
        helper = root / "include" / "lc_platform_win.cpp"
        try:
            digest = hashlib.sha256(helper.read_bytes()).hexdigest()
        except OSError:
            digest = ""
        return signature + "\nplatform_helper_sha256:" + digest

    def release_executable(self, root: Path, problem_id: int | str) -> Path:
        pid = f"{int(problem_id):04d}"
        filename = "solution" + self.exe_suffix
        if self.is_msvc:
            return root / "build" / self.name / pid / filename
        return root / "build" / pid / filename

    def debug_executable(self, root: Path, relative_dir: Path) -> Path:
        """relative_dir 是相对项目根的题目目录，例如 problems/0001-two-sum。"""
        filename = "solution" + self.exe_suffix
        if self.is_msvc:
            return root / "build" / self.name / "debug" / relative_dir / filename
        return root / "build" / "debug" / relative_dir / filename

    def platform_object_path(self, root: Path, *, debug: bool = False) -> Path:
        mode = "debug" if debug else "release"
        return root / "build" / self.name / "platform" / mode / "lc_platform_win.obj"

    def compile_command(
        self,
        root: Path,
        source: Path,
        executable: Path,
        *,
        debug: bool = False,
        platform_object: Path | None = None,
        extra_flags: Sequence[str] = (),
    ) -> list[str]:
        flags = list(self.debug_flags if debug else self.release_flags)
        flags.extend(extra_flags)
        if not self.is_msvc:
            return [
                self.compiler,
                *flags,
                "-I",
                str(root / "include"),
                str(source),
                "-o",
                str(executable),
            ]

        if platform_object is None:
            raise ToolchainError("MSVC 构建缺少 Windows 平台支持目标文件")
        object_dir = executable.parent
        obj = object_dir / "solution.obj"
        command = [
            self.compiler,
            "/nologo",
            *flags,
            "/I",
            str(root / "include"),
            str(source),
            f"/Fe:{executable}",
            f"/Fo:{obj}",
        ]
        if debug:
            command.append(f"/Fd:{object_dir / 'solution_compile.pdb'}")
        command.append(str(platform_object))
        command.extend(["/link", f"/STACK:{MSVC_STACK_RESERVE}"])
        if debug:
            command.extend(["/DEBUG", f"/PDB:{object_dir / 'solution.pdb'}"])
        return command

    def platform_object_command(
        self, source: Path, obj: Path, *, debug: bool = False
    ) -> list[str]:
        if not self.is_msvc:
            raise ToolchainError("当前工具链不需要 Windows 平台支持文件")
        flags = list(self.debug_flags if debug else self.release_flags)
        command = [
            self.compiler,
            "/nologo",
            "/c",
            *flags,
            f"/Fo:{obj}",
        ]
        if debug:
            command.append(f"/Fd:{obj.with_name('lc_platform_win_compile.pdb')}")
        command.append(str(source))
        return command

    def compile_only_command(
        self, source: Path, include_dir: Path, flags: Sequence[str]
    ) -> list[str]:
        """编译数据库条目使用的命令（不链接，不包含平台支持文件）。"""
        command = [self.compiler, *flags, *self.include_args(include_dir)]
        command.extend(["/c" if self.is_msvc else "-c", str(source)])
        return command


def _env_get(env: Mapping[str, str], name: str) -> str:
    """Windows 环境变量名不区分大小写（set 输出常把 PATH 写作 Path）。"""
    target = name.upper()
    for key, value in env.items():
        if key.upper() == target:
            return value
    return ""


def _merge_env(base: Mapping[str, str], updates: Mapping[str, str]) -> dict[str, str]:
    merged = dict(base)
    if IS_WINDOWS:
        keys = {key.upper(): key for key in merged}
        for key, value in updates.items():
            if not key or key.startswith("="):
                continue
            old = keys.get(key.upper())
            if old is not None:
                merged.pop(old, None)
            merged[key] = value
            keys[key.upper()] = key
    else:
        merged.update(updates)
    return merged


def _split_windows_command_line(text: str) -> list[str]:
    """按 Windows/MSVC 的规则拆分用户传入的参数字符串（保留路径反斜杠）。"""
    shell32 = ctypes.WinDLL("shell32", use_last_error=True)
    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    shell32.CommandLineToArgvW.argtypes = [
        ctypes.c_wchar_p,
        ctypes.POINTER(ctypes.c_int),
    ]
    shell32.CommandLineToArgvW.restype = ctypes.c_void_p
    kernel32.LocalFree.argtypes = [ctypes.c_void_p]
    kernel32.LocalFree.restype = ctypes.c_void_p

    # CommandLineToArgvW 对第 0 个 token 使用特殊解析规则（当作可执行文件名），
    # 而这里的第一个 token 是 /std:c++20 或 /FI"..." 这样的选项；前面加一个
    # 占位 argv[0]，让所有真实选项都按普通参数规则解析，再丢弃占位项。
    command_line = "__lc_dummy__ " + text
    argc = ctypes.c_int(0)
    argv = shell32.CommandLineToArgvW(command_line, ctypes.byref(argc))
    if not argv:
        raise ToolchainError(f"无法解析编译参数: {text!r}")
    try:
        array = ctypes.cast(argv, ctypes.POINTER(ctypes.c_wchar_p))
        return [array[index] for index in range(1, argc.value)]
    finally:
        kernel32.LocalFree(argv)


def split_flags(raw: str) -> list[str]:
    """按目标平台规则拆分 LC_CXXFLAGS / LC_DEBUG_CXXFLAGS。"""
    if not raw.strip():
        return []
    if IS_WINDOWS:
        return _split_windows_command_line(raw)
    return shlex.split(raw)


def format_command(command: Sequence[object]) -> str:
    parts = [str(part) for part in command]
    if IS_WINDOWS:
        return subprocess.list2cmdline(parts)
    return shlex.join(parts)


def decode_output(data: bytes) -> str:
    """解码编译器输出：优先 UTF-8，失败后回退到系统 ANSI 代码页。"""
    if not data:
        return ""
    encodings = ["utf-8"]
    preferred = locale.getpreferredencoding(False)
    if preferred and preferred.lower() not in ("utf-8", "utf8"):
        encodings.append(preferred)
    if IS_WINDOWS:
        encodings.append("mbcs")
    for encoding in encodings:
        try:
            return data.decode(encoding)
        except (LookupError, UnicodeDecodeError):
            continue
    return data.decode("utf-8", errors="replace")


_CONSOLE_OUTPUT_CP_RESTORE: int | None = None


def _restore_console_output_cp() -> None:
    if _CONSOLE_OUTPUT_CP_RESTORE is None or not IS_WINDOWS:
        return
    try:
        kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        kernel32.SetConsoleOutputCP(ctypes.c_uint(_CONSOLE_OUTPUT_CP_RESTORE))
    except (AttributeError, OSError):
        pass


def enable_windows_virtual_terminal() -> bool:
    """尝试为当前 stdout 控制台启用 ANSI/VT 处理；管道或无控制台时返回 False。"""
    if not IS_WINDOWS:
        return False
    try:
        kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        kernel32.GetStdHandle.argtypes = [ctypes.c_ulong]
        kernel32.GetStdHandle.restype = ctypes.c_void_p
        kernel32.GetConsoleMode.argtypes = [
            ctypes.c_void_p,
            ctypes.POINTER(ctypes.c_ulong),
        ]
        kernel32.GetConsoleMode.restype = ctypes.c_int
        kernel32.SetConsoleMode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        kernel32.SetConsoleMode.restype = ctypes.c_int

        handle = kernel32.GetStdHandle(ctypes.c_ulong(-11).value)
        if not handle or handle == ctypes.c_void_p(-1).value:
            return False
        mode = ctypes.c_ulong(0)
        if not kernel32.GetConsoleMode(ctypes.c_void_p(handle), ctypes.byref(mode)):
            return False
        enable_vt = 0x0004  # ENABLE_VIRTUAL_TERMINAL_PROCESSING
        if mode.value & enable_vt:
            return True
        return bool(
            kernel32.SetConsoleMode(ctypes.c_void_p(handle), ctypes.c_ulong(mode.value | enable_vt))
        )
    except (AttributeError, OSError, ValueError):
        return False


def configure_utf8_stdio() -> None:
    """Windows 下统一 UTF-8 输出，并让真实控制台用 UTF-8 显示 C++ 子进程输出。"""
    global _CONSOLE_OUTPUT_CP_RESTORE
    if not IS_WINDOWS:
        return
    # Python 的 stdout 在真实控制台里按 Unicode 写入，但题解 exe 直接输出 UTF-8
    # 字节（/utf-8）；只有把控制台输出代码页切到 65001 才能正确显示中文。
    # 重定向/管道不使用控制台代码页，不修改。退出时恢复原代码页。
    try:
        if (
            sys.stdout is not None
            and sys.stdout.isatty()
            and _CONSOLE_OUTPUT_CP_RESTORE is None
        ):
            kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
            old_cp = int(kernel32.GetConsoleOutputCP())
            if old_cp and old_cp != 65001 and kernel32.SetConsoleOutputCP(65001):
                _CONSOLE_OUTPUT_CP_RESTORE = old_cp
                atexit.register(_restore_console_output_cp)
    except (AttributeError, OSError, ValueError):
        pass
    for name in ("stdout", "stderr"):
        stream = getattr(sys, name, None)
        if stream is not None and hasattr(stream, "reconfigure"):
            try:
                stream.reconfigure(encoding="utf-8", errors="replace", line_buffering=True)
            except (AttributeError, OSError, ValueError):
                pass


@contextmanager
def build_lock(path: Path, timeout: float = 240.0) -> Iterator[None]:
    """跨进程串行化同一个构建产物的写入。

    单个 lc 进程内的并发已经由线程池外的预构建和线程锁覆盖；这里用文件锁
    防止多个终端同时首次构建时争用同一个 obj / exe / PDB，并避免并发写入
    exe 与 build.stamp 时出现签名和产物不匹配。锁随进程退出自动释放。
    """
    path.parent.mkdir(parents=True, exist_ok=True)
    handle = open(path, "a+b")
    if IS_WINDOWS:
        import msvcrt

        try:
            handle.seek(0, os.SEEK_END)
            if handle.tell() == 0:
                handle.write(b"\0")
                handle.flush()
            deadline = time.monotonic() + timeout
            while True:
                try:
                    handle.seek(0)
                    msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError as exc:
                    if time.monotonic() >= deadline:
                        raise ToolchainError(
                            f"等待其他构建进程释放锁超时（>{timeout:.0f} 秒）: {path}"
                        ) from exc
                    time.sleep(0.1)
            try:
                yield
            finally:
                try:
                    handle.seek(0)
                    msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)
                except OSError:
                    pass
        finally:
            handle.close()
        return

    import fcntl

    try:
        deadline = time.monotonic() + timeout
        while True:
            try:
                fcntl.flock(handle.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
                break
            except OSError as exc:
                if time.monotonic() >= deadline:
                    raise ToolchainError(
                        f"等待其他构建进程释放锁超时（>{timeout:.0f} 秒）: {path}"
                    ) from exc
                if exc.errno not in (errno.EACCES, errno.EAGAIN):
                    raise ToolchainError(f"无法锁定构建文件 {path}: {exc}") from exc
                time.sleep(0.1)
        try:
            yield
        finally:
            try:
                fcntl.flock(handle.fileno(), fcntl.LOCK_UN)
            except OSError:
                pass
    finally:
        handle.close()


def _decode_command_output(data: bytes) -> str:
    """解码 vswhere 等系统命令输出（先 UTF-8，再系统代码页）。"""
    if not data:
        return ""
    for encoding in ("utf-8-sig", "mbcs" if IS_WINDOWS else locale.getpreferredencoding(False)):
        try:
            return data.decode(encoding)
        except (LookupError, UnicodeDecodeError):
            continue
    return data.decode("utf-8", errors="replace")


def _compiler_basename(name: str) -> str:
    base = ntpath.basename(name) if IS_WINDOWS else os.path.basename(name)
    lower = base.lower()
    return lower[:-4] if lower.endswith(".exe") else lower


def detect_toolchain_kind(compiler_override: str | None = None) -> str:
    """仅判断应按 MSVC 还是 GCC 风格工作，不查找编译器。"""
    forced = os.environ.get("LC_TOOLCHAIN", "").strip().lower()
    if forced:
        if forced in {"msvc", "cl", "msvc-x64"}:
            return "msvc"
        if forced in {"gcc", "g++", "clang", "clang++"}:
            return "gcc"
        raise ToolchainError(
            f"无法识别的 LC_TOOLCHAIN={forced!r}，可选 msvc 或 gcc。"
        )
    explicit = compiler_override or os.environ.get("CXX")
    if explicit:
        if _compiler_basename(explicit) == "cl":
            return "msvc"
        return "gcc"
    return "msvc" if IS_WINDOWS else "gcc"


def _find_vcvars() -> Path:
    override = os.environ.get("LC_VCVARS")
    if override:
        path = Path(override).expanduser()
        if path.is_file():
            return path.resolve()
        raise ToolchainError(
            f"LC_VCVARS 指向的文件不存在: {path}\n"
            "请把它设置为 vcvars64.bat 的完整路径。"
        )

    program_files_x86 = os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")
    program_files = os.environ.get("ProgramFiles", r"C:\Program Files")
    vswhere = (
        Path(program_files_x86)
        / "Microsoft Visual Studio"
        / "Installer"
        / "vswhere.exe"
    )
    if vswhere.is_file():
        try:
            proc = subprocess.run(
                [
                    str(vswhere),
                    "-latest",
                    "-products",
                    "*",
                    "-requires",
                    "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                    "-property",
                    "installationPath",
                ],
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                timeout=20,
            )
            install_root = _decode_command_output(proc.stdout).strip().splitlines()
            if proc.returncode == 0 and install_root:
                candidate = (
                    Path(install_root[0].strip())
                    / "VC"
                    / "Auxiliary"
                    / "Build"
                    / "vcvars64.bat"
                )
                if candidate.is_file():
                    return candidate.resolve()
        except (OSError, subprocess.SubprocessError):
            pass

    candidates: list[Path] = []
    for base in (program_files_x86, program_files):
        if not base:
            continue
        pattern = str(
            Path(base)
            / "Microsoft Visual Studio"
            / "*"
            / "*"
            / "VC"
            / "Auxiliary"
            / "Build"
            / "vcvars64.bat"
        )
        import glob

        candidates.extend(Path(item) for item in glob.glob(pattern))
    if candidates:
        return sorted(candidates)[-1].resolve()

    raise ToolchainError(
        "找不到 MSVC。请安装 Visual Studio 或 Build Tools（勾选“使用 C++ 的桌面开发”，"
        "包含 MSVC 与 Windows SDK），然后重新打开终端。\n"
        "如果已安装但不在默认位置，请把 LC_VCVARS 设置为 vcvars64.bat 的完整路径；"
        "也可以在 Visual Studio 的“Developer PowerShell”中运行。"
    )


def _load_vcvars_environment(vcvars: Path) -> dict[str, str]:
    """执行 vcvars64.bat 并用 UTF-16 的 set 输出取得完整构建环境。"""
    comspec = os.environ.get("ComSpec") or "cmd.exe"
    command = (
        f'"{comspec}" /u /d /s /c ""{vcvars}" >nul && set"'
    )
    try:
        proc = subprocess.run(
            command,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            timeout=90,
        )
    except (OSError, subprocess.SubprocessError) as exc:
        raise ToolchainError(f"启动 MSVC 开发环境失败: {exc}") from exc
    text = proc.stdout.decode("utf-16-le", errors="replace")
    if proc.returncode != 0:
        raise ToolchainError(
            f"初始化 MSVC 环境失败（退出码 {proc.returncode}）: {vcvars}\n"
            "请确认 Visual Studio 的 C++ 工作负载与 Windows SDK 已安装完整。"
        )
    updates: dict[str, str] = {}
    for line in text.splitlines():
        if not line or line.startswith("=") or "=" not in line:
            continue
        key, value = line.split("=", 1)
        if key:
            updates[key] = value
    if not _env_get(updates, "INCLUDE") or not _env_get(updates, "LIB"):
        raise ToolchainError(
            f"已运行 {vcvars}，但没有取得完整的 MSVC 头文件/库环境。\n"
            "请修复 Visual Studio 的 C++ 生成工具和 Windows SDK 安装。"
        )
    return _merge_env(os.environ, updates)


def _find_cl(explicit: str | None, env: Mapping[str, str]) -> str:
    search_path = _env_get(env, "PATH")
    if explicit:
        candidate = Path(explicit).expanduser()
        if candidate.is_file():
            return str(candidate.resolve())
        found = shutil.which(explicit, path=search_path)
        if found:
            return str(Path(found).resolve())
        raise ToolchainError(
            f"找不到指定的 MSVC 编译器 {explicit!r}。\n"
            "请把 CXX 设为 cl.exe 的完整路径，或删除 CXX 让工具自动查找 Visual Studio。"
        )
    found = shutil.which("cl.exe", path=search_path) or shutil.which("cl", path=search_path)
    if not found:
        raise ToolchainError(
            "已找到 Visual Studio 开发环境脚本，但其中没有 cl.exe。\n"
            "请安装“使用 C++ 的桌面开发”工作负载或 MSVC v143+ 生成工具。"
        )
    return str(Path(found).resolve())


def _prepare_msvc(compiler_override: str | None) -> tuple[str, dict[str, str], str]:
    explicit = compiler_override or os.environ.get("CXX")
    current_env = dict(os.environ)
    current_cl = shutil.which("cl.exe", path=_env_get(current_env, "PATH")) or shutil.which(
        "cl", path=_env_get(current_env, "PATH")
    )
    has_current_include = bool(current_env.get("INCLUDE") and current_env.get("LIB"))
    target_arch = _env_get(current_env, "VSCMD_ARG_TGT_ARCH").strip().lower()
    if target_arch:
        current_is_x64 = target_arch == "x64"
    else:
        current_is_x64 = bool(current_cl) and Path(current_cl).parent.name.lower() == "x64"
    current_env_usable = bool(current_cl and has_current_include and current_is_x64)

    if os.environ.get("LC_VCVARS"):
        vcvars = _find_vcvars()
        env = _load_vcvars_environment(vcvars)
        source = str(vcvars)
    elif current_env_usable:
        env = current_env
        source = "当前 VS 开发环境（x64）"
    else:
        vcvars = _find_vcvars()
        env = _load_vcvars_environment(vcvars)
        source = str(vcvars)

    compiler = _find_cl(explicit, env)
    if Path(compiler).parent.name.lower() != "x64":
        raise ToolchainError(
            "当前 Windows 支持以 x64 为目标，但选中的 cl.exe 不是 x64 编译器：\n"
            f"  {compiler}\n"
            "请在 x64 的 Visual Studio 开发者环境中运行，或删除 CXX 让工具自动加载 "
            "vcvars64.bat；CXX 若指向 cl.exe，请改为 Hostx64\\x64 或 Hostx86\\x64 下的路径。"
        )
    return compiler, env, source


def _resolve_gcc(compiler_override: str | None) -> Toolchain:
    name = compiler_override or os.environ.get("CXX") or "g++"
    found = shutil.which(name)
    if found is None:
        raise ToolchainError(
            f"找不到 C++ 编译器 {name!r}，请安装 g++（或 clang++）并加入 PATH，"
            "或者设置环境变量 CXX。"
        )
    override_raw = os.environ.get("LC_CXXFLAGS")
    release_flags = (
        tuple(split_flags(override_raw)) if override_raw is not None else GCC_RELEASE_FLAGS
    )
    compdb_raw = os.environ.get("LC_CXXFLAGS")
    compdb_flags = (
        tuple(split_flags(compdb_raw)) if compdb_raw is not None else GCC_COMPDB_FLAGS
    )
    debug_raw = os.environ.get("LC_DEBUG_CXXFLAGS")
    debug_flags = (
        tuple(split_flags(debug_raw)) if debug_raw is not None else GCC_DEBUG_FLAGS
    )
    return Toolchain(
        kind="gcc",
        name="gcc",
        # 不能 resolve()：clang++ 等驱动依赖 argv[0] 判断是否按 C++ 驱动链接
        # 标准库；/usr/bin/clang++ 解析后会变成 clang，导致链接阶段缺少 libstdc++。
        compiler=os.path.abspath(found),
        env=None,
        release_flags=release_flags,
        compdb_flags=compdb_flags,
        debug_flags=debug_flags,
        exe_suffix=".exe" if IS_WINDOWS else "",
    )


def _resolve_msvc(compiler_override: str | None) -> Toolchain:
    if not IS_WINDOWS:
        raise ToolchainError("MSVC 工具链仅支持在 Windows 上使用。")
    explicit = compiler_override or os.environ.get("CXX")
    if explicit and _compiler_basename(explicit) != "cl":
        raise ToolchainError(
            f"当前选择的是 MSVC 工具链，但 CXX={explicit!r} 不是 cl.exe。\n"
            "请删除 CXX，或把它设置为 x64 cl.exe 的完整路径。"
            "Windows 平台目前仅支持 MSVC x64 工具链。"
        )
    compiler, env, source = _prepare_msvc(compiler_override)
    override_raw = os.environ.get("LC_CXXFLAGS")
    release_flags = (
        tuple(split_flags(override_raw)) if override_raw is not None else MSVC_RELEASE_FLAGS
    )
    compdb_flags = release_flags if override_raw is not None else MSVC_RELEASE_FLAGS
    debug_raw = os.environ.get("LC_DEBUG_CXXFLAGS")
    debug_flags = (
        tuple(split_flags(debug_raw)) if debug_raw is not None else MSVC_DEBUG_FLAGS
    )
    return Toolchain(
        kind="msvc",
        name="msvc-x64",
        compiler=compiler,
        env=env,
        release_flags=release_flags,
        compdb_flags=compdb_flags,
        debug_flags=debug_flags,
        exe_suffix=".exe",
        env_source=source,
    )


_TOOLCHAIN_CACHE: dict[tuple[object, ...], Toolchain] = {}
_TOOLCHAIN_LOCK = threading.Lock()
_PLATFORM_OBJECT_LOCK = threading.Lock()


def _toolchain_cache_key(compiler_override: str | None) -> tuple[object, ...]:
    keys = (
        "LC_TOOLCHAIN",
        "CXX",
        "LC_CXXFLAGS",
        "LC_DEBUG_CXXFLAGS",
        "LC_VCVARS",
        "PATH",
        "INCLUDE",
        "LIB",
    )
    return (
        IS_WINDOWS,
        compiler_override,
        *(tuple(sorted((key, os.environ.get(key, "")) for key in keys))),
    )


def resolve_toolchain(
    compiler_override: str | None = None, *, refresh: bool = False
) -> Toolchain:
    """发现并返回当前工具链；同一进程内按环境缓存，避免重复执行 vcvars。"""
    key = _toolchain_cache_key(compiler_override)
    with _TOOLCHAIN_LOCK:
        if not refresh and key in _TOOLCHAIN_CACHE:
            return _TOOLCHAIN_CACHE[key]
        kind = detect_toolchain_kind(compiler_override)
        if IS_WINDOWS and kind != "msvc":
            raise ToolchainError(
                "Windows 平台目前仅支持 MSVC x64 工具链。\n"
                "请删除 CXX 和 LC_TOOLCHAIN 中的非 MSVC 设置（CXX 可指向 x64 的 cl.exe），"
                "然后重新运行。"
            )
        if kind == "msvc":
            toolchain = _resolve_msvc(compiler_override)
        else:
            toolchain = _resolve_gcc(compiler_override)
        _TOOLCHAIN_CACHE[key] = toolchain
        return toolchain


def clear_toolchain_cache() -> None:
    with _TOOLCHAIN_LOCK:
        _TOOLCHAIN_CACHE.clear()


def _file_is_current(target: Path, inputs: Iterable[Path], stamp: Path | None, signature: str) -> bool:
    if not target.exists():
        return False
    try:
        newest = max(path.stat().st_mtime for path in inputs if path.exists())
        if target.stat().st_mtime < newest:
            return False
        if stamp is not None:
            if not stamp.exists() or stamp.read_text(encoding="utf-8") != signature:
                return False
    except OSError:
        return False
    return True


def platform_object_is_current(
    toolchain: Toolchain, root: Path, *, debug: bool = False
) -> bool:
    if not toolchain.is_msvc:
        return True
    obj = toolchain.platform_object_path(root, debug=debug)
    support = root / "include" / "lc_platform_win.cpp"
    header = root / "include" / "lc.hpp"
    return _file_is_current(
        obj,
        (support, header),
        obj.parent / "build.stamp",
        toolchain.artifact_signature(root, debug=debug),
    )


def ensure_platform_object(
    toolchain: Toolchain, root: Path = ROOT, *, debug: bool = False
) -> Path | None:
    """确保 MSVC 所需的平台支持目标文件存在且是最新构建。"""
    if not toolchain.is_msvc:
        return None
    support = root / "include" / "lc_platform_win.cpp"
    if not support.is_file():
        raise ToolchainError(f"找不到 Windows 平台支持文件: {support}")
    obj = toolchain.platform_object_path(root, debug=debug)
    signature = toolchain.artifact_signature(root, debug=debug)
    obj.parent.mkdir(parents=True, exist_ok=True)
    with _PLATFORM_OBJECT_LOCK:
        if platform_object_is_current(toolchain, root, debug=debug):
            return obj
        with build_lock(obj.parent / "build.lock"):
            if platform_object_is_current(toolchain, root, debug=debug):
                return obj
            command = toolchain.platform_object_command(support, obj, debug=debug)
            try:
                proc = subprocess.run(
                    command,
                    cwd=str(root),
                    env=dict(toolchain.env) if toolchain.env is not None else None,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    timeout=180,
                )
            except subprocess.TimeoutExpired as exc:
                raise ToolchainError("编译 Windows 平台支持文件超时（>180 秒）。") from exc
            except OSError as exc:
                raise ToolchainError(f"无法启动 MSVC: {exc}") from exc
            output = decode_output(proc.stdout or b"")
            if proc.returncode != 0 or not obj.exists():
                raise ToolchainError(
                    "Windows 平台支持文件编译失败:\n"
                    f"{output}编译命令: {format_command(command)}"
                )
            stamp = obj.parent / "build.stamp"
            try:
                stamp.write_text(signature, encoding="utf-8")
            except OSError:
                pass
    return obj


def debug_compile_paths(
    root: Path, relative_dir: Path, *, kind: str | None = None
) -> Path:
    """根据工具链类型返回 F5 调试可执行文件路径（不触发编译器发现）。"""
    chosen = kind or detect_toolchain_kind()
    if chosen == "msvc":
        return root / "build" / "msvc-x64" / "debug" / relative_dir / "solution.exe"
    suffix = ".exe" if IS_WINDOWS else ""
    return root / "build" / "debug" / relative_dir / ("solution" + suffix)


def find_clangd(toolchain: Toolchain | None = None) -> str | None:
    """查找 PATH 或 Visual Studio LLVM 组件里的 clangd。"""
    found = shutil.which("clangd") or shutil.which("clangd.exe")
    if found:
        return found
    if toolchain is not None and toolchain.is_msvc and toolchain.env is not None:
        search_path = _env_get(toolchain.env, "PATH")
        found = shutil.which("clangd.exe", path=search_path) or shutil.which(
            "clangd", path=search_path
        )
        if found:
            return found
        llvm_dir = _env_get(toolchain.env, "llvmX64").strip()
        if llvm_dir:
            candidate = Path(llvm_dir) / "clangd.exe"
            if candidate.is_file():
                return str(candidate)
    return None


if __name__ == "__main__":
    # 手动诊断辅助：python scripts/toolchain.py
    configure_utf8_stdio()
    try:
        _tc = resolve_toolchain()
    except ToolchainError as _exc:
        print(f"错误: {_exc}", file=sys.stderr)
        raise SystemExit(1)
    print(f"工具链: {_tc.kind} ({_tc.name})")
    print(f"编译器: {_tc.compiler}")
    print(f"环境: {_tc.env_source or '继承当前环境'}")
    print("发布参数: " + " ".join(_tc.release_flags))
    print("调试参数: " + " ".join(_tc.debug_flags))
