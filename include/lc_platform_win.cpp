// lc_platform_win.cpp - Windows 平台支持（MSVC 专用实现）
//
// 把 <windows.h> 与相关平台头文件隔离在这个翻译单元中，避免其宏污染
// lc.hpp 以及每道题的 Solution 代码。该文件不包含 lc.hpp，也不定义 main；
// 由构建脚本用 MSVC 编译一次，再链接进每道题与评测框架自测程序。
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <cstdio>
#include <io.h>
#include <windows.h>
#include <psapi.h>

#pragma comment(lib, "psapi.lib")

namespace lc {
namespace detail {

namespace {
// 非 0 表示当前代码页由 windows_console_begin_utf8 切换而来，结束时恢复。
UINT g_saved_console_output_cp = 0;
}  // namespace

bool windows_stdout_is_tty() {
    return ::_isatty(::_fileno(stdout)) != 0;
}

bool windows_console_begin_utf8() {
    // 只要进程附着在真实控制台（含 ConPTY 和 stdout 由调试适配器转发的场景）
    // 就切换代码页；无控制台（纯管道/重定向到服务）时 GetConsoleOutputCP 返回 0，不修改。
    const UINT previous = ::GetConsoleOutputCP();
    if (previous == 0 || previous == CP_UTF8) return false;
    if (::SetConsoleOutputCP(CP_UTF8) == 0) return false;
    g_saved_console_output_cp = previous;
    return true;
}

void windows_console_end_utf8() {
    if (g_saved_console_output_cp != 0) {
        ::SetConsoleOutputCP(g_saved_console_output_cp);
        g_saved_console_output_cp = 0;
    }
}

bool windows_enable_virtual_terminal() {
    HANDLE handle = ::GetStdHandle(STD_OUTPUT_HANDLE);
    if (handle == nullptr || handle == INVALID_HANDLE_VALUE) return false;
    DWORD mode = 0;
    if (::GetConsoleMode(handle, &mode) == 0) return false;
    if ((mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0) return true;
    return ::SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
}

bool read_windows_memory_kib(long long &peak_kib, long long &current_kib) {
    PROCESS_MEMORY_COUNTERS counters{};
    counters.cb = sizeof(counters);
    if (::GetProcessMemoryInfo(::GetCurrentProcess(), &counters, counters.cb) == 0) {
        return false;
    }
    peak_kib = static_cast<long long>(counters.PeakWorkingSetSize / 1024);
    current_kib = static_cast<long long>(counters.WorkingSetSize / 1024);
    return true;
}

}  // namespace detail
}  // namespace lc
