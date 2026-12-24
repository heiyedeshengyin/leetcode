// ============================================================
// LeetCode 140. 单词拆分 II (Word Break II)
// 难度：困难    标签：字典树、记忆化、数组、哈希表、字符串、动态规划、回溯
// 链接：https://leetcode.cn/problems/word-break-ii/
// ============================================================
// 用法：./lc run 140      编译并运行样例
//       ./lc bench 140    分析执行用时与内存消耗
//       ./lc show 140 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("140. 单词拆分 II (Word Break II)");
    suite.add("样例 1", "s = \"catsanddog\", wordDict = [\"cat\",\"cats\",\"and\",\"sand\",\"dog\"]", "[\"cats and dog\",\"cat sand dog\"]", []() -> std::string {
        Solution solver;
        auto s = "catsanddog";
        vector<string> wordDict = {"cat", "cats", "and", "sand", "dog"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "s = \"pineapplepenapple\", wordDict = [\"apple\",\"pen\",\"applepen\",\"pine\",\"pineapple\"]", "[\"pine apple pen apple\",\"pineapple pen apple\",\"pine applepen apple\"]", []() -> std::string {
        Solution solver;
        auto s = "pineapplepenapple";
        vector<string> wordDict = {"apple", "pen", "applepen", "pine", "pineapple"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "s = \"catsandog\", wordDict = [\"cats\",\"dog\",\"sand\",\"and\",\"cat\"]", "[]", []() -> std::string {
        Solution solver;
        auto s = "catsandog";
        vector<string> wordDict = {"cats", "dog", "sand", "and", "cat"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
