// ============================================================
// LeetCode 419. 棋盘上的战舰 (Battleships in a Board)
// 难度：中等    标签：深度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/battleships-in-a-board/
// ============================================================
// 用法：./lc run 419      编译并运行样例
//       ./lc bench 419    分析执行用时与内存消耗
//       ./lc show 419 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countBattleships(vector<vector<char>>& board) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("419. 棋盘上的战舰 (Battleships in a Board)");
    suite.add("样例 1", "board = [[\"X\",\".\",\".\",\"X\"],[\".\",\".\",\".\",\"X\"],[\".\",\".\",\".\",\"X\"]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'X', '.', '.', 'X'}, {'.', '.', '.', 'X'}, {'.', '.', '.', 'X'}};
        auto lc_result = lc::timed([&] { return solver.countBattleships(board); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "board = [[\".\"]]", "0", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'.'}};
        auto lc_result = lc::timed([&] { return solver.countBattleships(board); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
