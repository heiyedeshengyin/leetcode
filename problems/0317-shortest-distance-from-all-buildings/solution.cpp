// ============================================================
// LeetCode 317. 离建筑物最近的距离 (Shortest Distance from All Buildings)
// 难度：困难    标签：广度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/shortest-distance-from-all-buildings/
// ============================================================
// 用法：./lc run 317      编译并运行样例
//       ./lc bench 317    分析执行用时与内存消耗
//       ./lc show 317 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int shortestDistance(vector<vector<int>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("317. 离建筑物最近的距离 (Shortest Distance from All Buildings)");
    suite.add_manual("样例 1", "[[1,0,2,0,1],[0,0,0,0,0],[0,0,1,0,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{1, 0, 2, 0, 1}, {0, 0, 0, 0, 0}, {0, 0, 1, 0, 0}};
        auto lc_result = lc::timed([&] { return solver.shortestDistance(grid); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[1,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{1, 0}};
        auto lc_result = lc::timed([&] { return solver.shortestDistance(grid); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[[1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> grid = {{1}};
        auto lc_result = lc::timed([&] { return solver.shortestDistance(grid); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
