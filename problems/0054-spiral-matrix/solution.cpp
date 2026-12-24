// ============================================================
// LeetCode 54. 螺旋矩阵 (Spiral Matrix)
// 难度：中等    标签：数组、矩阵、模拟
// 链接：https://leetcode.cn/problems/spiral-matrix/
// ============================================================
// 用法：./lc run 54      编译并运行样例
//       ./lc bench 54    分析执行用时与内存消耗
//       ./lc show 54 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("54. 螺旋矩阵 (Spiral Matrix)");
    suite.add("样例 1", "matrix = [[1,2,3],[4,5,6],[7,8,9]]", "[1,2,3,6,9,8,7,4,5]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        auto lc_result = lc::timed([&] { return solver.spiralOrder(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[1,2,3,4],[5,6,7,8],[9,10,11,12]]", "[1,2,3,4,8,12,11,10,9,5,6,7]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
        auto lc_result = lc::timed([&] { return solver.spiralOrder(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
