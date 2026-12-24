// ============================================================
// LeetCode 282. 给表达式添加运算符 (Expression Add Operators)
// 难度：困难    标签：数学、字符串、回溯
// 链接：https://leetcode.cn/problems/expression-add-operators/
// ============================================================
// 用法：./lc run 282      编译并运行样例
//       ./lc bench 282    分析执行用时与内存消耗
//       ./lc show 282 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> addOperators(string num, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("282. 给表达式添加运算符 (Expression Add Operators)");
    suite.add("样例 1", "num = \"123\", target = 6", "[\"1+2+3\",\"1*2*3\"]", []() -> std::string {
        Solution solver;
        auto num = "123";
        auto target = 6;
        auto lc_result = lc::timed([&] { return solver.addOperators(num, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "num = \"232\", target = 8", "[\"2*3+2\",\"2+3*2\"]", []() -> std::string {
        Solution solver;
        auto num = "232";
        auto target = 8;
        auto lc_result = lc::timed([&] { return solver.addOperators(num, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "num = \"3456237490\", target = 9191", "[]", []() -> std::string {
        Solution solver;
        auto num = "3456237490";
        auto target = 9191;
        auto lc_result = lc::timed([&] { return solver.addOperators(num, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
