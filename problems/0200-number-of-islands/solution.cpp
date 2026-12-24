// ============================================================
// LeetCode 200. 岛屿数量 (Number of Islands)
// 难度：中等    标签：深度优先搜索、广度优先搜索、并查集、数组、矩阵
// 链接：https://leetcode.cn/problems/number-of-islands/
// ============================================================
// 用法：./lc run 200      编译并运行样例
//       ./lc bench 200    分析执行用时与内存消耗
//       ./lc show 200 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("200. 岛屿数量 (Number of Islands)");
    suite.add("样例 1", "grid = [\n['1','1','1','1','0'],\n['1','1','0','1','0'],\n['1','1','0','0','0'],\n['0','0','0','0','0']\n]", "1", []() -> std::string {
        Solution solver;
        vector<vector<char>> grid = {{'1', '1', '1', '1', '0'}, {'1', '1', '0', '1', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '0', '0', '0'}};
        auto lc_result = lc::timed([&] { return solver.numIslands(grid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "grid = [\n['1','1','0','0','0'],\n['1','1','0','0','0'],\n['0','0','1','0','0'],\n['0','0','0','1','1']\n]", "3", []() -> std::string {
        Solution solver;
        vector<vector<char>> grid = {{'1', '1', '0', '0', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '1', '0', '0'}, {'0', '0', '0', '1', '1'}};
        auto lc_result = lc::timed([&] { return solver.numIslands(grid); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
