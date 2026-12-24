// ============================================================
// LeetCode 59. 螺旋矩阵 II (Spiral Matrix II)
// 难度：中等    标签：数组、矩阵、模拟
// 链接：https://leetcode.cn/problems/spiral-matrix-ii/
// ============================================================
// 用法：./lc run 59      编译并运行样例
//       ./lc bench 59    分析执行用时与内存消耗
//       ./lc show 59 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("59. 螺旋矩阵 II (Spiral Matrix II)");
    suite.add("样例 1", "n = 3", "[[1,2,3],[8,9,4],[7,6,5]]", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.generateMatrix(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 1", "[[1]]", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.generateMatrix(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
