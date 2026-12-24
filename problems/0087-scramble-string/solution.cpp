// ============================================================
// LeetCode 87. 扰乱字符串 (Scramble String)
// 难度：困难    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/scramble-string/
// ============================================================
// 用法：./lc run 87      编译并运行样例
//       ./lc bench 87    分析执行用时与内存消耗
//       ./lc show 87 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isScramble(string s1, string s2) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("87. 扰乱字符串 (Scramble String)");
    suite.add("样例 1", "s1 = \"great\", s2 = \"rgeat\"", "true", []() -> std::string {
        Solution solver;
        auto s1 = "great";
        auto s2 = "rgeat";
        auto lc_result = lc::timed([&] { return solver.isScramble(s1, s2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s1 = \"abcde\", s2 = \"caebd\"", "false", []() -> std::string {
        Solution solver;
        auto s1 = "abcde";
        auto s2 = "caebd";
        auto lc_result = lc::timed([&] { return solver.isScramble(s1, s2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s1 = \"a\", s2 = \"a\"", "true", []() -> std::string {
        Solution solver;
        auto s1 = "a";
        auto s2 = "a";
        auto lc_result = lc::timed([&] { return solver.isScramble(s1, s2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
