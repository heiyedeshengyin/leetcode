// ============================================================
// LeetCode 5. 最长回文子串 (Longest Palindromic Substring)
// 难度：中等    标签：双指针、字符串、动态规划、Manacher 算法
// 链接：https://leetcode.cn/problems/longest-palindromic-substring/
// ============================================================
// 用法：./lc run 5      编译并运行样例
//       ./lc bench 5    分析执行用时与内存消耗
//       ./lc show 5 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string longestPalindrome(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("5. 最长回文子串 (Longest Palindromic Substring)");
    suite.add_manual("样例 1", "s = \"babad\"", []() -> std::string {
        Solution solver;
        auto s = "babad";
        auto lc_result = lc::timed([&] { return solver.longestPalindrome(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "s = \"cbbd\"", []() -> std::string {
        Solution solver;
        auto s = "cbbd";
        auto lc_result = lc::timed([&] { return solver.longestPalindrome(s); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
