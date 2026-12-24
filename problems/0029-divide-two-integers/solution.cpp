// ============================================================
// LeetCode 29. 两数相除 (Divide Two Integers)
// 难度：中等    标签：位运算、数学
// 链接：https://leetcode.cn/problems/divide-two-integers/
// ============================================================
// 用法：./lc run 29      编译并运行样例
//       ./lc bench 29    分析执行用时与内存消耗
//       ./lc show 29 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int divide(int dividend, int divisor) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("29. 两数相除 (Divide Two Integers)");
    suite.add("样例 1", "dividend = 10, divisor = 3", "3", []() -> std::string {
        Solution solver;
        auto dividend = 10;
        auto divisor = 3;
        auto lc_result = lc::timed([&] { return solver.divide(dividend, divisor); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "dividend = 7, divisor = -3", "-2", []() -> std::string {
        Solution solver;
        auto dividend = 7;
        auto divisor = -3;
        auto lc_result = lc::timed([&] { return solver.divide(dividend, divisor); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
