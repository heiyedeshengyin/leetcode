// ============================================================
// LeetCode 150. 逆波兰表达式求值 (Evaluate Reverse Polish Notation)
// 难度：中等    标签：栈、数组、数学
// 链接：https://leetcode.cn/problems/evaluate-reverse-polish-notation/
// ============================================================
// 用法：./lc run 150      编译并运行样例
//       ./lc bench 150    分析执行用时与内存消耗
//       ./lc show 150 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("150. 逆波兰表达式求值 (Evaluate Reverse Polish Notation)");
    suite.add("样例 1", "tokens = [\"2\",\"1\",\"+\",\"3\",\"*\"]", "9", []() -> std::string {
        Solution solver;
        vector<string> tokens = {"2", "1", "+", "3", "*"};
        auto lc_result = lc::timed([&] { return solver.evalRPN(tokens); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "tokens = [\"4\",\"13\",\"5\",\"/\",\"+\"]", "6", []() -> std::string {
        Solution solver;
        vector<string> tokens = {"4", "13", "5", "/", "+"};
        auto lc_result = lc::timed([&] { return solver.evalRPN(tokens); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "tokens = [\"10\",\"6\",\"9\",\"3\",\"+\",\"-11\",\"*\",\"/\",\"*\",\"17\",\"+\",\"5\",\"+\"]", "22", []() -> std::string {
        Solution solver;
        vector<string> tokens = {"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"};
        auto lc_result = lc::timed([&] { return solver.evalRPN(tokens); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
