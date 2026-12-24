// ============================================================
// LeetCode 212. 单词搜索 II (Word Search II)
// 难度：困难    标签：字典树、数组、字符串、回溯、矩阵
// 链接：https://leetcode.cn/problems/word-search-ii/
// ============================================================
// 用法：./lc run 212      编译并运行样例
//       ./lc bench 212    分析执行用时与内存消耗
//       ./lc show 212 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("212. 单词搜索 II (Word Search II)");
    suite.add("样例 1", "board = [[\"o\",\"a\",\"a\",\"n\"],[\"e\",\"t\",\"a\",\"e\"],[\"i\",\"h\",\"k\",\"r\"],[\"i\",\"f\",\"l\",\"v\"]], words = [\"oath\",\"pea\",\"eat\",\"rain\"]", "[\"eat\",\"oath\"]", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'}, {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}};
        vector<string> words = {"oath", "pea", "eat", "rain"};
        auto lc_result = lc::timed([&] { return solver.findWords(board, words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "board = [[\"a\",\"b\"],[\"c\",\"d\"]], words = [\"abcb\"]", "[]", []() -> std::string {
        Solution solver;
        vector<vector<char>> board = {{'a', 'b'}, {'c', 'd'}};
        vector<string> words = {"abcb"};
        auto lc_result = lc::timed([&] { return solver.findWords(board, words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
