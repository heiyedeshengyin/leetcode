// ============================================================
// LeetCode 439. 三元表达式解析器 (Ternary Expression Parser)
// 难度：中等    标签：栈、递归、字符串
// 链接：https://leetcode.cn/problems/ternary-expression-parser/
// ============================================================
// 用法：./lc run 439      编译并运行样例
//       ./lc bench 439    分析执行用时与内存消耗
//       ./lc show 439 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string parseTernary(string expression) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("439. 三元表达式解析器 (Ternary Expression Parser)");
    suite.add_manual("样例 1", "\"T?2:3\"", []() -> std::string {
        Solution solver;
        auto expression = "T?2:3";
        auto lc_result = lc::timed([&] { return solver.parseTernary(expression); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"F?1:T?4:5\"", []() -> std::string {
        Solution solver;
        auto expression = "F?1:T?4:5";
        auto lc_result = lc::timed([&] { return solver.parseTernary(expression); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "\"T?T?F:5:3\"", []() -> std::string {
        Solution solver;
        auto expression = "T?T?F:5:3";
        auto lc_result = lc::timed([&] { return solver.parseTernary(expression); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
