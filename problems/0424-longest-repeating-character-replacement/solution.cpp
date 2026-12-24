// ============================================================
// LeetCode 424. 替换后的最长重复字符 (Longest Repeating Character Replacement)
// 难度：中等    标签：哈希表、字符串、滑动窗口
// 链接：https://leetcode.cn/problems/longest-repeating-character-replacement/
// ============================================================
// 用法：./lc run 424      编译并运行样例
//       ./lc bench 424    分析执行用时与内存消耗
//       ./lc show 424 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int characterReplacement(string s, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("424. 替换后的最长重复字符 (Longest Repeating Character Replacement)");
    suite.add("样例 1", "s = \"ABAB\", k = 2", "4", []() -> std::string {
        Solution solver;
        auto s = "ABAB";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.characterReplacement(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"AABABBA\", k = 1", "4", []() -> std::string {
        Solution solver;
        auto s = "AABABBA";
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.characterReplacement(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
