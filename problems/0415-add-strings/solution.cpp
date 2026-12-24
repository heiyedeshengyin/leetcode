// ============================================================
// LeetCode 415. 字符串相加 (Add Strings)
// 难度：简单    标签：数学、字符串、模拟
// 链接：https://leetcode.cn/problems/add-strings/
// ============================================================
// 用法：./lc run 415      编译并运行样例
//       ./lc bench 415    分析执行用时与内存消耗
//       ./lc show 415 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string addStrings(string num1, string num2) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("415. 字符串相加 (Add Strings)");
    suite.add("样例 1", "num1 = \"11\", num2 = \"123\"", "\"134\"", []() -> std::string {
        Solution solver;
        auto num1 = "11";
        auto num2 = "123";
        auto lc_result = lc::timed([&] { return solver.addStrings(num1, num2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num1 = \"456\", num2 = \"77\"", "\"533\"", []() -> std::string {
        Solution solver;
        auto num1 = "456";
        auto num2 = "77";
        auto lc_result = lc::timed([&] { return solver.addStrings(num1, num2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "num1 = \"0\", num2 = \"0\"", "\"0\"", []() -> std::string {
        Solution solver;
        auto num1 = "0";
        auto num2 = "0";
        auto lc_result = lc::timed([&] { return solver.addStrings(num1, num2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
