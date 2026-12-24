// ============================================================
// LeetCode 459. 重复的子字符串 (Repeated Substring Pattern)
// 难度：简单    标签：字符串、字符串匹配、KMP 算法、扩展 KMP
// 链接：https://leetcode.cn/problems/repeated-substring-pattern/
// ============================================================
// 用法：./lc run 459      编译并运行样例
//       ./lc bench 459    分析执行用时与内存消耗
//       ./lc show 459 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("459. 重复的子字符串 (Repeated Substring Pattern)");
    suite.add("样例 1", "s = \"abab\"", "true", []() -> std::string {
        Solution solver;
        auto s = "abab";
        auto lc_result = lc::timed([&] { return solver.repeatedSubstringPattern(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"aba\"", "false", []() -> std::string {
        Solution solver;
        auto s = "aba";
        auto lc_result = lc::timed([&] { return solver.repeatedSubstringPattern(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"abcabcabcabc\"", "true", []() -> std::string {
        Solution solver;
        auto s = "abcabcabcabc";
        auto lc_result = lc::timed([&] { return solver.repeatedSubstringPattern(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
