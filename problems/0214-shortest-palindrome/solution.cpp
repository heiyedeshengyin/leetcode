// ============================================================
// LeetCode 214. 最短回文串 (Shortest Palindrome)
// 难度：困难    标签：字符串、字符串匹配、Manacher 算法、哈希函数、滚动哈希、KMP 算法、扩展 KMP
// 链接：https://leetcode.cn/problems/shortest-palindrome/
// ============================================================
// 用法：./lc run 214      编译并运行样例
//       ./lc bench 214    分析执行用时与内存消耗
//       ./lc show 214 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string shortestPalindrome(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("214. 最短回文串 (Shortest Palindrome)");
    suite.add("样例 1", "s = \"aacecaaa\"", "\"aaacecaaa\"", []() -> std::string {
        Solution solver;
        auto s = "aacecaaa";
        auto lc_result = lc::timed([&] { return solver.shortestPalindrome(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"abcd\"", "\"dcbabcd\"", []() -> std::string {
        Solution solver;
        auto s = "abcd";
        auto lc_result = lc::timed([&] { return solver.shortestPalindrome(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
