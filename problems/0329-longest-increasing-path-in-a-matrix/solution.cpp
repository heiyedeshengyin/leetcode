// ============================================================
// LeetCode 329. 矩阵中的最长递增路径 (Longest Increasing Path in a Matrix)
// 难度：困难    标签：深度优先搜索、广度优先搜索、图、拓扑排序、记忆化、数组、动态规划、有向无环图、矩阵
// 链接：https://leetcode.cn/problems/longest-increasing-path-in-a-matrix/
// ============================================================
// 用法：./lc run 329      编译并运行样例
//       ./lc bench 329    分析执行用时与内存消耗
//       ./lc show 329 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("329. 矩阵中的最长递增路径 (Longest Increasing Path in a Matrix)");
    suite.add("样例 1", "matrix = [[9,9,4],[6,6,8],[2,1,1]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{9, 9, 4}, {6, 6, 8}, {2, 1, 1}};
        auto lc_result = lc::timed([&] { return solver.longestIncreasingPath(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[3,4,5],[3,2,6],[2,2,1]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{3, 4, 5}, {3, 2, 6}, {2, 2, 1}};
        auto lc_result = lc::timed([&] { return solver.longestIncreasingPath(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "matrix = [[1]]", "1", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1}};
        auto lc_result = lc::timed([&] { return solver.longestIncreasingPath(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
