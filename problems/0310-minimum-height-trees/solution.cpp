// ============================================================
// LeetCode 310. 最小高度树 (Minimum Height Trees)
// 难度：中等    标签：深度优先搜索、广度优先搜索、图、拓扑排序
// 链接：https://leetcode.cn/problems/minimum-height-trees/
// ============================================================
// 用法：./lc run 310      编译并运行样例
//       ./lc bench 310    分析执行用时与内存消耗
//       ./lc show 310 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("310. 最小高度树 (Minimum Height Trees)");
    suite.add("样例 1", "n = 4, edges = [[1,0],[1,2],[1,3]]", "[1]", []() -> std::string {
        Solution solver;
        auto n = 4;
        vector<vector<int>> edges = {{1, 0}, {1, 2}, {1, 3}};
        auto lc_result = lc::timed([&] { return solver.findMinHeightTrees(n, edges); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "n = 6, edges = [[3,0],[3,1],[3,2],[3,4],[5,4]]", "[3,4]", []() -> std::string {
        Solution solver;
        auto n = 6;
        vector<vector<int>> edges = {{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}};
        auto lc_result = lc::timed([&] { return solver.findMinHeightTrees(n, edges); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
