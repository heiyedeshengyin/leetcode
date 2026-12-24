// ============================================================
// LeetCode 365. 水壶问题 (Water and Jug Problem)
// 难度：中等    标签：深度优先搜索、广度优先搜索、数学、最大公约数、欧几里得算法、扩展欧几里得算法、裴蜀定理
// 链接：https://leetcode.cn/problems/water-and-jug-problem/
// ============================================================
// 用法：./lc run 365      编译并运行样例
//       ./lc bench 365    分析执行用时与内存消耗
//       ./lc show 365 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canMeasureWater(int x, int y, int target) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("365. 水壶问题 (Water and Jug Problem)");
    suite.add("样例 1", "x = 3,y = 5,target = 4", "true", []() -> std::string {
        Solution solver;
        auto x = 3;
        auto y = 5;
        auto target = 4;
        auto lc_result = lc::timed([&] { return solver.canMeasureWater(x, y, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "x = 2, y = 6, target = 5", "false", []() -> std::string {
        Solution solver;
        auto x = 2;
        auto y = 6;
        auto target = 5;
        auto lc_result = lc::timed([&] { return solver.canMeasureWater(x, y, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "x = 1, y = 2, target = 3", "true", []() -> std::string {
        Solution solver;
        auto x = 1;
        auto y = 2;
        auto target = 3;
        auto lc_result = lc::timed([&] { return solver.canMeasureWater(x, y, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
