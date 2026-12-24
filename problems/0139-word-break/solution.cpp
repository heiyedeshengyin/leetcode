// ============================================================
// LeetCode 139. 单词拆分 (Word Break)
// 难度：中等    标签：字典树、记忆化、数组、哈希表、字符串、动态规划、Brute-Force Search
// 链接：https://leetcode.cn/problems/word-break/
// ============================================================
// 用法：./lc run 139      编译并运行样例
//       ./lc bench 139    分析执行用时与内存消耗
//       ./lc show 139 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("139. 单词拆分 (Word Break)");
    suite.add("样例 1", "s = \"leetcode\", wordDict = [\"leet\", \"code\"]", "true", []() -> std::string {
        Solution solver;
        auto s = "leetcode";
        vector<string> wordDict = {"leet", "code"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"applepenapple\", wordDict = [\"apple\", \"pen\"]", "true", []() -> std::string {
        Solution solver;
        auto s = "applepenapple";
        vector<string> wordDict = {"apple", "pen"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"catsandog\", wordDict = [\"cats\", \"dog\", \"sand\", \"and\", \"cat\"]", "false", []() -> std::string {
        Solution solver;
        auto s = "catsandog";
        vector<string> wordDict = {"cats", "dog", "sand", "and", "cat"};
        auto lc_result = lc::timed([&] { return solver.wordBreak(s, wordDict); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
