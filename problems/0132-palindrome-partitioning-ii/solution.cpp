// ============================================================
// LeetCode 132. 分割回文串 II (Palindrome Partitioning II)
// 难度：困难    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/palindrome-partitioning-ii/
// ============================================================
// 用法：./lc run 132      编译并运行样例
//       ./lc bench 132    分析执行用时与内存消耗
//       ./lc show 132 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minCut(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("132. 分割回文串 II (Palindrome Partitioning II)");
    suite.add("样例 1", "s = \"aab\"", "1", []() -> std::string {
        Solution solver;
        auto s = "aab";
        auto lc_result = lc::timed([&] { return solver.minCut(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"a\"", "0", []() -> std::string {
        Solution solver;
        auto s = "a";
        auto lc_result = lc::timed([&] { return solver.minCut(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"ab\"", "1", []() -> std::string {
        Solution solver;
        auto s = "ab";
        auto lc_result = lc::timed([&] { return solver.minCut(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
