// ============================================================
// LeetCode 130. 被围绕的区域 (Surrounded Regions)
// 难度：中等    标签：深度优先搜索、广度优先搜索、并查集、数组、矩阵
// 链接：https://leetcode.cn/problems/surrounded-regions/
// ============================================================
// 用法：./lc run 130      编译并运行样例
//       ./lc bench 130    分析执行用时与内存消耗
//       ./lc show 130 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void solve(vector<vector<char>>& board) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("130. 被围绕的区域 (Surrounded Regions)");
    suite.add("样例 1", "board = [['X','X','X','X'],['X','O','O','X'],['X','X','O','X'],['X','O','X','X']]", "[[\"X\",\"X\",\"X\",\"X\"],[\"X\",\"X\",\"X\",\"X\"],[\"X\",\"X\",\"X\",\"X\"],[\"X\",\"O\",\"X\",\"X\"]]", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'X', 'X', 'X', 'X'}, {'X', 'O', 'O', 'X'}, {'X', 'X', 'O', 'X'}, {'X', 'O', 'X', 'X'}};
        lc::timed([&] { solver.solve(board); });
        return lc::to_json(board);
    }, lc::Compare::Exact);
    suite.add("样例 2", "board = [['X']]", "[[\"X\"]]", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'X'}};
        lc::timed([&] { solver.solve(board); });
        return lc::to_json(board);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
