// ============================================================
// LeetCode 395. 至少有 K 个重复字符的最长子串 (Longest Substring with At Least K Repeating Characters)
// 难度：中等    标签：哈希表、字符串、分治、滑动窗口
// 链接：https://leetcode.cn/problems/longest-substring-with-at-least-k-repeating-characters/
// ============================================================
// 用法：./lc run 395      编译并运行样例
//       ./lc bench 395    分析执行用时与内存消耗
//       ./lc show 395 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int longestSubstring(string s, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("395. 至少有 K 个重复字符的最长子串 (Longest Substring with At Least K Repeating Characters)");
    suite.add("样例 1", "s = \"aaabb\", k = 3", "3", []() -> std::string {
        Solution solver;
        auto s = "aaabb";
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.longestSubstring(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"ababbc\", k = 2", "5", []() -> std::string {
        Solution solver;
        auto s = "ababbc";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.longestSubstring(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
