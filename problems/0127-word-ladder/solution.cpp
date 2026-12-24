// ============================================================
// LeetCode 127. 单词接龙 (Word Ladder)
// 难度：困难    标签：广度优先搜索、哈希表、字符串、双向搜索
// 链接：https://leetcode.cn/problems/word-ladder/
// ============================================================
// 用法：./lc run 127      编译并运行样例
//       ./lc bench 127    分析执行用时与内存消耗
//       ./lc show 127 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("127. 单词接龙 (Word Ladder)");
    suite.add("样例 1", "beginWord = \"hit\", endWord = \"cog\", wordList = [\"hot\",\"dot\",\"dog\",\"lot\",\"log\",\"cog\"]", "5", []() -> std::string {
        Solution solver;
        auto beginWord = "hit";
        auto endWord = "cog";
        vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};
        auto lc_result = lc::timed([&] { return solver.ladderLength(beginWord, endWord, wordList); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "beginWord = \"hit\", endWord = \"cog\", wordList = [\"hot\",\"dot\",\"dog\",\"lot\",\"log\"]", "0", []() -> std::string {
        Solution solver;
        auto beginWord = "hit";
        auto endWord = "cog";
        vector<string> wordList = {"hot", "dot", "dog", "lot", "log"};
        auto lc_result = lc::timed([&] { return solver.ladderLength(beginWord, endWord, wordList); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
