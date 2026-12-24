// ============================================================
// LeetCode 392. 判断子序列 (Is Subsequence)
// 难度：简单    标签：双指针、字符串、动态规划
// 链接：https://leetcode.cn/problems/is-subsequence/
// ============================================================
// 用法：./lc run 392      编译并运行样例
//       ./lc bench 392    分析执行用时与内存消耗
//       ./lc show 392 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isSubsequence(string s, string t) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("392. 判断子序列 (Is Subsequence)");
    suite.add("样例 1", "s = \"abc\", t = \"ahbgdc\"", "true", []() -> std::string {
        Solution solver;
        auto s = "abc";
        auto t = "ahbgdc";
        auto lc_result = lc::timed([&] { return solver.isSubsequence(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"axc\", t = \"ahbgdc\"", "false", []() -> std::string {
        Solution solver;
        auto s = "axc";
        auto t = "ahbgdc";
        auto lc_result = lc::timed([&] { return solver.isSubsequence(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
