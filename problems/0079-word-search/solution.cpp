// ============================================================
// LeetCode 79. 单词搜索 (Word Search)
// 难度：中等    标签：深度优先搜索、数组、字符串、回溯、矩阵
// 链接：https://leetcode.cn/problems/word-search/
// ============================================================
// 用法：./lc run 79      编译并运行样例
//       ./lc bench 79    分析执行用时与内存消耗
//       ./lc show 79 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("79. 单词搜索 (Word Search)");
    suite.add("样例 1", "board = [['A','B','C','E'],['S','F','C','S'],['A','D','E','E']], word = \"ABCCED\"", "true", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
        auto word = "ABCCED";
        auto lc_result = lc::timed([&] { return solver.exist(board, word); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "board = [['A','B','C','E'],['S','F','C','S'],['A','D','E','E']], word = \"SEE\"", "true", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
        auto word = "SEE";
        auto lc_result = lc::timed([&] { return solver.exist(board, word); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "board = [['A','B','C','E'],['S','F','C','S'],['A','D','E','E']], word = \"ABCB\"", "false", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
        auto word = "ABCB";
        auto lc_result = lc::timed([&] { return solver.exist(board, word); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
