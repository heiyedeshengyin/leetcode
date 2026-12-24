// ============================================================
// LeetCode 30. 串联所有单词的子串 (Substring with Concatenation of All Words)
// 难度：困难    标签：哈希表、字符串、滑动窗口
// 链接：https://leetcode.cn/problems/substring-with-concatenation-of-all-words/
// ============================================================
// 用法：./lc run 30      编译并运行样例
//       ./lc bench 30    分析执行用时与内存消耗
//       ./lc show 30 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("30. 串联所有单词的子串 (Substring with Concatenation of All Words)");
    suite.add("样例 1", "s = \"barfoothefoobarman\", words = [\"foo\",\"bar\"]", "[0,9]", []() -> std::string {
        Solution solver;
        auto s = "barfoothefoobarman";
        vector<string> words = {"foo", "bar"};
        auto lc_result = lc::timed([&] { return solver.findSubstring(s, words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "s = \"wordgoodgoodgoodbestword\", words = [\"word\",\"good\",\"best\",\"word\"]", "[]", []() -> std::string {
        Solution solver;
        auto s = "wordgoodgoodgoodbestword";
        vector<string> words = {"word", "good", "best", "word"};
        auto lc_result = lc::timed([&] { return solver.findSubstring(s, words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "s = \"barfoofoobarthefoobarman\", words = [\"bar\",\"foo\",\"the\"]", "[6,9,12]", []() -> std::string {
        Solution solver;
        auto s = "barfoofoobarthefoobarman";
        vector<string> words = {"bar", "foo", "the"};
        auto lc_result = lc::timed([&] { return solver.findSubstring(s, words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
