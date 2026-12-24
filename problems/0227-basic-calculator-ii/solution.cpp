// ============================================================
// LeetCode 227. 基本计算器 II (Basic Calculator II)
// 难度：中等    标签：栈、数学、字符串
// 链接：https://leetcode.cn/problems/basic-calculator-ii/
// ============================================================
// 用法：./lc run 227      编译并运行样例
//       ./lc bench 227    分析执行用时与内存消耗
//       ./lc show 227 --statement   查看本地题面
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
    lc::TestSuite suite("227. 基本计算器 II (Basic Calculator II)");
    suite.add("样例 1", "s = \"3+2*2\"", "7", []() -> std::string {
        Solution solver;
        auto s = "3+2*2";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \" 3/2 \"", "1", []() -> std::string {
        Solution solver;
        auto s = " 3/2 ";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \" 3+5 / 2 \"", "5", []() -> std::string {
        Solution solver;
        auto s = " 3+5 / 2 ";
        auto lc_result = lc::timed([&] { return solver.calculate(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
