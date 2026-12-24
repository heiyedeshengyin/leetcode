// ============================================================
// LeetCode 241. 为运算表达式设计优先级 (Different Ways to Add Parentheses)
// 难度：中等    标签：递归、记忆化、数学、字符串、动态规划、括号序列
// 链接：https://leetcode.cn/problems/different-ways-to-add-parentheses/
// ============================================================
// 用法：./lc run 241      编译并运行样例
//       ./lc bench 241    分析执行用时与内存消耗
//       ./lc show 241 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("241. 为运算表达式设计优先级 (Different Ways to Add Parentheses)");
    suite.add("样例 1", "expression = \"2-1-1\"", "[0,2]", []() -> std::string {
        Solution solver;
        auto expression = "2-1-1";
        auto lc_result = lc::timed([&] { return solver.diffWaysToCompute(expression); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "expression = \"2*3-4*5\"", "[-34,-14,-10,-10,10]", []() -> std::string {
        Solution solver;
        auto expression = "2*3-4*5";
        auto lc_result = lc::timed([&] { return solver.diffWaysToCompute(expression); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
