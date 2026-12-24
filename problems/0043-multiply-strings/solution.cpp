// ============================================================
// LeetCode 43. 字符串相乘 (Multiply Strings)
// 难度：中等    标签：数学、字符串、模拟
// 链接：https://leetcode.cn/problems/multiply-strings/
// ============================================================
// 用法：./lc run 43      编译并运行样例
//       ./lc bench 43    分析执行用时与内存消耗
//       ./lc show 43 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string multiply(string num1, string num2) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("43. 字符串相乘 (Multiply Strings)");
    suite.add("样例 1", "num1 = \"2\", num2 = \"3\"", "\"6\"", []() -> std::string {
        Solution solver;
        auto num1 = "2";
        auto num2 = "3";
        auto lc_result = lc::timed([&] { return solver.multiply(num1, num2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num1 = \"123\", num2 = \"456\"", "\"56088\"", []() -> std::string {
        Solution solver;
        auto num1 = "123";
        auto num2 = "456";
        auto lc_result = lc::timed([&] { return solver.multiply(num1, num2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
