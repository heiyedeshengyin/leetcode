// ============================================================
// LeetCode 115. 不同的子序列 (Distinct Subsequences)
// 难度：困难    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/distinct-subsequences/
// ============================================================
// 用法：./lc run 115      编译并运行样例
//       ./lc bench 115    分析执行用时与内存消耗
//       ./lc show 115 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numDistinct(string s, string t) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("115. 不同的子序列 (Distinct Subsequences)");
    suite.add("样例 1", "s = \"rabbbit\", t = \"rabbit\"", "3", []() -> std::string {
        Solution solver;
        auto s = "rabbbit";
        auto t = "rabbit";
        auto lc_result = lc::timed([&] { return solver.numDistinct(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"babgbag\", t = \"bag\"", "5", []() -> std::string {
        Solution solver;
        auto s = "babgbag";
        auto t = "bag";
        auto lc_result = lc::timed([&] { return solver.numDistinct(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
