// ============================================================
// LeetCode 343. 整数拆分 (Integer Break)
// 难度：中等    标签：数学、动态规划
// 链接：https://leetcode.cn/problems/integer-break/
// ============================================================
// 用法：./lc run 343      编译并运行样例
//       ./lc bench 343    分析执行用时与内存消耗
//       ./lc show 343 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int integerBreak(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("343. 整数拆分 (Integer Break)");
    suite.add("样例 1", "n = 2", "1", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.integerBreak(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 10", "36", []() -> std::string {
        Solution solver;
        auto n = 10;
        auto lc_result = lc::timed([&] { return solver.integerBreak(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
