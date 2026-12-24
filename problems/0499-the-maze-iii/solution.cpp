// ============================================================
// LeetCode 499. 迷宫 III (The Maze III)
// 难度：困难    标签：深度优先搜索、广度优先搜索、图、数组、字符串、矩阵、最短路、Dijkstra 算法、堆（优先队列）、A* 搜索、Heuristic Search
// 链接：https://leetcode.cn/problems/the-maze-iii/
// ============================================================
// 用法：./lc run 499      编译并运行样例
//       ./lc bench 499    分析执行用时与内存消耗
//       ./lc show 499 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string findShortestWay(vector<vector<int>>& maze, vector<int>& ball, vector<int>& hole) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("499. 迷宫 III (The Maze III)");
    suite.add_manual("样例 1", "[[0,0,0,0,0],[1,1,0,0,1],[0,0,0,0,0],[0,1,0,0,1],[0,1,0,0,0]]\n[4,3]\n[0,1]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 0, 0, 0}, {1, 1, 0, 0, 1}, {0, 0, 0, 0, 0}, {0, 1, 0, 0, 1}, {0, 1, 0, 0, 0}};
        vector<int> ball = {4, 3};
        vector<int> hole = {0, 1};
        auto lc_result = lc::timed([&] { return solver.findShortestWay(maze, ball, hole); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[0,0,0,0,0],[1,1,0,0,1],[0,0,0,0,0],[0,1,0,0,1],[0,1,0,0,0]]\n[4,3]\n[3,0]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 0, 0, 0}, {1, 1, 0, 0, 1}, {0, 0, 0, 0, 0}, {0, 1, 0, 0, 1}, {0, 1, 0, 0, 0}};
        vector<int> ball = {4, 3};
        vector<int> hole = {3, 0};
        auto lc_result = lc::timed([&] { return solver.findShortestWay(maze, ball, hole); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[[0,0,0,0,0,0,0],[0,0,1,0,0,1,0],[0,0,0,0,1,0,0],[0,0,0,0,0,0,1]]\n[0,4]\n[3,5]", []() -> std::string {
        Solution solver;
        vector<vector<int>> maze = {{0, 0, 0, 0, 0, 0, 0}, {0, 0, 1, 0, 0, 1, 0}, {0, 0, 0, 0, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 1}};
        vector<int> ball = {0, 4};
        vector<int> hole = {3, 5};
        auto lc_result = lc::timed([&] { return solver.findShortestWay(maze, ball, hole); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
