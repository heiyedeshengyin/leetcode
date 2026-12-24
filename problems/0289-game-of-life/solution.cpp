// ============================================================
// LeetCode 289. 生命游戏 (Game of Life)
// 难度：中等    标签：数组、矩阵、模拟
// 链接：https://leetcode.cn/problems/game-of-life/
// ============================================================
// 用法：./lc run 289      编译并运行样例
//       ./lc bench 289    分析执行用时与内存消耗
//       ./lc show 289 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("289. 生命游戏 (Game of Life)");
    suite.add("样例 1", "board = [[0,1,0],[0,0,1],[1,1,1],[0,0,0]]", "[[0,0,0],[1,0,1],[0,1,1],[0,1,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> board = {{0, 1, 0}, {0, 0, 1}, {1, 1, 1}, {0, 0, 0}};
        lc::timed([&] { solver.gameOfLife(board); });
        return lc::to_json(board);
    }, lc::Compare::Exact);
    suite.add("样例 2", "board = [[1,1],[1,0]]", "[[1,1],[1,1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> board = {{1, 1}, {1, 0}};
        lc::timed([&] { solver.gameOfLife(board); });
        return lc::to_json(board);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
