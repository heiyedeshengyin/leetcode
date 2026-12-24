// ============================================================
// LeetCode 336. 回文对 (Palindrome Pairs)
// 难度：困难    标签：字典树、数组、哈希表、字符串、哈希函数
// 链接：https://leetcode.cn/problems/palindrome-pairs/
// ============================================================
// 用法：./lc run 336      编译并运行样例
//       ./lc bench 336    分析执行用时与内存消耗
//       ./lc show 336 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("336. 回文对 (Palindrome Pairs)");
    suite.add("样例 1", "words = [\"abcd\",\"dcba\",\"lls\",\"s\",\"sssll\"]", "[[0,1],[1,0],[3,2],[2,4]]", []() -> std::string {
        Solution solver;
        vector<string> words = {"abcd", "dcba", "lls", "s", "sssll"};
        auto lc_result = lc::timed([&] { return solver.palindromePairs(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "words = [\"bat\",\"tab\",\"cat\"]", "[[0,1],[1,0]]", []() -> std::string {
        Solution solver;
        vector<string> words = {"bat", "tab", "cat"};
        auto lc_result = lc::timed([&] { return solver.palindromePairs(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "words = [\"a\",\"\"]", "[[0,1],[1,0]]", []() -> std::string {
        Solution solver;
        vector<string> words = {"a", ""};
        auto lc_result = lc::timed([&] { return solver.palindromePairs(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
