// ============================================================
// LeetCode 340. 至多包含 K 个不同字符的最长子串 (Longest Substring with At Most K Distinct Characters)
// 难度：中等    标签：哈希表、字符串、滑动窗口
// 链接：https://leetcode.cn/problems/longest-substring-with-at-most-k-distinct-characters/
// ============================================================
// 用法：./lc run 340      编译并运行样例
//       ./lc bench 340    分析执行用时与内存消耗
//       ./lc show 340 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int lengthOfLongestSubstringKDistinct(string s, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("340. 至多包含 K 个不同字符的最长子串 (Longest Substring with At Most K Distinct Characters)");
    suite.add_manual("样例 1", "\"eceba\"\n2", []() -> std::string {
        Solution solver;
        auto s = "eceba";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.lengthOfLongestSubstringKDistinct(s, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"aa\"\n1", []() -> std::string {
        Solution solver;
        auto s = "aa";
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.lengthOfLongestSubstringKDistinct(s, k); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
