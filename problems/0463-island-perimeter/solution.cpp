// ============================================================
// LeetCode 463. 岛屿的周长 (Island Perimeter)
// 难度：简单    标签：深度优先搜索、广度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/island-perimeter/
// ============================================================
// 用法：./lc run 463      编译并运行样例
//       ./lc bench 463    分析执行用时与内存消耗
//       ./lc show 463 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int islandPerimeter(vector<vector<int>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("463. 岛屿的周长 (Island Perimeter)");
    suite.add("样例 1", "grid = [[0,1,0,0],[1,1,1,0],[0,1,0,0],[1,1,0,0]]", "16", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}};
        auto lc_result = lc::timed([&] { return solver.islandPerimeter(grid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "grid = [[1]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{1}};
        auto lc_result = lc::timed([&] { return solver.islandPerimeter(grid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "grid = [[1,0]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{1, 0}};
        auto lc_result = lc::timed([&] { return solver.islandPerimeter(grid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
