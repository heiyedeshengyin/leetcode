// ============================================================
// LeetCode 316. 去除重复字母 (Remove Duplicate Letters)
// 难度：中等    标签：栈、贪心、字符串、单调栈
// 链接：https://leetcode.cn/problems/remove-duplicate-letters/
// ============================================================
// 用法：./lc run 316      编译并运行样例
//       ./lc bench 316    分析执行用时与内存消耗
//       ./lc show 316 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string removeDuplicateLetters(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("316. 去除重复字母 (Remove Duplicate Letters)");
    suite.add("样例 1", "s = \"bcabc\"", "\"abc\"", []() -> std::string {
        Solution solver;
        auto s = "bcabc";
        auto lc_result = lc::timed([&] { return solver.removeDuplicateLetters(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"cbacdcbc\"", "\"acdb\"", []() -> std::string {
        Solution solver;
        auto s = "cbacdcbc";
        auto lc_result = lc::timed([&] { return solver.removeDuplicateLetters(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
