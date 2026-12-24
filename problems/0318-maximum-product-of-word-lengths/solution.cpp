// ============================================================
// LeetCode 318. 最大单词长度乘积 (Maximum Product of Word Lengths)
// 难度：中等    标签：位运算、数组、字符串
// 链接：https://leetcode.cn/problems/maximum-product-of-word-lengths/
// ============================================================
// 用法：./lc run 318      编译并运行样例
//       ./lc bench 318    分析执行用时与内存消耗
//       ./lc show 318 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxProduct(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("318. 最大单词长度乘积 (Maximum Product of Word Lengths)");
    suite.add("样例 1", "words = [\"abcw\",\"baz\",\"foo\",\"bar\",\"xtfn\",\"abcdef\"]", "16", []() -> std::string {
        Solution solver;
        vector<string> words = {"abcw", "baz", "foo", "bar", "xtfn", "abcdef"};
        auto lc_result = lc::timed([&] { return solver.maxProduct(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "words = [\"a\",\"ab\",\"abc\",\"d\",\"cd\",\"bcd\",\"abcd\"]", "4", []() -> std::string {
        Solution solver;
        vector<string> words = {"a", "ab", "abc", "d", "cd", "bcd", "abcd"};
        auto lc_result = lc::timed([&] { return solver.maxProduct(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "words = [\"a\",\"aa\",\"aaa\",\"aaaa\"]", "0", []() -> std::string {
        Solution solver;
        vector<string> words = {"a", "aa", "aaa", "aaaa"};
        auto lc_result = lc::timed([&] { return solver.maxProduct(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
