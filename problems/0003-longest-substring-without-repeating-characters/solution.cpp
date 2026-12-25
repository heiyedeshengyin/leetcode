// ============================================================
// LeetCode 3. 无重复字符的最长子串 (Longest Substring Without Repeating Characters)
// 难度：中等    标签：哈希表、字符串、滑动窗口
// 链接：https://leetcode.cn/problems/longest-substring-without-repeating-characters/
// ============================================================
// 用法：./lc run 3      编译并运行样例
//       ./lc bench 3    分析执行用时与内存消耗
//       ./lc show 3 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int start = 0;
        int end = 0;
        int maxdelta = 0;
        unordered_map<char, int> map;
        for (int i = 0; i < s.size(); i++) {
            char ch = s.at(i);
            for (int j = start; j < end; j++) {
                if (ch == s.at(j)) {
                    start = j + 1;
                }
            }

            int delta = end - start + 1;
            if (delta > maxdelta) {
                maxdelta = delta;
            }
            end++;
        }

        return maxdelta;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("3. 无重复字符的最长子串 (Longest Substring Without Repeating Characters)");
    suite.add("样例 1", "s = \"abcabcbb\"", "3", []() -> std::string {
        Solution solver;
        auto s = "abcabcbb";
        auto lc_result = lc::timed([&] { return solver.lengthOfLongestSubstring(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"bbbbb\"", "1", []() -> std::string {
        Solution solver;
        auto s = "bbbbb";
        auto lc_result = lc::timed([&] { return solver.lengthOfLongestSubstring(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"pwwkew\"", "3", []() -> std::string {
        Solution solver;
        auto s = "pwwkew";
        auto lc_result = lc::timed([&] { return solver.lengthOfLongestSubstring(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
