// ============================================================
// LeetCode 50. Pow(x, n)
// 难度：中等    标签：递归、数学
// 链接：https://leetcode.cn/problems/powx-n/
// ============================================================
// 用法：./lc run 50      编译并运行样例
//       ./lc bench 50    分析执行用时与内存消耗
//       ./lc show 50 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：浮点结果默认按 1e-5 容差比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    double myPow(double x, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0.0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("50. Pow(x, n)");
    suite.add("样例 1", "x = 2.00000, n = 10", "1024.0", []() -> std::string {
        Solution solver;
        auto x = 2.0;
        auto n = 10;
        auto lc_result = lc::timed([&] { return solver.myPow(x, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 2", "x = 2.10000, n = 3", "9.261", []() -> std::string {
        Solution solver;
        auto x = 2.1;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.myPow(x, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 3", "x = 2.00000, n = -2", "0.25", []() -> std::string {
        Solution solver;
        auto x = 2.0;
        auto n = -2;
        auto lc_result = lc::timed([&] { return solver.myPow(x, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    return suite.run(argc, argv);
}
