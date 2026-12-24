// ============================================================
// LeetCode 63. 不同路径 II (Unique Paths II)
// 难度：中等    标签：数组、动态规划、矩阵
// 链接：https://leetcode.cn/problems/unique-paths-ii/
// ============================================================
// 用法：./lc run 63      编译并运行样例
//       ./lc bench 63    分析执行用时与内存消耗
//       ./lc show 63 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("63. 不同路径 II (Unique Paths II)");
    suite.add("样例 1", "obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> obstacleGrid = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
        auto lc_result = lc::timed([&] { return solver.uniquePathsWithObstacles(obstacleGrid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "obstacleGrid = [[0,1],[0,0]]", "1", []() -> std::string {
        Solution solver;
        vector<vector<int>> obstacleGrid = {{0, 1}, {0, 0}};
        auto lc_result = lc::timed([&] { return solver.uniquePathsWithObstacles(obstacleGrid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
