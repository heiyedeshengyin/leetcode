// ============================================================
// LeetCode 20. 有效的括号 (Valid Parentheses)
// 难度：简单    标签：栈、字符串、括号序列
// 链接：https://leetcode.cn/problems/valid-parentheses/
// ============================================================
// 用法：./lc run 20      编译并运行样例
//       ./lc bench 20    分析执行用时与内存消耗
//       ./lc show 20 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isValid(string s) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("20. 有效的括号 (Valid Parentheses)");
    suite.add("样例 1", "s = \"()\"", "true", []() -> std::string {
        Solution solver;
        auto s = "()";
        auto lc_result = lc::timed([&] { return solver.isValid(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"()[]{}\"", "true", []() -> std::string {
        Solution solver;
        auto s = "()[]{}";
        auto lc_result = lc::timed([&] { return solver.isValid(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"(]\"", "false", []() -> std::string {
        Solution solver;
        auto s = "(]";
        auto lc_result = lc::timed([&] { return solver.isValid(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "s = \"([])\"", "true", []() -> std::string {
        Solution solver;
        auto s = "([])";
        auto lc_result = lc::timed([&] { return solver.isValid(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 5", "s = \"([)]\"", "false", []() -> std::string {
        Solution solver;
        auto s = "([)]";
        auto lc_result = lc::timed([&] { return solver.isValid(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
