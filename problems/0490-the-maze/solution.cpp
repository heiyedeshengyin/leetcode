// ============================================================
// LeetCode 490. 迷宫 (The Maze)
// 难度：中等    标签：深度优先搜索、广度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/the-maze/
// ============================================================
// 用法：./lc run 490      编译并运行样例
//       ./lc bench 490    分析执行用时与内存消耗
//       ./lc show 490 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool hasPath(vector<vector<int>>& maze, vector<int>& start, vector<int>& destination) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("490. 迷宫 (The Maze)");
    suite.add_manual("样例 1", "[[0,0,1,0,0],[0,0,0,0,0],[0,0,0,1,0],[1,1,0,1,1],[0,0,0,0,0]]\n[0,4]\n[4,4]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 1, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 1, 0}, {1, 1, 0, 1, 1}, {0, 0, 0, 0, 0}};
        vector<int> start = {0, 4};
        vector<int> destination = {4, 4};
        auto lc_result = lc::timed([&] { return solver.hasPath(maze, start, destination); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[0,0,1,0,0],[0,0,0,0,0],[0,0,0,1,0],[1,1,0,1,1],[0,0,0,0,0]]\n[0,4]\n[3,2]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 1, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 1, 0}, {1, 1, 0, 1, 1}, {0, 0, 0, 0, 0}};
        vector<int> start = {0, 4};
        vector<int> destination = {3, 2};
        auto lc_result = lc::timed([&] { return solver.hasPath(maze, start, destination); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[[0,0,0,0,0],[1,1,0,0,1],[0,0,0,0,0],[0,1,0,0,1],[0,1,0,0,0]]\n[4,3]\n[0,1]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 0, 0, 0}, {1, 1, 0, 0, 1}, {0, 0, 0, 0, 0}, {0, 1, 0, 0, 1}, {0, 1, 0, 0, 0}};
        vector<int> start = {4, 3};
        vector<int> destination = {0, 1};
        auto lc_result = lc::timed([&] { return solver.hasPath(maze, start, destination); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
