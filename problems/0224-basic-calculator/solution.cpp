// ============================================================
// LeetCode 224. 基本计算器 (Basic Calculator)
// 难度：困难    标签：栈、递归、数学、字符串
// 链接：https://leetcode.cn/problems/basic-calculator/
// ============================================================
// 用法：./lc run 224      编译并运行样例
//       ./lc bench 224    分析执行用时与内存消耗
//       ./lc show 224 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int calculate(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("224. 基本计算器 (Basic Calculator)");
    suite.add("样例 1", "s = \"1 + 1\"", "2", []() -> std::string {
        Solution solver;
        auto s = "1 + 1";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \" 2-1 + 2 \"", "3", []() -> std::string {
        Solution solver;
        auto s = " 2-1 + 2 ";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"(1+(4+5+2)-3)+(6+8)\"", "23", []() -> std::string {
        Solution solver;
        auto s = "(1+(4+5+2)-3)+(6+8)";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
