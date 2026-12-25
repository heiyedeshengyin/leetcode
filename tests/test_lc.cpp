// tests/test_lc.cpp - include/lc.hpp 自测（JSON、序列化、计时、TestSuite）
//
// 运行：
//   g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/test_lc.cpp -o /tmp/lc_selftest
//   /tmp/lc_selftest
#include "../include/lc.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

std::string shrink_text(const std::string &text, size_t limit = 220) {
    if (text.size() <= limit) return text;
    return text.substr(0, limit) + "...(共 " + std::to_string(text.size()) + " 字节)";
}

void report_failure(const char *file, int line, const std::string &message) {
    ++g_failures;
    std::cout << "  [失败] " << file << ':' << line << "\n    " << message << '\n';
}

void check_bool(bool condition, const char *expression, const char *file, int line) {
    ++g_checks;
    if (!condition) report_failure(file, line, std::string("条件为假: ") + expression);
}

void check_string(const std::string &actual, const std::string &expected, const char *expression,
                  const char *file, int line) {
    ++g_checks;
    if (actual != expected) {
        report_failure(file, line, std::string(expression) + "\n    实际: " + shrink_text(actual) +
                                       "\n    期望: " + shrink_text(expected));
    }
}

bool contains(const std::string &haystack, const std::string &needle) {
    return haystack.find(needle) != std::string::npos;
}

// 取 marker 之后紧跟的毫秒数（用于验证基准报告中的平均耗时）。
double parse_ms_after(const std::string &text, const std::string &marker) {
    const size_t pos = text.find(marker);
    if (pos == std::string::npos) return -1.0;
    try {
        return std::stod(text.substr(pos + marker.size()));
    } catch (...) {
        return -1.0;
    }
}

struct RunResult {
    int code = 0;
    std::string out;
    std::string err;
};

// 捕获 TestSuite::run 的 stdout/stderr，返回退出码与完整输出。
RunResult run_suite(lc::TestSuite &suite, const std::vector<std::string> &args) {
    std::vector<std::string> storage;
    storage.push_back("test_program");
    storage.insert(storage.end(), args.begin(), args.end());
    std::vector<char *> argv;
    argv.reserve(storage.size() + 1);
    for (std::string &argument : storage) argv.push_back(&argument[0]);
    argv.push_back(nullptr);

    std::ostringstream out;
    std::ostringstream err;
    std::streambuf *old_out = std::cout.rdbuf(out.rdbuf());
    std::streambuf *old_err = std::cerr.rdbuf(err.rdbuf());
    const int code = suite.run(static_cast<int>(storage.size()), argv.data());
    std::cout.rdbuf(old_out);
    std::cerr.rdbuf(old_err);
    return RunResult{code, out.str(), err.str()};
}

void section(const char *name) { std::cout << "\n== " << name << " ==\n"; }

}  // namespace

#define CHECK(cond) ::check_bool((cond), #cond, __FILE__, __LINE__)
#define CHECK_STR(actual, expected) \
    ::check_string((actual), (expected), #actual, __FILE__, __LINE__)

int main() {
#if defined(_WIN32)
    ::_putenv_s("LC_NO_COLOR", "1");
#elif defined(__unix__) || defined(__APPLE__)
    ::setenv("LC_NO_COLOR", "1", 1);
#endif

    section("进程内存快照");
    {
#if defined(__linux__) || defined(_WIN32)
        const lc::detail::MemorySnapshot snapshot = lc::detail::read_memory_snapshot();
        CHECK(snapshot.peak_rss_kib > 0);
        CHECK(snapshot.current_rss_kib > 0);
        CHECK(snapshot.peak_rss_kib >= snapshot.current_rss_kib);
#else
        const lc::detail::MemorySnapshot snapshot = lc::detail::read_memory_snapshot();
        CHECK(snapshot.peak_rss_kib == -1);
        CHECK(snapshot.current_rss_kib == -1);
#endif
    }

    section("to_json 基础类型");
    CHECK_STR(lc::to_json(true), "true");
    CHECK_STR(lc::to_json(false), "false");
    CHECK_STR(lc::to_json(0), "0");
    CHECK_STR(lc::to_json(-42), "-42");
    CHECK_STR(lc::to_json(std::numeric_limits<int>::max()), "2147483647");
    CHECK_STR(lc::to_json(std::numeric_limits<int>::min()), "-2147483648");
    CHECK_STR(lc::to_json(std::numeric_limits<long long>::max()), "9223372036854775807");
    CHECK_STR(lc::to_json(std::numeric_limits<unsigned long long>::max()),
              "18446744073709551615");
    CHECK_STR(lc::to_json(static_cast<size_t>(12345)), "12345");
    CHECK_STR(lc::to_json(static_cast<short>(-7)), "-7");
    CHECK_STR(lc::to_json('a'), "\"a\"");
    CHECK_STR(lc::to_json('"'), "\"\\\"\"");
    CHECK_STR(lc::to_json('\\'), "\"\\\\\"");
    CHECK_STR(lc::to_json('\n'), "\"\\n\"");
    CHECK_STR(lc::to_json('\x01'), "\"\\u0001\"");
    CHECK_STR(lc::to_json('\0'), "\"\\u0000\"");
    CHECK_STR(lc::to_json("hi"), "\"hi\"");
    CHECK_STR(lc::to_json(static_cast<const char *>(nullptr)), "null");
    CHECK_STR(lc::to_json(nullptr), "null");
    CHECK_STR(lc::to_json(std::string("a\"b\\c\n\t")), "\"a\\\"b\\\\c\\n\\t\"");
    CHECK_STR(lc::to_json(std::string("你好")), "\"你好\"");
    CHECK_STR(lc::to_json(std::string()), "\"\"");

    CHECK_STR(lc::to_json(1.5), "1.5");
    CHECK_STR(lc::to_json(0.1), "0.1");
    CHECK_STR(lc::to_json(1.0 / 3.0), "0.333333333333333");
    CHECK_STR(lc::to_json(1e20), "1e+20");
    CHECK_STR(lc::to_json(-0.0), "0");
    CHECK_STR(lc::to_json(0.0), "0");
    CHECK_STR(lc::to_json(0.1f), "0.100000001490116");
    CHECK_STR(lc::to_json(std::numeric_limits<double>::quiet_NaN()), "null");
    CHECK_STR(lc::to_json(std::numeric_limits<double>::infinity()), "null");
    CHECK_STR(lc::to_json(-std::numeric_limits<double>::infinity()), "null");
    CHECK(lc::float_equal(lc::to_json(1e-7), "1e-7", 0.0));

    section("to_json 容器与嵌套");
    CHECK_STR(lc::to_json(std::vector<int>{}), "[]");
    CHECK_STR(lc::to_json(std::vector<int>{1, 2, 3}), "[1,2,3]");
    CHECK_STR(lc::to_json(std::vector<long long>{-1, 2}), "[-1,2]");
    CHECK_STR(lc::to_json(std::vector<size_t>{1, 2}), "[1,2]");
    CHECK_STR(lc::to_json(std::vector<bool>{true, false, true}), "[true,false,true]");
    CHECK_STR(lc::to_json(std::vector<char>{'a', 'b'}), "[\"a\",\"b\"]");
    CHECK_STR(lc::to_json(std::vector<std::string>{"a", "b\"c"}), "[\"a\",\"b\\\"c\"]");
    CHECK_STR(lc::to_json(std::vector<std::vector<int>>{{1, 2}, {3}}), "[[1,2],[3]]");
    CHECK_STR(lc::to_json(std::vector<std::vector<int>>{{}}), "[[]]");
    CHECK_STR(lc::to_json(std::vector<std::vector<std::string>>{{"a"}, {"b", "c"}}),
              "[[\"a\"],[\"b\",\"c\"]]");
    CHECK_STR(lc::to_json(std::vector<std::vector<char>>{{'a', 'b'}}), "[[\"a\",\"b\"]]");
    CHECK_STR(lc::to_json(std::vector<const char *>{"x", "y"}), "[\"x\",\"y\"]");
    CHECK_STR(lc::to_json(std::vector<double>{1.5, 2.0}), "[1.5,2]");
    CHECK_STR(lc::to_json(std::vector<std::optional<int>>{1, std::nullopt, 3}), "[1,null,3]");
    CHECK_STR(lc::to_json(std::optional<int>{}), "null");
    CHECK_STR(lc::to_json(std::optional<int>{5}), "5");
    CHECK_STR(lc::to_json(std::optional<std::vector<int>>{std::vector<int>{1, 2}}), "[1,2]");
    CHECK_STR(lc::to_json(std::vector<std::vector<std::vector<int>>>{{{1}, {2, 3}}, {}}),
              "[[[1],[2,3]],[]]");

    section("链表与树");
    CHECK(lc::make_list({}) == nullptr);
    ListNode *head = lc::make_list({1, 2, 3});
    CHECK(head != nullptr);
    CHECK(head->val == 1);
    CHECK(head->next != nullptr && head->next->val == 2);
    CHECK(head->next != nullptr && head->next->next != nullptr && head->next->next->val == 3);
    CHECK(head->next != nullptr && head->next->next != nullptr &&
          head->next->next->next == nullptr);
    CHECK_STR(lc::to_json(head), "[1,2,3]");
    lc::free_list(head);
    CHECK_STR(lc::to_json(static_cast<const ListNode *>(nullptr)), "[]");

    CHECK(lc::make_tree({}) == nullptr);
    CHECK(lc::make_tree({std::nullopt, 1}) == nullptr);
    TreeNode *single = lc::make_tree({7});
    CHECK_STR(lc::to_json(single), "[7]");
    lc::free_tree(single);

    TreeNode *tree = lc::make_tree({1, std::nullopt, 2, 3});
    CHECK(tree != nullptr && tree->val == 1);
    CHECK(tree->left == nullptr);
    CHECK(tree->right != nullptr && tree->right->val == 2);
    CHECK(tree->right != nullptr && tree->right->left != nullptr &&
          tree->right->left->val == 3);
    CHECK(tree->right != nullptr && tree->right->right == nullptr);
    CHECK_STR(lc::to_json(tree), "[1,null,2,3]");
    lc::free_tree(tree);

    TreeNode *right_only = lc::make_tree({1, std::nullopt, 2});
    CHECK_STR(lc::to_json(right_only), "[1,null,2]");
    lc::free_tree(right_only);

    TreeNode *sparse = lc::make_tree({1, 2, std::nullopt, 4});
    CHECK_STR(lc::to_json(sparse), "[1,2,null,4]");
    lc::free_tree(sparse);

    TreeNode *trailing = lc::make_tree({1, std::nullopt, 2, std::nullopt, std::nullopt});
    CHECK_STR(lc::to_json(trailing), "[1,null,2]");
    lc::free_tree(trailing);

    TreeNode *full = lc::make_tree({1, 2, 3, 4, 5, 6, 7});
    CHECK_STR(lc::to_json(full), "[1,2,3,4,5,6,7]");
    lc::free_tree(full);

    TreeNode *big = lc::make_tree(
        {6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});
    CHECK_STR(lc::to_json(big), "[6,2,8,0,4,7,9,null,null,3,5]");
    lc::free_tree(big);

    CHECK_STR(lc::to_json(static_cast<const TreeNode *>(nullptr)), "[]");

    CHECK_STR(lc::to_json(std::vector<ListNode *>{}), "[]");
    ListNode *list_a = lc::make_list({1, 2});
    ListNode *list_b = lc::make_list({3});
    std::vector<ListNode *> lists{list_a, list_b};
    CHECK_STR(lc::to_json(lists), "[[1,2],[3]]");
    lc::free_list(list_a);
    lc::free_list(list_b);

    ListNode *list_four = lc::make_list({4});
    std::vector<ListNode *> lists_with_empty{nullptr, list_four};
    CHECK_STR(lc::to_json(lists_with_empty), "[[],[4]]");
    lc::free_list(list_four);

    CHECK_STR(lc::to_json(std::vector<TreeNode *>{}), "[]");
    TreeNode *tree_a = lc::make_tree({1, std::nullopt, 2});
    TreeNode *tree_b = lc::make_tree({3});
    std::vector<TreeNode *> trees{tree_a, tree_b};
    CHECK_STR(lc::to_json(trees), "[[1,null,2],[3]]");
    lc::free_tree(tree_a);
    lc::free_tree(tree_b);

    TreeNode *tree_one = lc::make_tree({1});
    std::vector<TreeNode *> trees_with_empty{nullptr, tree_one};
    CHECK_STR(lc::to_json(trees_with_empty), "[[],[1]]");
    lc::free_tree(tree_one);

    section("JSON 解析与 Exact 比较");
    CHECK(lc::is_valid_json("null"));
    CHECK(lc::is_valid_json("true"));
    CHECK(lc::is_valid_json("false"));
    CHECK(lc::is_valid_json("\"\""));
    CHECK(lc::is_valid_json("[]"));
    CHECK(lc::is_valid_json("{}"));
    CHECK(lc::is_valid_json("-12.34e+5"));
    CHECK(lc::is_valid_json("  [ { \"a\" : [ true , false , null , -0.5e-2 ] } ]  "));

    const std::vector<std::string> invalid_json = {
        "",         "   ",          "nul",        "tru",           "fals",
        "True",     "nullx",        "[",          "]",             "[1,]",
        "[,1]",     "[1 2]",        "{\"a\":1,}", "{\"a\" 1}",     "{,}",
        "{\"a\":}", "\"abc",        "\"a\\x\"",   "\"a\nb\"",      "01",
        "+1",       ".5",           "1.",         "1e",            "1e+",
        "--1",      "0x10",         "[1]x",       "1 2",           "{} {}",
        "\"\\ud83d\"", "\"\\udc00\"", "\"\\u12\"", "{\"a\":1 \"b\":2}"};
    for (const std::string &text : invalid_json) {
        if (lc::is_valid_json(text)) {
            report_failure(__FILE__, __LINE__, "本应非法的 JSON 被接受: " + shrink_text(text));
        }
        ++g_checks;
    }

    CHECK(lc::is_valid_json(std::string(100, '[') + std::string(100, ']')));
    CHECK(!lc::is_valid_json(std::string(600, '[') + std::string(600, ']')));

    CHECK(lc::json_equal("[1,2]", " [ 1 ,\n 2 ] "));
    CHECK(lc::json_equal("{\"a\":1,\"b\":2}", "{\"b\":2,\"a\":1.0}"));
    CHECK(lc::json_equal("{\"a\":[1,{\"b\":null}]}", "{\"a\": [1, {\"b\": null}]}"));
    CHECK(lc::json_equal("1", "1.0"));
    CHECK(lc::json_equal("1e2", "100"));
    CHECK(lc::json_equal("-0", "0"));
    CHECK(lc::json_equal("1.5", "1.50"));
    CHECK(lc::json_equal("0.1", "0.10"));
    CHECK(lc::json_equal("\"a\\u0041\"", "\"aA\""));
    CHECK(lc::json_equal("\"\\/\"", "\"/\""));
    CHECK(lc::json_equal("\"\\u4f60\\u597d\"", "\"你好\""));
    CHECK(lc::json_equal("\"\\ud83d\\ude00\"", "\"\xF0\x9F\x98\x80\""));
    CHECK(!lc::json_equal("9007199254740993", "9007199254740992"));
    CHECK(!lc::json_equal("true", "1"));
    CHECK(!lc::json_equal("null", "\"null\""));
    CHECK(!lc::json_equal("[1,2]", "[2,1]"));
    CHECK(!lc::json_equal("[1,2]", "[1,2,3]"));
    CHECK(!lc::json_equal("[1,2]", "{\"0\":1,\"1\":2}"));
    CHECK(!lc::json_equal("\"a\\nb\"", "\"a\nb\""));
    CHECK(!lc::json_equal("", ""));
    CHECK(!lc::json_equal("[1]", ""));
    CHECK(!lc::json_equal("", "[1]"));
    CHECK(!lc::json_equal("not json", "[1]"));
    CHECK(!lc::json_equal("[1]", "not json"));
    CHECK(!lc::json_equal("not json", "not json"));

    lc::JsonValue parsed;
    CHECK(lc::parse_json("{\"k\": [1, \"v\", true, null]}", parsed));
    CHECK(parsed.type == lc::JsonValue::Type::Object);
    CHECK(parsed.object.size() == 1);
    CHECK_STR(parsed.object[0].first, "k");
    CHECK(parsed.object[0].second.type == lc::JsonValue::Type::Array);
    CHECK(parsed.object[0].second.array.size() == 4);
    CHECK_STR(parsed.object[0].second.array[1].text, "v");
    CHECK(parsed.object[0].second.array[2].boolean);

    lc::JsonValue roundtrip;
    CHECK(lc::parse_json("{\"b\":[1,2],\"a\":\"x\"}", roundtrip));
    CHECK_STR(lc::to_json(roundtrip), "{\"b\":[1,2],\"a\":\"x\"}");
    CHECK(lc::parse_json("[3,4]", roundtrip));
    CHECK(!lc::parse_json("[bad", roundtrip));
    CHECK_STR(lc::to_json(roundtrip), "[3,4]");

    lc::JsonValue left_value;
    lc::JsonValue right_value;
    CHECK(lc::parse_json("[1,2]", left_value));
    CHECK(lc::parse_json("[2,1]", right_value));
    CHECK(lc::json_values_equal(left_value, right_value, lc::Compare::Unordered));
    CHECK(!lc::json_values_equal(left_value, right_value, lc::Compare::Exact));

    section("Unordered 比较");
    CHECK(lc::unordered_equal("[1, 2, 3]", "[3, 1, 2]"));
    CHECK(lc::unordered_equal("[1,2,2]", "[2,1,2]"));
    CHECK(!lc::unordered_equal("[1,1,2]", "[1,2,2]"));
    CHECK(lc::unordered_equal("[[1,2],[3]]", "[[3],[1,2]]"));
    CHECK(!lc::unordered_equal("[[1,2],[3]]", "[[3],[2,1]]"));
    CHECK(lc::unordered_equal("[1.0, 2]", "[2, 1]"));
    CHECK(lc::unordered_equal("[{\"a\":1,\"b\":2},{\"c\":3}]",
                              "[{\"c\":3.0},{\"b\":2,\"a\":1}]"));
    CHECK(lc::unordered_equal("{\"a\":1,\"b\":2}", "{\"b\":2,\"a\":1}"));
    CHECK(lc::unordered_equal("1", "1.0"));
    CHECK(lc::unordered_equal("[]", "[]"));
    CHECK(!lc::unordered_equal("[1]", "{\"0\":1}"));
    CHECK(!lc::unordered_equal("[1]", ""));
    CHECK(lc::json_equal("[1,2,3]", "[3,1,2]", lc::Compare::Unordered));
    CHECK(!lc::json_equal("[1,2,3]", "[3,1,2]", lc::Compare::Exact));

    section("UnorderedDeep 比较");
    CHECK(lc::unordered_deep_equal("[[1,2],[3]]", "[[2,1],[3]]"));
    CHECK(lc::unordered_deep_equal("[[[1,2],[3]],[4]]", "[[4],[[3],[2,1]]]"));
    CHECK(lc::unordered_deep_equal("[{\"a\":[1,2]},{\"b\":3}]",
                                   "[{\"b\":3.0},{\"a\":[2,1]}]"));
    CHECK(lc::unordered_deep_equal("[1,2]", "[2,1]"));
    CHECK(lc::unordered_deep_equal("[[1,2],[2,1]]", "[[1,2],[2,1]]"));
    CHECK(!lc::unordered_deep_equal("[[1,1]]", "[[1,2]]"));
    CHECK(!lc::unordered_equal("[[1,2],[3]]", "[[2,1],[3]]"));
    CHECK(lc::json_equal("[[1,2],[3]]", "[[2,1],[3]]", lc::Compare::UnorderedDeep));

    section("Float 比较");
    CHECK(lc::float_equal("0.30000000000000004", "0.3"));
    CHECK(lc::float_equal("[0.30000000000000004]", "[0.3]"));
    CHECK(lc::float_equal("1.000001", "1"));
    CHECK(!lc::float_equal("1.0001", "1"));
    CHECK(!lc::float_equal("1", "1.01"));
    CHECK(lc::float_equal("1", "1.01", 0.02));
    CHECK(lc::float_equal("1000000000", "1000001000"));
    CHECK(!lc::float_equal("1000000000", "1000020000"));
    CHECK(lc::float_equal("1.0", "1", 0.0));
    CHECK(!lc::float_equal("1.0", "1.0000001", 0.0));
    CHECK(lc::float_equal("1000000", "1000010"));
    CHECK(!lc::float_equal("[1,2]", "[2,1]"));
    CHECK(lc::float_equal("[[1.0,2.0]]", "[[1.000001,2.000001]]"));
    CHECK(lc::float_equal("{\"a\":0.30000000000000004}", "{\"a\":0.3}"));
    CHECK(!lc::float_equal("{\"a\":1}", "{\"a\":1,\"b\":2}"));
    CHECK(lc::float_equal("-1.000001", "-1"));
    CHECK(lc::float_equal("-0.0", "0"));
    CHECK(lc::float_equal("\"a\"", "\"a\""));
    CHECK(lc::float_equal("null", "null"));
    CHECK(!lc::float_equal("true", "1"));
    CHECK(!lc::float_equal("", "0"));
    CHECK(!lc::float_equal("xyz", "xyz"));
    CHECK(lc::json_equal("1", "1.000001", lc::Compare::Float));
    CHECK(!lc::json_equal("1", "1.0001", lc::Compare::Float));
    CHECK(lc::json_equal("[1,2]", "[1,2]", lc::Compare::Float));

    section("大规模 Unordered 对比");
    {
        std::vector<int> ascending;
        ascending.reserve(4000);
        for (int i = 0; i < 4000; ++i) ascending.push_back(i);
        std::vector<int> descending(ascending.rbegin(), ascending.rend());
        const std::string left = lc::to_json(ascending);
        const std::string right = lc::to_json(descending);
        CHECK(lc::unordered_equal(left, right));
        CHECK(lc::unordered_deep_equal(left, right));
        CHECK(!lc::json_equal(left, right));
        CHECK(lc::json_equal(left, right, lc::Compare::Unordered));
    }

    section("timed 计时");
    lc::reset_timing();
    CHECK(lc::last_timed_ns() == -1);

    int calls = 0;
    const int timed_value = lc::timed([&]() {
        ++calls;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
        return 7;
    });
    CHECK(timed_value == 7);
    CHECK(calls == 1);
    CHECK(lc::last_timed_ns() >= 1000000);
    CHECK(lc::last_timed_ns() < 5000000000LL);

    bool void_called = false;
    lc::timed([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        void_called = true;
    });
    CHECK(void_called);
    CHECK(lc::last_timed_ns() >= 500000);

    const std::string prefix = "ab";
    const std::string joined = lc::timed([&]() { return prefix + "cd"; });
    CHECK_STR(joined, "abcd");
    CHECK_STR(prefix, "ab");

    lc::reset_timing();
    long long inner_observed = -2;
    int inner_value = 0;
    lc::timed([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        inner_value = lc::timed([&]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            return 11;
        });
        inner_observed = lc::last_timed_ns();
    });
    CHECK(inner_value == 11);
    CHECK(inner_observed == -1);  // 内层不记录，最外层结束时才写入
    CHECK(lc::last_timed_ns() >= 2000000);

    lc::reset_timing();
    bool caught = false;
    try {
        (void)lc::timed([]() -> int { throw std::runtime_error("timed boom"); });
    } catch (const std::runtime_error &e) {
        caught = std::string(e.what()) == "timed boom";
    }
    CHECK(caught);
    CHECK(lc::last_timed_ns() >= 0);
    const int after_throw = lc::timed([]() { return 3; });
    CHECK(after_throw == 3);

    lc::reset_timing();
    int recovered = 0;
    lc::timed([&]() {
        try {
            (void)lc::timed([]() -> int { throw std::runtime_error("inner boom"); });
        } catch (const std::runtime_error &) {
        }
        recovered = lc::timed([]() { return 42; });
    });
    CHECK(recovered == 42);
    CHECK(lc::last_timed_ns() >= 0);

    lc::reset_timing();
    CHECK(lc::last_timed_ns() == -1);

    section("TestSuite 普通模式");
    {
        lc::TestSuite suite("normal");
        suite.add("pass-exact", "[1,2]", "[1,2]",
                  []() -> std::string { return lc::to_json(std::vector<int>{1, 2}); });
        suite.add("pass-unordered", "x", "[1,2,3]",
                  []() -> std::string { return lc::to_json(std::vector<int>{3, 1, 2}); },
                  lc::Compare::Unordered);
        suite.add("pass-float", "x", "0.333333",
                  []() -> std::string { return lc::to_json(1.0 / 3.0); }, lc::Compare::Float);
        suite.add("pass-deep", "x", "[[2,1]]",
                  []() -> std::string {
                      return lc::to_json(std::vector<std::vector<int>>{{1, 2}});
                  },
                  lc::Compare::UnorderedDeep);
        suite.add("fail-value", "x", "[1,2]",
                  []() -> std::string { return std::string("[1,3]"); });
        suite.add_custom(
            "pass-custom", "x", "[1,2,3]",
            []() -> std::string { return lc::to_json(std::vector<int>{3, 1, 2}); },
            [](const std::string &actual, const std::string &expected) {
                return lc::unordered_equal(actual, expected);
            });
        suite.add_custom("fail-custom", "x", "1",
                         []() -> std::string { return std::string("2"); },
                         [](const std::string &actual, const std::string &expected) {
                             return actual == expected;
                         });
        suite.add_custom(
            "error-checker", "x", "1", []() -> std::string { return std::string("1"); },
            [](const std::string &, const std::string &) -> bool {
                throw std::runtime_error("checker boom");
            });
        suite.add("error-lambda", "x", "1",
                  []() -> std::string { throw std::runtime_error("lambda boom"); });
        suite.add("error-empty-fn", "x", "1", std::function<std::string()>());
        suite.add_manual("manual-ok", "x",
                         []() -> std::string { return lc::to_json(std::vector<int>{9, 8}); });
        suite.add_manual("manual-throw", "x",
                         []() -> std::string { throw std::runtime_error("manual boom"); });

        const RunResult rr = run_suite(suite, {});
        CHECK(rr.code == 1);
        CHECK(contains(rr.out, "PASS"));
        CHECK(contains(rr.out, "FAIL"));
        CHECK(contains(rr.out, "ERROR"));
        CHECK(contains(rr.out, "手动核对"));
        CHECK(contains(rr.out, "lambda boom"));
        CHECK(contains(rr.out, "checker boom"));
        CHECK(contains(rr.out, "manual boom"));
        CHECK(contains(rr.out, "测试函数为空"));
        CHECK(contains(rr.out, "汇总: 共 12 例"));
        CHECK(contains(rr.out, "通过 5"));
        CHECK(contains(rr.out, "失败 2"));
        CHECK(contains(rr.out, "异常 4"));
        CHECK(contains(rr.out, "手动核对 1"));
        CHECK(contains(rr.out, "实际:"));
        CHECK(contains(rr.out, "期望:"));
        CHECK(contains(rr.out, "求解用时"));
        CHECK(contains(rr.out, "结果: 未全部通过"));
        CHECK(rr.out.find('\x1b') == std::string::npos);
    }

    {
        lc::TestSuite suite("all pass");
        suite.add("ok", "in", "2", []() -> std::string { return lc::to_json(1 + 1); });
        suite.add_manual("manual", "in",
                         []() -> std::string { return std::string("\"manual-out\""); });
        const RunResult rr = run_suite(suite, {});
        CHECK(rr.code == 0);
        CHECK(contains(rr.out, "PASS"));
        CHECK(contains(rr.out, "手动核对"));
        CHECK(contains(rr.out, "manual-out"));
        CHECK(contains(rr.out, "汇总: 共 2 例"));
        CHECK(contains(rr.out, "通过 1"));
        CHECK(contains(rr.out, "手动核对 1"));
        CHECK(contains(rr.out, "结果: 通过（其中 1 例已标注手动核对）"));
        CHECK(!contains(rr.out, "FAIL"));
    }

    {
        lc::TestSuite tiny("no-arg");
        tiny.add("ok", "", "1", []() -> std::string { return std::string("1"); });
        std::ostringstream out;
        std::streambuf *old_out = std::cout.rdbuf(out.rdbuf());
        const int code = tiny.run();
        std::cout.rdbuf(old_out);
        CHECK(code == 0);
        CHECK(contains(out.str(), "PASS"));
    }

    {
        lc::TestSuite empty("empty");
        const RunResult rr = run_suite(empty, {});
        CHECK(rr.code == 0);
        CHECK(contains(rr.out, "没有样例"));
        CHECK(contains(rr.out, "共 0 例"));

        const RunResult help = run_suite(empty, {"--help"});
        CHECK(help.code == 0);
        CHECK(contains(help.out, "用法:"));
        CHECK(contains(help.out, "--bench"));
        CHECK(contains(help.out, "--warmup"));
        CHECK(contains(help.out, "--case"));
        CHECK(contains(help.out, "LC_NO_COLOR"));
        CHECK(help.out.find("--bench") != std::string::npos);
        CHECK(help.err.empty());

        const RunResult short_help = run_suite(empty, {"-h"});
        CHECK(short_help.code == 0);
        CHECK(contains(short_help.out, "用法:"));
        const RunResult help_wins = run_suite(empty, {"--help", "--bench=abc"});
        CHECK(help_wins.code == 0);
        CHECK(contains(help_wins.out, "用法:"));
    }

    {
        lc::TestSuite suite("bad inputs");
        suite.add("empty-expected", "x", "",
                  []() -> std::string { return std::string("[1]"); });
        suite.add("non-json-actual", "x", "[1]",
                  []() -> std::string { return std::string("not json"); });
        suite.add("non-json-expected", "x", "not json",
                  []() -> std::string { return std::string("[1]"); });
        suite.add("both-empty", "x", "", []() -> std::string { return std::string(""); });
        const std::string long_expected = lc::to_json(std::vector<int>(1000, 2));
        suite.add("long-mismatch", "x", long_expected, []() -> std::string {
            return lc::to_json(std::vector<int>(1000, 1));
        });
        const RunResult rr = run_suite(suite, {});
        CHECK(rr.code == 1);
        CHECK(contains(rr.out, "期望为空"));
        CHECK(contains(rr.out, "不是合法 JSON"));
        CHECK(contains(rr.out, "失败 5"));
        CHECK(contains(rr.out, "已截断，原长"));
    }

    {
        lc::TestSuite suite("case-select");
        suite.add("case-one", "x", "1", []() -> std::string { return std::string("1"); });
        suite.add("case-two", "x", "2", []() -> std::string { return std::string("1"); });
        suite.add("case-three", "x", "3", []() -> std::string { return std::string("3"); });

        const RunResult r2 = run_suite(suite, {"--case", "2"});
        CHECK(r2.code == 1);
        CHECK(contains(r2.out, "case-two"));
        CHECK(!contains(r2.out, "case-one"));
        CHECK(!contains(r2.out, "case-three"));
        CHECK(contains(r2.out, "共 1 例"));
        CHECK(contains(r2.out, "失败 1"));

        const RunResult r1 = run_suite(suite, {"--case=1"});
        CHECK(r1.code == 0);
        CHECK(contains(r1.out, "case-one"));
        CHECK(!contains(r1.out, "case-two"));

        const RunResult r0 = run_suite(suite, {"--case", "0"});
        CHECK(r0.code == 2);
        CHECK(contains(r0.err, "错误"));

        const RunResult r4 = run_suite(suite, {"--case", "4"});
        CHECK(r4.code == 2);
        CHECK(contains(r4.err, "超出范围"));

        const RunResult rmissing = run_suite(suite, {"--case"});
        CHECK(rmissing.code == 2);
        CHECK(contains(rmissing.err, "错误"));
    }

    section("TestSuite 基准模式");
    {
        lc::TestSuite suite("bench");
        suite.add("timed", "x", "2",
                  []() -> std::string {
                      const int value = lc::timed([]() { return 1 + 1; });
                      return lc::to_json(value);
                  });
        suite.add("lambda-only", "x", "999",
                  []() -> std::string { return std::string("1"); });
        suite.add_manual("manual", "x",
                         []() -> std::string { return lc::to_json(std::vector<int>{1, 2}); });

        const RunResult r5 = run_suite(suite, {"--bench=5", "--warmup=1"});
        CHECK(r5.code == 0);
        CHECK(contains(r5.out, "基准模式"));
        CHECK(contains(r5.out, "每例运行 5 次"));
        CHECK(contains(r5.out, "预热 1 次"));
        CHECK(contains(r5.out, "平均:"));
        CHECK(contains(r5.out, "中位:"));
        CHECK(contains(r5.out, "P95:"));
        CHECK(contains(r5.out, "最小:"));
        CHECK(contains(r5.out, "最大:"));
        CHECK(contains(r5.out, "计时来源: lc::timed"));
        CHECK(contains(r5.out, "计时来源: 整段 lambda"));
        CHECK(contains(r5.out, "成功样例 3/3 例"));
        CHECK(contains(r5.out, "手动核对: 1 例（成功 1 例）"));
        CHECK(contains(r5.out, "平均单轮耗时"));
        CHECK(contains(r5.out, "基线峰值 RSS:"));
        CHECK(contains(r5.out, "结束峰值 RSS:"));
        CHECK(contains(r5.out, "增量:"));
        CHECK(contains(r5.out, "KiB"));
        CHECK(contains(r5.out, "含评测框架"));
        CHECK(contains(r5.out, "lc run"));
        CHECK(!contains(r5.out, "FAIL"));
        CHECK(contains(r5.out, "结果: 基准完成，退出码 0"));
        CHECK(contains(r5.out, "（手动核对）"));
        CHECK(!contains(r5.out, "基线峰值 RSS: 不可用"));

        const RunResult def = run_suite(suite, {"--bench"});
        CHECK(def.code == 0);
        CHECK(contains(def.out, "每例运行 100 次"));
        CHECK(contains(def.out, "预热 10 次"));

        const RunResult space = run_suite(suite, {"--bench", "7", "--warmup", "2"});
        CHECK(space.code == 0);
        CHECK(contains(space.out, "每例运行 7 次"));
        CHECK(contains(space.out, "预热 2 次"));

        const RunResult n5 = run_suite(suite, {"--bench=5"});
        CHECK(n5.code == 0);
        CHECK(contains(n5.out, "每例运行 5 次"));
        CHECK(contains(n5.out, "预热 1 次"));

        const RunResult n20 = run_suite(suite, {"--bench=20"});
        CHECK(n20.code == 0);
        CHECK(contains(n20.out, "每例运行 20 次"));
        CHECK(contains(n20.out, "预热 2 次"));

        const RunResult next_opt = run_suite(suite, {"--bench", "--warmup=0"});
        CHECK(next_opt.code == 0);
        CHECK(contains(next_opt.out, "每例运行 100 次"));
        CHECK(contains(next_opt.out, "预热 0 次"));
    }

    {
        lc::TestSuite mixed("bench mixed");
        mixed.add("ok", "x", "1", []() -> std::string { return std::string("1"); });
        mixed.add("throws", "x", "1",
                  []() -> std::string { throw std::runtime_error("bench boom"); });
        const RunResult rr = run_suite(mixed, {"--bench=3", "--warmup=0"});
        CHECK(rr.code == 0);
        CHECK(contains(rr.out, "ERROR"));
        CHECK(contains(rr.out, "bench boom"));
        CHECK(contains(rr.out, "运行第 1 次"));
        CHECK(contains(rr.out, "成功样例 1/2 例（异常 1 例）"));
        CHECK(contains(rr.out, "平均单轮耗时"));
        CHECK(contains(rr.out, "部分样例异常"));
        CHECK(contains(rr.out, "lc run"));

        lc::TestSuite all_bad("bench all bad");
        all_bad.add("throws", "x", "1",
                    []() -> std::string { throw std::runtime_error("all boom"); });
        const RunResult bad = run_suite(all_bad, {"--bench=2", "--warmup=1"});
        CHECK(bad.code == 1);
        CHECK(contains(bad.out, "ERROR"));
        CHECK(contains(bad.out, "预热第 1 次"));
        CHECK(contains(bad.out, "all boom"));
        CHECK(contains(bad.out, "所有样例均异常"));
        CHECK(contains(bad.out, "lc run"));

        lc::TestSuite bench_case("bench case");
        bench_case.add("first-throws", "x", "1",
                       []() -> std::string { throw std::runtime_error("first boom"); });
        bench_case.add("second-ok", "x", "1",
                       []() -> std::string { return std::string("1"); });
        const RunResult bc =
            run_suite(bench_case, {"--case=2", "--bench=2", "--warmup=0"});
        CHECK(bc.code == 0);
        CHECK(contains(bc.out, "second-ok"));
        CHECK(!contains(bc.out, "first-throws"));
        CHECK(contains(bc.out, "成功样例 1/1 例"));
    }

    {
        lc::TestSuite suite("args");
        suite.add("ok", "x", "1", []() -> std::string { return std::string("1"); });
        const std::vector<std::vector<std::string>> bad_arguments = {
            {"--bench=abc"},  {"--bench="},       {"--bench=0"},
            {"--bench", "0"}, {"--bench=-1"},     {"--bench=1.5"},
            {"--bench=1000001"}, {"--bench", "abc"}, {"--bench", "-1"},
            {"--warmup=abc"}, {"--warmup"},       {"--warmup=-1"},
            {"--warmup=1000001"}, {"--case=abc"}, {"--case=0"},
            {"--unknown"},    {"positional"},     {"--", "x"},
        };
        for (const std::vector<std::string> &args : bad_arguments) {
            const RunResult rr = run_suite(suite, args);
            CHECK(rr.code == 2);
            CHECK(contains(rr.err, "错误"));
            CHECK(contains(rr.err, "用法:"));
        }
    }

    section("基准计时来源（timed vs 整段 lambda）");
    {
        lc::TestSuite timed_only("bench timed only");
        timed_only.add("solve timed, extra sleep outside", "x", "1", []() -> std::string {
            const int value = lc::timed([]() { return 1; });
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            return lc::to_json(value);
        });
        const RunResult rr = run_suite(timed_only, {"--bench=2", "--warmup=0"});
        CHECK(rr.code == 0);
        CHECK(contains(rr.out, "计时来源: lc::timed"));
        const double mean = parse_ms_after(rr.out, "  平均: ");
        CHECK(mean >= 0.0);
        CHECK(mean < 0.5);  // 只计 lc::timed 内耗时，不含 timed 之后的 2ms
    }
    {
        lc::TestSuite wall_only("bench wall only");
        wall_only.add("sleep without timed", "x", "1", []() -> std::string {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            return std::string("1");
        });
        const RunResult rr = run_suite(wall_only, {"--bench=2", "--warmup=0"});
        CHECK(rr.code == 0);
        CHECK(contains(rr.out, "计时来源: 整段 lambda"));
        const double mean = parse_ms_after(rr.out, "  平均: ");
        CHECK(mean >= 1.0);  // 未用 timed 时回退到整段 lambda（至少 2ms）
    }

    std::cout << "\n自测汇总: 共 " << g_checks << " 项检查，失败 " << g_failures << " 项\n";
    return g_failures == 0 ? 0 : 1;
}
