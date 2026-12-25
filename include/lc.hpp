// lc.hpp - LeetCode 自动评测 / 基准测试通用头文件（header-only, C++17）
//
// 设计目标：
//   * 题目文件只写 class Solution（或设计类）+ 自动生成的 main，不关心 IO 细节。
//   * 提供 ListNode / TreeNode 通用定义、LeetCode 风格构造与序列化、JSON 语义比较、
//     纯求解计时以及 TestSuite 测试壳。
//   * 仅依赖 C++17 标准库；Linux 使用 /proc、getrusage、isatty，Windows
//     使用配套的 lc_platform_win.cpp（Windows 工作集与终端检测）；不定义 main，
//     不在全局 using namespace std，不定义 Solution / Node / swap 等常见名字。
//
// 注意：
//   * 本文件所有非模板自由函数均为 inline，可在多个翻译单元中安全包含。
//   * 自定义 Node 类型请由题目文件自行定义，不要放进本头文件。
//   * 链表/树序列化假设结构无环。
#ifndef LC_HPP_INCLUDED
#define LC_HPP_INCLUDED

#include <algorithm>
#include <array>
#include <bitset>
#include <charconv>
#include <chrono>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <limits>
#include <locale>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <system_error>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#if defined(__linux__)
#include <sys/resource.h>
#endif
#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

// ---------------------------------------------------------------------------
// LeetCode 通用数据结构（全局作用域，题目文件可直接使用）
// ---------------------------------------------------------------------------
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next_) : val(x), next(next_) {}
};

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left_, TreeNode *right_) : val(x), left(left_), right(right_) {}
};

namespace lc {

// ---------------------------------------------------------------------------
// JSON 值类型（parse_json / to_json(JsonValue) 的公开载体）
// 说明：Number 的 text 为原始数字字面量；String 的 text 为解码后的字符串。
// ---------------------------------------------------------------------------
struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolean = false;
    std::string text;
    std::vector<JsonValue> array;
    std::vector<std::pair<std::string, JsonValue>> object;
};

// 比较模式：
//   Exact         - 结构完全一致；数字按数值比较（1 与 1.0 等价）；对象键顺序无关。
//   Unordered     - 仅顶层数组按多重集合忽略顺序；元素内部仍有序。
//   UnorderedDeep - 任意层数组按多重集合忽略顺序。
//   Float         - 结构同 Exact/有序，数字按绝对 + 相对容差比较。
enum class Compare { Exact, Unordered, UnorderedDeep, Float };

// ---------------------------------------------------------------------------
// to_json 前置声明（模板内部依赖同一重载集，必须先声明全部重载）
// ---------------------------------------------------------------------------
inline std::string to_json(bool value);
inline std::string to_json(char value);
inline std::string to_json(const char *value);
inline std::string to_json(const std::string &value);
inline std::string to_json(std::nullptr_t);
template <typename T,
          std::enable_if_t<std::is_integral<T>::value && !std::is_same<T, bool>::value &&
                               !std::is_same<T, char>::value,
                           int> = 0>
inline std::string to_json(T value);
template <typename T, std::enable_if_t<std::is_floating_point<T>::value, int> = 0>
inline std::string to_json(T value);
inline std::string to_json(const ListNode *head);
inline std::string to_json(const TreeNode *root);
inline std::string to_json(const std::vector<ListNode *> &values);
inline std::string to_json(const std::vector<TreeNode *> &values);
template <typename T>
inline std::string to_json(const std::vector<T> &values);
inline std::string to_json(const std::vector<bool> &values);
template <typename T>
inline std::string to_json(const std::optional<T> &value);
inline std::string to_json(const JsonValue &value);

// ---------------------------------------------------------------------------
// 内部工具
// ---------------------------------------------------------------------------
namespace detail {

inline void append_json_escaped(std::string &out, const std::string &text) {
    out.push_back('"');
    for (const char ch : text) {
        const unsigned char c = static_cast<unsigned char>(ch);
        switch (c) {
            case '"':
                out += "\\\"";
                break;
            case '\\':
                out += "\\\\";
                break;
            case '\b':
                out += "\\b";
                break;
            case '\f':
                out += "\\f";
                break;
            case '\n':
                out += "\\n";
                break;
            case '\r':
                out += "\\r";
                break;
            case '\t':
                out += "\\t";
                break;
            default:
                if (c < 0x20) {
                    static const char hex[] = "0123456789abcdef";
                    out += "\\u00";
                    out.push_back(hex[(c >> 4) & 0x0F]);
                    out.push_back(hex[c & 0x0F]);
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    out.push_back('"');
}

// 浮点序列化：15 位有效数字；-0 规范为 0；NaN/Inf 输出 null（JSON 无对应字面量）。
inline std::string format_floating(long double value) {
    if (std::isnan(value) || std::isinf(value)) return "null";
    if (value == 0.0L) return "0";
    char buffer[64];
    const auto result =
        std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::general, 15);
    if (result.ec != std::errc()) return "null";
    return std::string(buffer, result.ptr);
}

// 解析严格合法的 JSON 数字字面量到 long double。
// 常规路径用 from_chars（locale 无关）；极端上溢/下溢回退 strtold。
inline long double number_to_long_double(const std::string &raw) {
    long double value = 0.0L;
    const char *begin = raw.data();
    const char *end = begin + raw.size();
    const auto result = std::from_chars(begin, end, value, std::chars_format::general);
    if (result.ec == std::errc() && result.ptr == end) return value;
    char *parse_end = nullptr;
    const long double fallback = std::strtold(raw.c_str(), &parse_end);
    if (parse_end == raw.c_str() + raw.size()) return fallback;
    return 0.0L;
}

inline bool is_integer_literal(const std::string &raw) {
    if (raw.empty()) return false;
    size_t i = 0;
    if (raw[0] == '-') i = 1;
    if (i >= raw.size()) return false;
    for (; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') return false;
    }
    return true;
}

inline std::string normalize_integer_literal(const std::string &raw) {
    const bool negative = !raw.empty() && raw[0] == '-';
    size_t i = negative ? 1 : 0;
    while (i + 1 < raw.size() && raw[i] == '0') ++i;
    const std::string digits = raw.substr(i);
    if (digits.empty() || digits == "0") return "0";
    return negative ? ("-" + digits) : digits;
}

// 数字的精确比较规范形式：
//   整数值 -> 十进制整数串（无前导零、无 -0）；
//   非整数值 -> "f:" + 长双精度可往返表示；
// 这样 1 与 1.0、1e2 与 100 等产生相同键。
inline std::string canonical_number(const std::string &raw) {
    if (is_integer_literal(raw)) return normalize_integer_literal(raw);
    const long double value = number_to_long_double(raw);
    if (std::isnan(value)) return "f:nan";
    if (std::isinf(value)) return value < 0.0L ? "f:-inf" : "f:inf";
    if (value == 0.0L) return "0";
    if (std::trunc(value) == value) {
        char buffer[128];
        const auto result =
            std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::fixed, 0);
        if (result.ec == std::errc()) return std::string(buffer, result.ptr);
        std::ostringstream out;
        out.imbue(std::locale::classic());
        out << std::fixed << std::setprecision(0) << value;
        return out.str();
    }
    char buffer[128];
    const auto result = std::to_chars(
        buffer, buffer + sizeof(buffer), value, std::chars_format::general,
        std::numeric_limits<long double>::max_digits10);
    if (result.ec == std::errc()) return "f:" + std::string(buffer, result.ptr);
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<long double>::max_digits10) << value;
    return "f:" + out.str();
}

// JSON 递归下降解析器（严格 RFC 8259 语法；最大嵌套深度 512）。
class JsonParser {
public:
    explicit JsonParser(const std::string &text) : text_(text) {}

    bool parse(JsonValue &out) {
        skip_ws();
        if (!parse_value(out, 0)) return false;
        skip_ws();
        return pos_ == text_.size();
    }

private:
    static constexpr int kMaxDepth = 512;

    const std::string &text_;
    size_t pos_ = 0;

    static bool is_digit(char c) { return c >= '0' && c <= '9'; }

    void skip_ws() {
        while (pos_ < text_.size()) {
            const char c = text_[pos_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                ++pos_;
            } else {
                break;
            }
        }
    }

    bool consume(const char *literal) {
        const size_t len = std::strlen(literal);
        if (text_.compare(pos_, len, literal) != 0) return false;
        pos_ += len;
        return true;
    }

    bool parse_hex4(unsigned int &value) {
        if (pos_ + 4 > text_.size()) return false;
        unsigned int parsed = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = text_[pos_ + static_cast<size_t>(i)];
            unsigned int digit = 0;
            if (c >= '0' && c <= '9') {
                digit = static_cast<unsigned int>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                digit = static_cast<unsigned int>(c - 'a' + 10);
            } else if (c >= 'A' && c <= 'F') {
                digit = static_cast<unsigned int>(c - 'A' + 10);
            } else {
                return false;
            }
            parsed = (parsed << 4) | digit;
        }
        pos_ += 4;
        value = parsed;
        return true;
    }

    static void append_utf8(std::string &out, unsigned int cp) {
        if (cp <= 0x7F) {
            out.push_back(static_cast<char>(cp));
        } else if (cp <= 0x7FF) {
            out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else {
            out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    bool parse_string(std::string &out) {
        if (pos_ >= text_.size() || text_[pos_] != '"') return false;
        ++pos_;
        out.clear();
        while (pos_ < text_.size()) {
            const unsigned char c = static_cast<unsigned char>(text_[pos_++]);
            if (c == '"') return true;
            if (c == '\\') {
                if (pos_ >= text_.size()) return false;
                const char escaped = text_[pos_++];
                switch (escaped) {
                    case '"':
                        out.push_back('"');
                        break;
                    case '\\':
                        out.push_back('\\');
                        break;
                    case '/':
                        out.push_back('/');
                        break;
                    case 'b':
                        out.push_back('\b');
                        break;
                    case 'f':
                        out.push_back('\f');
                        break;
                    case 'n':
                        out.push_back('\n');
                        break;
                    case 'r':
                        out.push_back('\r');
                        break;
                    case 't':
                        out.push_back('\t');
                        break;
                    case 'u': {
                        unsigned int cp = 0;
                        if (!parse_hex4(cp)) return false;
                        if (cp >= 0xD800 && cp <= 0xDBFF) {
                            if (pos_ + 1 >= text_.size() || text_[pos_] != '\\' ||
                                text_[pos_ + 1] != 'u') {
                                return false;
                            }
                            pos_ += 2;
                            unsigned int low = 0;
                            if (!parse_hex4(low) || low < 0xDC00 || low > 0xDFFF) return false;
                            cp = 0x10000u + ((cp - 0xD800u) << 10) + (low - 0xDC00u);
                        } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                            return false;
                        }
                        append_utf8(out, cp);
                        break;
                    }
                    default:
                        return false;
                }
            } else if (c < 0x20) {
                return false;  // JSON 字符串中不允许未转义控制字符
            } else {
                out.push_back(static_cast<char>(c));
            }
        }
        return false;  // 未闭合
    }

    bool parse_number(JsonValue &out) {
        const size_t start = pos_;
        if (pos_ < text_.size() && text_[pos_] == '-') ++pos_;
        if (pos_ >= text_.size()) return false;
        if (text_[pos_] == '0') {
            ++pos_;
        } else if (text_[pos_] >= '1' && text_[pos_] <= '9') {
            while (pos_ < text_.size() && is_digit(text_[pos_])) ++pos_;
        } else {
            return false;
        }
        if (pos_ < text_.size() && text_[pos_] == '.') {
            ++pos_;
            if (pos_ >= text_.size() || !is_digit(text_[pos_])) return false;
            while (pos_ < text_.size() && is_digit(text_[pos_])) ++pos_;
        }
        if (pos_ < text_.size() && (text_[pos_] == 'e' || text_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < text_.size() && (text_[pos_] == '+' || text_[pos_] == '-')) ++pos_;
            if (pos_ >= text_.size() || !is_digit(text_[pos_])) return false;
            while (pos_ < text_.size() && is_digit(text_[pos_])) ++pos_;
        }
        out = JsonValue();
        out.type = JsonValue::Type::Number;
        out.text = text_.substr(start, pos_ - start);
        return true;
    }

    bool parse_array(JsonValue &out, int depth) {
        ++pos_;  // '['
        out = JsonValue();
        out.type = JsonValue::Type::Array;
        skip_ws();
        if (pos_ < text_.size() && text_[pos_] == ']') {
            ++pos_;
            return true;
        }
        while (true) {
            skip_ws();
            JsonValue item;
            if (!parse_value(item, depth + 1)) return false;
            out.array.push_back(std::move(item));
            skip_ws();
            if (pos_ >= text_.size()) return false;
            if (text_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (text_[pos_] == ']') {
                ++pos_;
                return true;
            }
            return false;
        }
    }

    bool parse_object(JsonValue &out, int depth) {
        ++pos_;  // '{'
        out = JsonValue();
        out.type = JsonValue::Type::Object;
        skip_ws();
        if (pos_ < text_.size() && text_[pos_] == '}') {
            ++pos_;
            return true;
        }
        while (true) {
            skip_ws();
            std::string key;
            if (!parse_string(key)) return false;
            skip_ws();
            if (pos_ >= text_.size() || text_[pos_] != ':') return false;
            ++pos_;
            skip_ws();
            JsonValue value;
            if (!parse_value(value, depth + 1)) return false;
            out.object.emplace_back(std::move(key), std::move(value));
            skip_ws();
            if (pos_ >= text_.size()) return false;
            if (text_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (text_[pos_] == '}') {
                ++pos_;
                return true;
            }
            return false;
        }
    }

    bool parse_value(JsonValue &out, int depth) {
        if (depth > kMaxDepth) return false;
        if (pos_ >= text_.size()) return false;
        const char c = text_[pos_];
        if (c == 'n') {
            if (!consume("null")) return false;
            out = JsonValue();
            return true;
        }
        if (c == 't') {
            if (!consume("true")) return false;
            out = JsonValue();
            out.type = JsonValue::Type::Bool;
            out.boolean = true;
            return true;
        }
        if (c == 'f') {
            if (!consume("false")) return false;
            out = JsonValue();
            out.type = JsonValue::Type::Bool;
            out.boolean = false;
            return true;
        }
        if (c == '"') {
            out = JsonValue();
            out.type = JsonValue::Type::String;
            return parse_string(out.text);
        }
        if (c == '[') return parse_array(out, depth);
        if (c == '{') return parse_object(out, depth);
        if (c == '-' || is_digit(c)) return parse_number(out);
        return false;
    }
};

// 精确语义规范化串：字符串带长度前缀，数字规范化，对象键排序。
// unordered_deep 为 true 时每一层数组也排序；否则仅对象排序，数组保持顺序。
inline void append_canonical(const JsonValue &value, std::string &out, bool unordered_deep) {
    switch (value.type) {
        case JsonValue::Type::Null:
            out.push_back('z');
            return;
        case JsonValue::Type::Bool:
            out.push_back(value.boolean ? 't' : 'f');
            return;
        case JsonValue::Type::Number:
            out += "n:";
            out += canonical_number(value.text);
            return;
        case JsonValue::Type::String:
            out.push_back('s');
            out += std::to_string(value.text.size());
            out.push_back(':');
            out += value.text;
            return;
        case JsonValue::Type::Array: {
            if (unordered_deep) {
                std::vector<std::string> items;
                items.reserve(value.array.size());
                for (const auto &item : value.array) {
                    std::string key;
                    append_canonical(item, key, true);
                    items.push_back(std::move(key));
                }
                std::sort(items.begin(), items.end());
                out += "a{";
                for (size_t i = 0; i < items.size(); ++i) {
                    if (i != 0) out.push_back(',');
                    out += items[i];
                }
                out.push_back('}');
            } else {
                out += "a[";
                for (size_t i = 0; i < value.array.size(); ++i) {
                    if (i != 0) out.push_back(',');
                    append_canonical(value.array[i], out, false);
                }
                out.push_back(']');
            }
            return;
        }
        case JsonValue::Type::Object: {
            std::vector<std::string> entries;
            entries.reserve(value.object.size());
            for (const auto &kv : value.object) {
                std::string entry = "k";
                entry += std::to_string(kv.first.size());
                entry.push_back(':');
                entry += kv.first;
                entry.push_back('=');
                append_canonical(kv.second, entry, unordered_deep);
                entries.push_back(std::move(entry));
            }
            std::sort(entries.begin(), entries.end());
            out += "o{";
            for (size_t i = 0; i < entries.size(); ++i) {
                if (i != 0) out.push_back(',');
                out += entries[i];
            }
            out.push_back('}');
            return;
        }
    }
}

inline bool exact_values_equal(const JsonValue &left, const JsonValue &right) {
    std::string left_key;
    std::string right_key;
    append_canonical(left, left_key, false);
    append_canonical(right, right_key, false);
    return left_key == right_key;
}

inline bool unordered_top_values_equal(const JsonValue &left, const JsonValue &right) {
    if (left.type == JsonValue::Type::Array && right.type == JsonValue::Type::Array) {
        if (left.array.size() != right.array.size()) return false;
        std::vector<std::string> left_keys;
        std::vector<std::string> right_keys;
        left_keys.reserve(left.array.size());
        right_keys.reserve(right.array.size());
        for (const auto &item : left.array) {
            std::string key;
            append_canonical(item, key, false);
            left_keys.push_back(std::move(key));
        }
        for (const auto &item : right.array) {
            std::string key;
            append_canonical(item, key, false);
            right_keys.push_back(std::move(key));
        }
        std::sort(left_keys.begin(), left_keys.end());
        std::sort(right_keys.begin(), right_keys.end());
        return left_keys == right_keys;
    }
    return exact_values_equal(left, right);
}

inline bool unordered_deep_values_equal(const JsonValue &left, const JsonValue &right) {
    std::string left_key;
    std::string right_key;
    append_canonical(left, left_key, true);
    append_canonical(right, right_key, true);
    return left_key == right_key;
}

inline bool float_values_equal(const JsonValue &left, const JsonValue &right, long double tol) {
    if (left.type != right.type) return false;
    switch (left.type) {
        case JsonValue::Type::Null:
            return true;
        case JsonValue::Type::Bool:
            return left.boolean == right.boolean;
        case JsonValue::Type::Number: {
            const long double x = number_to_long_double(left.text);
            const long double y = number_to_long_double(right.text);
            if (std::isnan(x) || std::isnan(y)) return false;
            if (std::isinf(x) || std::isinf(y)) return x == y;
            const long double scale = std::fmax(std::fabs(x), std::fabs(y));
            return std::fabs(x - y) <= tol + tol * scale;
        }
        case JsonValue::Type::String:
            return left.text == right.text;
        case JsonValue::Type::Array: {
            if (left.array.size() != right.array.size()) return false;
            for (size_t i = 0; i < left.array.size(); ++i) {
                if (!float_values_equal(left.array[i], right.array[i], tol)) return false;
            }
            return true;
        }
        case JsonValue::Type::Object: {
            if (left.object.size() != right.object.size()) return false;
            std::vector<unsigned char> used(right.object.size(), 0);
            for (const auto &entry : left.object) {
                bool found = false;
                for (size_t j = 0; j < right.object.size(); ++j) {
                    if (used[j] != 0 || right.object[j].first != entry.first) continue;
                    if (float_values_equal(entry.second, right.object[j].second, tol)) {
                        used[j] = 1;
                        found = true;
                        break;
                    }
                }
                if (!found) return false;
            }
            return true;
        }
    }
    return false;
}

// 进程内存快照（单位 KiB）；不可用时为 -1。
// Linux 读取 /proc/self/status 的 VmHWM / VmRSS 并用 getrusage 兜底；
// Windows 读取进程工作集（Working Set）与峰值工作集。
struct MemorySnapshot {
    long long peak_rss_kib = -1;
    long long current_rss_kib = -1;
};

#if defined(_WIN32)
// 定义在 include/lc_platform_win.cpp；不在此处包含 <windows.h>，避免宏污染题解。
bool windows_stdout_is_tty();
bool windows_enable_virtual_terminal();
bool read_windows_memory_kib(long long &peak_kib, long long &current_kib);
bool windows_console_begin_utf8();
void windows_console_end_utf8();
#endif

// TestSuite::run 期间在 Windows 真实控制台中临时使用 UTF-8 代码页，
// 使 /utf-8 编译出的中文输出在 F5 调试终端、VS Code 集成终端和独立 exe 中正常显示。
// 没有控制台（例如纯管道/CI 捕获）时不切换；退出作用域（包括异常路径）自动恢复原代码页。
class ScopedWindowsConsoleUtf8 {
public:
    ScopedWindowsConsoleUtf8() {
#if defined(_WIN32)
        active_ = windows_console_begin_utf8();
#endif
    }

    ~ScopedWindowsConsoleUtf8() {
#if defined(_WIN32)
        if (active_) windows_console_end_utf8();
#endif
    }

    ScopedWindowsConsoleUtf8(const ScopedWindowsConsoleUtf8 &) = delete;
    ScopedWindowsConsoleUtf8 &operator=(const ScopedWindowsConsoleUtf8 &) = delete;

private:
#if defined(_WIN32)
    bool active_ = false;
#endif
};

inline long long parse_status_kib(const std::string &line) {
    const size_t colon = line.find(':');
    if (colon == std::string::npos) return -1;
    size_t i = colon + 1;
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) ++i;
    long long value = 0;
    bool any = false;
    while (i < line.size() && line[i] >= '0' && line[i] <= '9') {
        if (value > (std::numeric_limits<long long>::max() - 9) / 10) break;
        value = value * 10 + (line[i] - '0');
        any = true;
        ++i;
    }
    return any ? value : -1;
}

inline MemorySnapshot read_memory_snapshot() {
    MemorySnapshot snapshot;
#if defined(__linux__)
    {
        std::ifstream input("/proc/self/status");
        std::string line;
        while (std::getline(input, line)) {
            if (line.compare(0, 6, "VmHWM:") == 0) {
                snapshot.peak_rss_kib = parse_status_kib(line);
            } else if (line.compare(0, 6, "VmRSS:") == 0) {
                snapshot.current_rss_kib = parse_status_kib(line);
            }
        }
    }
    if (snapshot.peak_rss_kib < 0 || snapshot.current_rss_kib < 0) {
        struct rusage usage {};
        if (getrusage(RUSAGE_SELF, &usage) == 0) {
            // Linux 上 ru_maxrss 单位为 KiB。
            const long long max_rss_kib = static_cast<long long>(usage.ru_maxrss);
            if (snapshot.peak_rss_kib < 0) snapshot.peak_rss_kib = max_rss_kib;
            if (snapshot.current_rss_kib < 0) snapshot.current_rss_kib = max_rss_kib;
        }
    }
#elif defined(_WIN32)
    long long peak_kib = -1;
    long long current_kib = -1;
    if (read_windows_memory_kib(peak_kib, current_kib)) {
        snapshot.peak_rss_kib = peak_kib;
        snapshot.current_rss_kib = current_kib;
    }
#endif
    return snapshot;
}

// 仅在 stdout 为 tty 且未设置 LC_NO_COLOR / NO_COLOR 时启用 ANSI 颜色。
inline bool colors_enabled() {
    const char *lc_no_color = std::getenv("LC_NO_COLOR");
    if (lc_no_color != nullptr && lc_no_color[0] != '\0' && std::strcmp(lc_no_color, "0") != 0) {
        return false;
    }
    const char *no_color = std::getenv("NO_COLOR");
    if (no_color != nullptr && no_color[0] != '\0') return false;
#if defined(_WIN32)
    if (!windows_stdout_is_tty()) return false;
    return windows_enable_virtual_terminal();
#elif defined(__unix__) || defined(__APPLE__)
    if (::isatty(STDOUT_FILENO) == 0) return false;
    return true;
#else
    return false;
#endif
}

inline std::string colorize(const std::string &text, const char *ansi_code) {
    if (!colors_enabled()) return text;
    return std::string(ansi_code) + text + "\x1b[0m";
}

inline std::string format_ms(long double nanoseconds, int decimals = 3) {
    const long double milliseconds = nanoseconds / 1000000.0L;
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::fixed << std::setprecision(decimals) << milliseconds;
    return out.str();
}

inline std::string preview_text(const std::string &text, size_t limit = 500) {
    if (text.size() <= limit) return text;
    size_t cut = limit;
    while (cut > 0 && cut < text.size()) {
        const unsigned char c = static_cast<unsigned char>(text[cut]);
        if ((c & 0xC0) == 0x80) {
            --cut;
        } else {
            break;
        }
    }
    if (cut == 0) cut = limit;
    return text.substr(0, cut) + "...（已截断，原长 " + std::to_string(text.size()) + " 字节）";
}

inline const char *compare_mode_name(Compare mode) {
    switch (mode) {
        case Compare::Exact:
            return "Exact";
        case Compare::Unordered:
            return "Unordered";
        case Compare::UnorderedDeep:
            return "UnorderedDeep";
        case Compare::Float:
            return "Float";
    }
    return "Exact";
}

// 调用 f() 并捕获所有异常，失败时把中文描述写入 error_text。
template <typename F>
inline bool invoke_capture(F &&f, std::string &error_text) {
    try {
        std::forward<F>(f)();
        return true;
    } catch (const std::exception &e) {
        const char *what = e.what();
        error_text = std::string("std::exception: ") + (what != nullptr ? what : "");
    } catch (const std::string &e) {
        error_text = "字符串异常: " + e;
    } catch (const char *e) {
        error_text = std::string("字符串异常: ") + (e != nullptr ? e : "");
    } catch (...) {
        error_text = "未知异常";
    }
    return false;
}

}  // namespace detail

// ---------------------------------------------------------------------------
// LeetCode 风格数据构造 / 释放
// ---------------------------------------------------------------------------
inline ListNode *make_list(std::initializer_list<int> values) {
    ListNode dummy;
    ListNode *tail = &dummy;
    for (const int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

// LeetCode 层序数组：nullopt 表示空位，尾部空位可省略/忽略。
inline TreeNode *make_tree(std::initializer_list<std::optional<int>> values) {
    auto it = values.begin();
    if (it == values.end() || !it->has_value()) return nullptr;
    TreeNode *root = new TreeNode(it->value());
    ++it;
    std::queue<TreeNode *> pending;
    pending.push(root);
    while (it != values.end() && !pending.empty()) {
        TreeNode *node = pending.front();
        pending.pop();
        if (it != values.end()) {
            if (it->has_value()) {
                node->left = new TreeNode(it->value());
                pending.push(node->left);
            }
            ++it;
        }
        if (it != values.end()) {
            if (it->has_value()) {
                node->right = new TreeNode(it->value());
                pending.push(node->right);
            }
            ++it;
        }
    }
    return root;
}

inline void free_list(ListNode *head) {
    while (head != nullptr) {
        ListNode *next = head->next;
        delete head;
        head = next;
    }
}

inline void free_tree(TreeNode *root) {
    if (root == nullptr) return;
    std::vector<TreeNode *> stack;
    stack.push_back(root);
    while (!stack.empty()) {
        TreeNode *node = stack.back();
        stack.pop_back();
        if (node->left != nullptr) stack.push_back(node->left);
        if (node->right != nullptr) stack.push_back(node->right);
        delete node;
    }
}

// ---------------------------------------------------------------------------
// to_json 定义
// ---------------------------------------------------------------------------
inline std::string to_json(bool value) { return value ? "true" : "false"; }

inline std::string to_json(std::nullptr_t) { return "null"; }

inline std::string to_json(char value) {
    std::string out;
    detail::append_json_escaped(out, std::string(1, value));
    return out;
}

inline std::string to_json(const char *value) {
    if (value == nullptr) return "null";
    std::string out;
    detail::append_json_escaped(out, std::string(value));
    return out;
}

inline std::string to_json(const std::string &value) {
    std::string out;
    detail::append_json_escaped(out, value);
    return out;
}

template <typename T,
          std::enable_if_t<std::is_integral<T>::value && !std::is_same<T, bool>::value &&
                               !std::is_same<T, char>::value,
                           int>>
inline std::string to_json(T value) {
    if constexpr (std::is_signed<T>::value) {
        return std::to_string(static_cast<long long>(value));
    } else {
        return std::to_string(static_cast<unsigned long long>(value));
    }
}

template <typename T, std::enable_if_t<std::is_floating_point<T>::value, int>>
inline std::string to_json(T value) {
    return detail::format_floating(static_cast<long double>(value));
}

inline std::string to_json(const ListNode *head) {
    std::string out = "[";
    bool first = true;
    for (const ListNode *node = head; node != nullptr; node = node->next) {
        if (!first) out.push_back(',');
        first = false;
        out += to_json(node->val);
    }
    out.push_back(']');
    return out;
}

// 层序序列化：内部空位输出 null，尾部 null 裁剪，空树输出 []。
inline std::string to_json(const TreeNode *root) {
    if (root == nullptr) return "[]";
    std::vector<std::string> tokens;
    std::queue<const TreeNode *> pending;
    pending.push(root);
    while (!pending.empty()) {
        const TreeNode *node = pending.front();
        pending.pop();
        if (node == nullptr) {
            tokens.emplace_back("null");
            continue;
        }
        tokens.push_back(to_json(node->val));
        pending.push(node->left);
        pending.push(node->right);
    }
    while (!tokens.empty() && tokens.back() == "null") tokens.pop_back();
    std::string out = "[";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i != 0) out.push_back(',');
        out += tokens[i];
    }
    out.push_back(']');
    return out;
}

// 题目 23 等：链表数组 -> [[1,2],[3,4]]；空数组 -> []。
inline std::string to_json(const std::vector<ListNode *> &values) {
    std::string out = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i != 0) out.push_back(',');
        out += to_json(static_cast<const ListNode *>(values[i]));
    }
    out.push_back(']');
    return out;
}

// 题目 95 等：树数组 -> [[1,null,2],...]；空数组 -> []。
inline std::string to_json(const std::vector<TreeNode *> &values) {
    std::string out = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i != 0) out.push_back(',');
        out += to_json(static_cast<const TreeNode *>(values[i]));
    }
    out.push_back(']');
    return out;
}

template <typename T>
inline std::string to_json(const std::vector<T> &values) {
    std::string out = "[";
    bool first = true;
    for (const T &item : values) {
        if (!first) out.push_back(',');
        first = false;
        out += to_json(item);
    }
    out.push_back(']');
    return out;
}

inline std::string to_json(const std::vector<bool> &values) {
    std::string out = "[";
    bool first = true;
    for (const bool item : values) {
        if (!first) out.push_back(',');
        first = false;
        out += item ? "true" : "false";
    }
    out.push_back(']');
    return out;
}

template <typename T>
inline std::string to_json(const std::optional<T> &value) {
    if (!value.has_value()) return "null";
    return to_json(*value);
}

inline std::string to_json(const JsonValue &value) {
    switch (value.type) {
        case JsonValue::Type::Null:
            return "null";
        case JsonValue::Type::Bool:
            return value.boolean ? "true" : "false";
        case JsonValue::Type::Number:
            return value.text;
        case JsonValue::Type::String: {
            std::string out;
            detail::append_json_escaped(out, value.text);
            return out;
        }
        case JsonValue::Type::Array: {
            std::string out = "[";
            for (size_t i = 0; i < value.array.size(); ++i) {
                if (i != 0) out.push_back(',');
                out += to_json(value.array[i]);
            }
            out.push_back(']');
            return out;
        }
        case JsonValue::Type::Object: {
            std::string out = "{";
            for (size_t i = 0; i < value.object.size(); ++i) {
                if (i != 0) out.push_back(',');
                detail::append_json_escaped(out, value.object[i].first);
                out.push_back(':');
                out += to_json(value.object[i].second);
            }
            out.push_back('}');
            return out;
        }
    }
    return "null";
}

// ---------------------------------------------------------------------------
// JSON 解析与比较
// ---------------------------------------------------------------------------
inline bool parse_json(const std::string &text, JsonValue &out) {
    detail::JsonParser parser(text);
    JsonValue parsed;
    if (!parser.parse(parsed)) return false;
    out = std::move(parsed);
    return true;
}

inline bool is_valid_json(const std::string &text) {
    JsonValue parsed;
    return parse_json(text, parsed);
}

// 直接比较两个已解析的 JSON 值。tol 仅在 Compare::Float 下生效。
inline bool json_values_equal(const JsonValue &actual, const JsonValue &expected,
                              Compare mode = Compare::Exact, double tol = 1e-5) {
    switch (mode) {
        case Compare::Exact:
            return detail::exact_values_equal(actual, expected);
        case Compare::Unordered:
            return detail::unordered_top_values_equal(actual, expected);
        case Compare::UnorderedDeep:
            return detail::unordered_deep_values_equal(actual, expected);
        case Compare::Float: {
            const long double safe_tol = tol > 0.0 ? static_cast<long double>(tol) : 0.0L;
            return detail::float_values_equal(actual, expected, safe_tol);
        }
    }
    return false;
}

// 语义比较入口：解析失败（含空期望、非 JSON 输出）一律返回 false，不抛异常、不打印。
inline bool json_equal(const std::string &actual, const std::string &expected,
                       Compare mode = Compare::Exact, double tol = 1e-5) {
    JsonValue actual_value;
    JsonValue expected_value;
    if (!parse_json(actual, actual_value)) return false;
    if (!parse_json(expected, expected_value)) return false;
    return json_values_equal(actual_value, expected_value, mode, tol);
}

inline bool unordered_equal(const std::string &actual, const std::string &expected) {
    return json_equal(actual, expected, Compare::Unordered);
}

inline bool unordered_deep_equal(const std::string &actual, const std::string &expected) {
    return json_equal(actual, expected, Compare::UnorderedDeep);
}

inline bool float_equal(const std::string &actual, const std::string &expected,
                        double tol = 1e-5) {
    return json_equal(actual, expected, Compare::Float, tol);
}

// ---------------------------------------------------------------------------
// 计时 API：lc::timed(callable)
//   * 返回 callable 的返回值（含 void）。
//   * 使用 steady_clock 记录纳秒耗时，存放在线程局部存储中。
//   * 嵌套调用时仅最外层记录总耗时；内层不会覆盖。
//   * callable 抛异常时通过 RAII 恢复嵌套深度并记录已耗时，异常继续向外传播。
//   * 通过 last_timed_ns() 读取最近一次最外层 timed 的耗时；无记录时为 -1。
//   * 未使用 timed 时，TestSuite 以整段测试 lambda 的 wall time 作为求解时间。
// ---------------------------------------------------------------------------
namespace detail {
inline thread_local long long t_last_timed_ns = -1;
inline thread_local int t_timed_depth = 0;
}  // namespace detail

inline long long last_timed_ns() { return detail::t_last_timed_ns; }
inline void reset_timing() { detail::t_last_timed_ns = -1; }

template <typename F>
inline auto timed(F &&f) -> decltype(std::forward<F>(f)()) {
    struct TimerGuard {
        bool outermost;
        std::chrono::steady_clock::time_point started;

        TimerGuard(bool is_outermost, std::chrono::steady_clock::time_point start)
            : outermost(is_outermost), started(start) {}

        ~TimerGuard() {
            detail::t_timed_depth -= 1;
            if (outermost) {
                const auto finished = std::chrono::steady_clock::now();
                detail::t_last_timed_ns =
                    std::chrono::duration_cast<std::chrono::nanoseconds>(finished - started).count();
            }
        }
    };

    const bool outermost = (detail::t_timed_depth == 0);
    const auto started = outermost ? std::chrono::steady_clock::now()
                                   : std::chrono::steady_clock::time_point {};
    detail::t_timed_depth += 1;
    TimerGuard guard(outermost, started);
    (void)guard;
    return std::forward<F>(f)();
}

// ---------------------------------------------------------------------------
// TestSuite：生成器 main 使用的测试壳
// ---------------------------------------------------------------------------
class TestSuite {
public:
    explicit TestSuite(std::string title) : title_(std::move(title)) {}

    // 普通样例：name 输入说明，input 仅用于展示，expected 为期望 JSON 文本。
    // compare 默认 Exact；Unordered / UnorderedDeep / Float 按枚举语义比较。
    void add(std::string name, std::string input, std::string expected,
             std::function<std::string()> fn, Compare compare = Compare::Exact) {
        Case item;
        item.name = std::move(name);
        item.input = std::move(input);
        item.expected = std::move(expected);
        item.fn = std::move(fn);
        item.compare = compare;
        item.manual = false;
        cases_.push_back(std::move(item));
    }

    // 自定义判题：checker(actual, expected) 返回 true 表示通过。
    void add_custom(std::string name, std::string input, std::string expected,
                    std::function<std::string()> fn,
                    std::function<bool(const std::string &, const std::string &)> checker) {
        Case item;
        item.name = std::move(name);
        item.input = std::move(input);
        item.expected = std::move(expected);
        item.fn = std::move(fn);
        item.checker = std::move(checker);
        item.compare = Compare::Exact;
        item.manual = false;
        cases_.push_back(std::move(item));
    }

    // 手动核对：普通模式只运行并打印实际输出，标注“手动核对”，不计入失败；
    // 基准模式同样纳入计时。若测试 lambda 抛异常仍按 ERROR 处理。
    void add_manual(std::string name, std::string input, std::function<std::string()> fn) {
        Case item;
        item.name = std::move(name);
        item.input = std::move(input);
        item.fn = std::move(fn);
        item.compare = Compare::Exact;
        item.manual = true;
        cases_.push_back(std::move(item));
    }

    int run(int argc, char **argv) {
        const detail::ScopedWindowsConsoleUtf8 console_utf8_guard;
        for (int i = 1; i < argc; ++i) {
            const char *raw = (argv != nullptr) ? argv[i] : nullptr;
            const std::string argument = (raw != nullptr) ? raw : "";
            if (argument == "-h" || argument == "--help") {
                print_help();
                return 0;
            }
        }

        Options options;
        std::string error;
        if (!parse_options(argc, argv, options, error)) {
            std::cerr << "错误: " << error << "\n";
            print_usage(std::cerr);
            return 2;
        }

        std::vector<size_t> selected;
        if (options.case_no > 0) {
            if (options.case_no > static_cast<long long>(cases_.size())) {
                std::cerr << "错误: --case " << options.case_no << " 超出范围（共 "
                          << cases_.size() << " 个样例）\n";
                return 2;
            }
            selected.push_back(static_cast<size_t>(options.case_no - 1));
        } else {
            selected.reserve(cases_.size());
            for (size_t i = 0; i < cases_.size(); ++i) selected.push_back(i);
        }

        if (options.bench) return run_benchmark(selected, options);
        return run_correctness(selected);
    }

    // 便捷重载：等价于 run(0, nullptr)。
    int run() { return run(0, nullptr); }

private:
    static constexpr long long kMaxCount = 1000000LL;

    struct Case {
        std::string name;
        std::string input;
        std::string expected;
        std::function<std::string()> fn;
        std::function<bool(const std::string &, const std::string &)> checker;
        Compare compare = Compare::Exact;
        bool manual = false;
    };

    struct Options {
        bool bench = false;
        long long bench_n = 100;
        bool warmup_set = false;
        long long warmup = 0;
        long long case_no = 0;  // 0 表示全部样例
    };

    struct BenchResult {
        size_t case_index = 0;
        bool manual = false;
        bool errored = false;
        std::string error_phase;
        long long error_iteration = 0;
        std::string error_text;
        std::vector<long long> samples;
        size_t timed_samples = 0;
    };

    std::string display_title() const {
        return title_.empty() ? std::string("测试") : title_;
    }

    static bool parse_count(const std::string &text, long long minimum, long long maximum,
                            long long &value) {
        if (text.empty()) return false;
        long long parsed = 0;
        for (const char c : text) {
            if (c < '0' || c > '9') return false;
            const long long digit = c - '0';
            if (parsed > (maximum - digit) / 10) return false;
            parsed = parsed * 10 + digit;
        }
        if (parsed < minimum || parsed > maximum) return false;
        value = parsed;
        return true;
    }

    static void print_help() {
        std::cout << "用法: <测试程序> [选项]\n\n"
                  << "选项:\n"
                  << "  --case N       只运行第 N 个样例（从 1 开始，范围 1.." << kMaxCount << "）\n"
                  << "  --bench[=N]    基准模式：每例运行 N 次，默认 100（范围 1.." << kMaxCount
                  << "）；也可写作 --bench N\n"
                  << "  --warmup=M     基准模式预热次数，默认 min(10, max(1, N/10))（范围 0.."
                  << kMaxCount << "）；也可写作 --warmup M\n"
                  << "  -h, --help     显示本帮助\n\n"
                  << "说明:\n"
                  << "  默认模式逐例校验输出：全部通过退出码 0，否则 1；异常打印 ERROR。\n"
                  << "  手动核对样例只打印实际输出，不计入失败。\n"
                  << "  基准模式跳过正确性比较，仅报告耗时与内存；退出码 0（所有样例均异常时为 1）。\n"
                  << "  基准模式优先使用 lc::timed 记录的求解时间，否则使用整段 lambda 时间。\n"
                  << "  环境变量 LC_NO_COLOR=1 可关闭 ANSI 颜色。\n";
    }

    static void print_usage(std::ostream &out) {
        out << "用法: <测试程序> [--case N] [--bench[=N]] [--warmup=M] [--help]\n"
            << "使用 --help 查看完整说明。\n";
    }

    static bool parse_options(int argc, char **argv, Options &options, std::string &error) {
        for (int i = 1; i < argc; ++i) {
            const char *raw = (argv != nullptr) ? argv[i] : nullptr;
            const std::string argument = (raw != nullptr) ? raw : "";

            if (argument == "--bench" || argument.compare(0, 8, "--bench=") == 0) {
                options.bench = true;
                bool has_value = false;
                std::string value;
                if (argument.size() > 7) {
                    value = argument.substr(8);
                    has_value = true;
                } else if (i + 1 < argc) {
                    const char *next_raw = (argv != nullptr) ? argv[i + 1] : nullptr;
                    const std::string next = (next_raw != nullptr) ? next_raw : "";
                    if (!next.empty() && next[0] != '-') {
                        value = next;
                        has_value = true;
                        ++i;
                    }
                }
                if (has_value) {
                    long long count = 0;
                    if (!parse_count(value, 1, kMaxCount, count)) {
                        error = "--bench 需要 1 到 " + std::to_string(kMaxCount) +
                                " 之间的整数次数，收到 \"" + value + "\"";
                        return false;
                    }
                    options.bench_n = count;
                }
            } else if (argument == "--warmup" || argument.compare(0, 9, "--warmup=") == 0) {
                bool has_value = false;
                std::string value;
                if (argument.size() > 8) {
                    value = argument.substr(9);
                    has_value = true;
                } else if (i + 1 < argc) {
                    const char *next_raw = (argv != nullptr) ? argv[i + 1] : nullptr;
                    const std::string next = (next_raw != nullptr) ? next_raw : "";
                    if (!next.empty() && next[0] != '-') {
                        value = next;
                        has_value = true;
                        ++i;
                    }
                }
                if (!has_value) {
                    error = "--warmup 需要 0 到 " + std::to_string(kMaxCount) + " 之间的整数次数";
                    return false;
                }
                long long warmup = 0;
                if (!parse_count(value, 0, kMaxCount, warmup)) {
                    error = "--warmup 需要 0 到 " + std::to_string(kMaxCount) +
                            " 之间的整数次数，收到 \"" + value + "\"";
                    return false;
                }
                options.warmup = warmup;
                options.warmup_set = true;
            } else if (argument == "--case" || argument.compare(0, 7, "--case=") == 0) {
                bool has_value = false;
                std::string value;
                if (argument.size() > 6) {
                    value = argument.substr(7);
                    has_value = true;
                } else if (i + 1 < argc) {
                    const char *next_raw = (argv != nullptr) ? argv[i + 1] : nullptr;
                    const std::string next = (next_raw != nullptr) ? next_raw : "";
                    if (!next.empty() && next[0] != '-') {
                        value = next;
                        has_value = true;
                        ++i;
                    }
                }
                if (!has_value) {
                    error = "--case 需要一个从 1 开始的样例编号";
                    return false;
                }
                long long case_no = 0;
                if (!parse_count(value, 1, kMaxCount, case_no)) {
                    error = "--case 需要 1 到 " + std::to_string(kMaxCount) +
                            " 之间的整数，收到 \"" + value + "\"";
                    return false;
                }
                options.case_no = case_no;
            } else if (argument == "--") {
                if (i + 1 < argc) {
                    error = "不支持位置参数";
                    return false;
                }
            } else if (!argument.empty() && argument[0] == '-') {
                error = "未知选项: " + argument;
                return false;
            } else {
                error = "不支持位置参数: " + argument;
                return false;
            }
        }
        return true;
    }

    std::string describe_mismatch(const Case &item, const std::string &actual) const {
        if (item.checker) return "自定义检查器判定不一致";
        std::string hint = std::string("比较模式 ") + detail::compare_mode_name(item.compare);
        if (item.expected.empty()) {
            hint += "；期望为空，判为不相等";
        } else if (!is_valid_json(item.expected)) {
            hint += "；期望不是合法 JSON";
        }
        if (!is_valid_json(actual)) hint += "；实际输出不是合法 JSON";
        return "实际输出与期望不一致（" + hint + "）";
    }

    int run_correctness(const std::vector<size_t> &selected) {
        const auto suite_started = std::chrono::steady_clock::now();
        std::cout << "=== " << display_title() << " ===\n";
        if (selected.empty()) {
            std::cout << "提示: 测试套件中没有样例。\n";
            std::cout << "汇总: 共 0 例（通过 0，失败 0，异常 0，手动核对 0）\n";
            std::cout << "结果: 没有可运行的样例\n";
            return 0;
        }

        size_t passed = 0;
        size_t failed = 0;
        size_t errored = 0;
        size_t manual_ok = 0;
        long long total_case_wall_ns = 0;
        long long total_solve_ns = 0;

        for (size_t k = 0; k < selected.size(); ++k) {
            const size_t case_index = selected[k];
            const Case &item = cases_[case_index];

            lc::reset_timing();
            const auto started = std::chrono::steady_clock::now();
            std::string actual;
            std::string run_error;
            bool run_ok = true;
            if (!item.fn) {
                run_ok = false;
                run_error = "测试函数为空";
            } else {
                run_ok = detail::invoke_capture([&] { actual = item.fn(); }, run_error);
            }
            const auto finished = std::chrono::steady_clock::now();
            const long long wall_ns =
                std::chrono::duration_cast<std::chrono::nanoseconds>(finished - started).count();
            const long long recorded_ns = lc::last_timed_ns();
            const long long solve_ns = recorded_ns >= 0 ? recorded_ns : wall_ns;
            total_case_wall_ns += wall_ns;

            std::cout << '[' << (case_index + 1) << '/' << cases_.size() << "] " << item.name
                      << "  ";

            if (!run_ok) {
                ++errored;
                std::cout << detail::colorize("ERROR", "\x1b[31m") << "  耗时 "
                          << detail::format_ms(static_cast<long double>(wall_ns), 3) << " ms\n";
                std::cout << "  输入: " << detail::preview_text(item.input) << '\n';
                std::cout << "  异常: " << run_error << '\n';
                continue;
            }

            if (item.manual) {
                ++manual_ok;
                total_solve_ns += solve_ns;
                std::cout << detail::colorize("手动核对", "\x1b[33m") << "  求解用时 "
                          << detail::format_ms(static_cast<long double>(solve_ns), 3) << " ms\n";
                std::cout << "  输入: " << detail::preview_text(item.input) << '\n';
                std::cout << "  实际: " << detail::preview_text(actual) << '\n';
                continue;
            }

            bool matched = false;
            std::string check_error;
            const bool check_ok = detail::invoke_capture(
                [&] {
                    if (item.checker) {
                        matched = item.checker(actual, item.expected);
                    } else {
                        matched = json_equal(actual, item.expected, item.compare);
                    }
                },
                check_error);
            if (!check_ok) {
                ++errored;
                std::cout << detail::colorize("ERROR", "\x1b[31m") << "  耗时 "
                          << detail::format_ms(static_cast<long double>(wall_ns), 3) << " ms\n";
                std::cout << "  输入: " << detail::preview_text(item.input) << '\n';
                std::cout << "  实际: " << detail::preview_text(actual) << '\n';
                std::cout << "  异常: " << check_error << "（判题检查器抛出）\n";
                continue;
            }

            total_solve_ns += solve_ns;
            if (matched) {
                ++passed;
                std::cout << detail::colorize("PASS", "\x1b[32m") << "  求解用时 "
                          << detail::format_ms(static_cast<long double>(solve_ns), 3) << " ms\n";
                std::cout << "  输入: " << detail::preview_text(item.input) << '\n';
                std::cout << "  实际: " << detail::preview_text(actual) << '\n';
                std::cout << "  期望: " << detail::preview_text(item.expected) << '\n';
            } else {
                ++failed;
                std::cout << detail::colorize("FAIL", "\x1b[31m") << "  求解用时 "
                          << detail::format_ms(static_cast<long double>(solve_ns), 3) << " ms\n";
                std::cout << "  输入: " << detail::preview_text(item.input) << '\n';
                std::cout << "  实际: " << detail::preview_text(actual) << '\n';
                std::cout << "  期望: " << detail::preview_text(item.expected) << '\n';
                std::cout << "  说明: " << describe_mismatch(item, actual) << '\n';
            }
        }

        const auto suite_finished = std::chrono::steady_clock::now();
        const long long suite_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                                       suite_finished - suite_started)
                                       .count();
        std::cout << "\n汇总: 共 " << selected.size() << " 例（通过 " << passed << "，失败 "
                  << failed << "，异常 " << errored << "，手动核对 " << manual_ok << "）\n";
        std::cout << "总用时: " << detail::format_ms(static_cast<long double>(suite_ns), 3)
                  << " ms（用例执行合计 "
                  << detail::format_ms(static_cast<long double>(total_case_wall_ns), 3)
                  << " ms，其中求解用时合计 "
                  << detail::format_ms(static_cast<long double>(total_solve_ns), 3) << " ms）\n";
        const bool all_ok = (failed == 0 && errored == 0);
        if (all_ok) {
            if (manual_ok > 0) {
                std::cout << detail::colorize(
                                 "结果: 通过（其中 " + std::to_string(manual_ok) +
                                     " 例已标注手动核对）",
                                 "\x1b[32m")
                          << '\n';
            } else {
                std::cout << detail::colorize("结果: 全部通过", "\x1b[32m") << '\n';
            }
            return 0;
        }
        std::cout << detail::colorize("结果: 未全部通过", "\x1b[31m") << '\n';
        return 1;
    }

    int run_benchmark(const std::vector<size_t> &selected, const Options &options) {
        const long long repeat = options.bench_n;
        const long long warmup =
            options.warmup_set
                ? options.warmup
                : std::min<long long>(10, std::max<long long>(1, repeat / 10));

        std::cout << "=== " << display_title() << " [基准模式] ===\n";
        if (selected.empty()) {
            std::cout << "提示: 测试套件中没有样例。\n";
            std::cout << "提示: 基准模式跳过正确性比较，请用 lc run 检查正确性。\n";
            return 0;
        }
        std::cout << "说明: 每例运行 " << repeat << " 次，预热 " << warmup
                  << " 次；仅统计求解时间（优先 lc::timed 记录，否则整段 lambda 时间）；跳过正确性比较。\n";

        const detail::MemorySnapshot baseline_memory = detail::read_memory_snapshot();
        const auto bench_started = std::chrono::steady_clock::now();

        std::vector<BenchResult> results(selected.size());
        for (size_t k = 0; k < selected.size(); ++k) {
            const size_t case_index = selected[k];
            const Case &item = cases_[case_index];
            BenchResult &result = results[k];
            result.case_index = case_index;
            result.manual = item.manual;

            if (!item.fn) {
                result.errored = true;
                result.error_phase = "准备";
                result.error_iteration = 0;
                result.error_text = "测试函数为空";
                continue;
            }

            for (long long i = 0; i < warmup; ++i) {
                lc::reset_timing();
                std::string error_text;
                const bool ok = detail::invoke_capture([&] { (void)item.fn(); }, error_text);
                if (!ok) {
                    result.errored = true;
                    result.error_phase = "预热";
                    result.error_iteration = i + 1;
                    result.error_text = error_text;
                    break;
                }
            }
            if (result.errored) continue;

            result.samples.reserve(static_cast<size_t>(repeat));
            for (long long i = 0; i < repeat; ++i) {
                lc::reset_timing();
                std::string output;
                std::string error_text;
                const auto started = std::chrono::steady_clock::now();
                const bool ok = detail::invoke_capture([&] { output = item.fn(); }, error_text);
                const auto finished = std::chrono::steady_clock::now();
                if (!ok) {
                    result.errored = true;
                    result.error_phase = "运行";
                    result.error_iteration = i + 1;
                    result.error_text = error_text;
                    result.samples.clear();
                    result.timed_samples = 0;
                    break;
                }
                const long long wall_ns =
                    std::chrono::duration_cast<std::chrono::nanoseconds>(finished - started)
                        .count();
                const long long recorded_ns = lc::last_timed_ns();
                if (recorded_ns >= 0) {
                    result.samples.push_back(recorded_ns);
                    ++result.timed_samples;
                } else {
                    result.samples.push_back(wall_ns);
                }
                (void)output;
            }
        }

        const detail::MemorySnapshot ending_memory = detail::read_memory_snapshot();
        const auto bench_finished = std::chrono::steady_clock::now();
        const long long bench_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                                       bench_finished - bench_started)
                                       .count();

        size_t succeeded = 0;
        size_t failed = 0;
        size_t manual_total = 0;
        size_t manual_succeeded = 0;
        long double per_round_sum_ns = 0.0L;

        for (size_t k = 0; k < results.size(); ++k) {
            const BenchResult &result = results[k];
            const Case &item = cases_[result.case_index];
            std::cout << '[' << (result.case_index + 1) << '/' << cases_.size() << "] "
                      << item.name;
            if (item.manual) std::cout << "（手动核对）";
            std::cout << '\n';
            if (item.manual) ++manual_total;

            if (result.errored) {
                ++failed;
                std::cout << "  状态: " << detail::colorize("ERROR", "\x1b[31m") << '\n';
                if (result.error_iteration > 0) {
                    std::cout << "  阶段: " << result.error_phase << "第 "
                              << result.error_iteration << " 次\n";
                } else {
                    std::cout << "  阶段: " << result.error_phase << '\n';
                }
                std::cout << "  异常: " << result.error_text << '\n';
                continue;
            }

            std::vector<long long> samples = result.samples;
            std::sort(samples.begin(), samples.end());
            const size_t count = samples.size();
            if (count == 0) {
                // 正常流程不会出现（repeat >= 1），仅作防御。
                ++failed;
                std::cout << "  状态: " << detail::colorize("ERROR", "\x1b[31m") << '\n';
                std::cout << "  异常: 未采集到计时样本\n";
                continue;
            }
            ++succeeded;
            if (item.manual) ++manual_succeeded;

            long double sum_ns = 0.0L;
            for (const long long sample : samples) {
                sum_ns += static_cast<long double>(sample);
            }
            per_round_sum_ns += sum_ns;
            const long double mean = sum_ns / static_cast<long double>(count);
            long double median = 0.0L;
            if (count % 2 == 1) {
                median = static_cast<long double>(samples[count / 2]);
            } else {
                median = (static_cast<long double>(samples[count / 2 - 1]) +
                          static_cast<long double>(samples[count / 2])) /
                         2.0L;
            }
            size_t rank =
                static_cast<size_t>(std::ceil(0.95L * static_cast<long double>(count)));
            if (rank == 0) rank = 1;
            if (rank > count) rank = count;
            const long long p95 = samples[rank - 1];

            std::cout << "  平均: " << detail::format_ms(mean, 4) << " ms\n";
            std::cout << "  中位: " << detail::format_ms(median, 4) << " ms\n";
            std::cout << "  P95: " << detail::format_ms(static_cast<long double>(p95), 4)
                      << " ms\n";
            std::cout << "  最小: " << detail::format_ms(static_cast<long double>(samples.front()), 4)
                      << " ms\n";
            std::cout << "  最大: " << detail::format_ms(static_cast<long double>(samples.back()), 4)
                      << " ms\n";
            std::cout << "  计时来源: ";
            if (result.timed_samples == count) {
                std::cout << "lc::timed";
            } else if (result.timed_samples == 0) {
                std::cout << "整段 lambda";
            } else {
                std::cout << "lc::timed " << result.timed_samples << '/' << count
                          << "，其余为整段 lambda";
            }
            std::cout << '\n';
        }

        std::cout << "\n基准汇总: 成功样例 " << succeeded << '/' << selected.size() << " 例";
        if (failed > 0) std::cout << "（异常 " << failed << " 例）";
        std::cout << '\n';
        if (manual_total > 0) {
            std::cout << "手动核对: " << manual_total << " 例（成功 " << manual_succeeded
                      << " 例）\n";
        }
        if (succeeded > 0) {
            const long double mean_round_ns =
                per_round_sum_ns / static_cast<long double>(repeat);
            std::cout << "平均单轮耗时（所有成功样例合计，按轮平均）: "
                      << detail::format_ms(mean_round_ns, 4) << " ms\n";
        } else {
            std::cout << "平均单轮耗时（所有成功样例合计，按轮平均）: 不可用（没有成功样例）\n";
        }
        std::cout << "基准阶段总耗时: " << detail::format_ms(static_cast<long double>(bench_ns), 3)
                  << " ms\n";

        std::cout << "内存（整个进程峰值，含评测框架，无法逐次精确归因）:\n";
        if (baseline_memory.peak_rss_kib >= 0 && ending_memory.peak_rss_kib >= 0) {
            long long delta = ending_memory.peak_rss_kib - baseline_memory.peak_rss_kib;
            if (delta < 0) delta = 0;
            std::cout << "  基线峰值 RSS: " << baseline_memory.peak_rss_kib << " KiB\n";
            std::cout << "  结束峰值 RSS: " << ending_memory.peak_rss_kib << " KiB\n";
            std::cout << "  增量: " << delta << " KiB\n";
            if (baseline_memory.current_rss_kib >= 0 && ending_memory.current_rss_kib >= 0) {
                std::cout << "  当前 RSS: 基线 " << baseline_memory.current_rss_kib
                          << " KiB，结束 " << ending_memory.current_rss_kib << " KiB（参考）\n";
            }
        } else {
            std::cout << "  基线峰值 RSS: 不可用\n";
            std::cout << "  结束峰值 RSS: 不可用\n";
            std::cout << "  增量: 不可用\n";
        }
        std::cout << "提示: 基准模式跳过正确性比较，请用 lc run 检查正确性。\n";

        if (succeeded == 0) {
            std::cout << detail::colorize("结果: 所有样例均异常，退出码 1", "\x1b[31m") << '\n';
            return 1;
        }
        if (failed > 0) {
            std::cout << detail::colorize("结果: 部分样例异常，其余基准完成，退出码 0",
                                         "\x1b[33m")
                      << '\n';
        } else {
            std::cout << detail::colorize("结果: 基准完成，退出码 0", "\x1b[32m") << '\n';
        }
        return 0;
    }

    std::string title_;
    std::vector<Case> cases_;
};

}  // namespace lc

#endif  // LC_HPP_INCLUDED
