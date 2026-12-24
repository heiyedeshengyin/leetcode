// ============================================================
// LeetCode 69. x 的平方根 (Sqrt(x))
// 难度：简单    标签：数学、二分查找、牛顿迭代法
// 链接：https://leetcode.cn/problems/sqrtx/
// ============================================================
// 用法：./lc run 69      编译并运行样例
//       ./lc bench 69    分析执行用时与内存消耗
//       ./lc show 69 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int mySqrt(int x) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("69. x 的平方根 (Sqrt(x))");
    suite.add("样例 1", "x = 4", "2", []() -> std::string {
        Solution solver;
        auto x = 4;
        auto lc_result = lc::timed([&] { return solver.mySqrt(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "x = 8", "2", []() -> std::string {
        Solution solver;
        auto x = 8;
        auto lc_result = lc::timed([&] { return solver.mySqrt(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
