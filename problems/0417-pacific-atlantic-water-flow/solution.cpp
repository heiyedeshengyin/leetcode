// ============================================================
// LeetCode 417. 太平洋大西洋水流问题 (Pacific Atlantic Water Flow)
// 难度：中等    标签：深度优先搜索、广度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/pacific-atlantic-water-flow/
// ============================================================
// 用法：./lc run 417      编译并运行样例
//       ./lc bench 417    分析执行用时与内存消耗
//       ./lc show 417 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("417. 太平洋大西洋水流问题 (Pacific Atlantic Water Flow)");
    suite.add("样例 1", "heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]", "[[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> heights = {{1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4}};
        auto lc_result = lc::timed([&] { return solver.pacificAtlantic(heights); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "heights = [[1]]", "[[0,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> heights = {{1}};
        auto lc_result = lc::timed([&] { return solver.pacificAtlantic(heights); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
