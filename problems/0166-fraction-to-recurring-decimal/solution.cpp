// ============================================================
// LeetCode 166. 分数到小数 (Fraction to Recurring Decimal)
// 难度：中等    标签：哈希表、数学、字符串
// 链接：https://leetcode.cn/problems/fraction-to-recurring-decimal/
// ============================================================
// 用法：./lc run 166      编译并运行样例
//       ./lc bench 166    分析执行用时与内存消耗
//       ./lc show 166 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("166. 分数到小数 (Fraction to Recurring Decimal)");
    suite.add_manual("样例 1", "numerator = 1, denominator = 2", []() -> std::string {
        Solution solver;
        auto numerator = 1;
        auto denominator = 2;
        auto lc_result = lc::timed([&] { return solver.fractionToDecimal(numerator, denominator); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "numerator = 2, denominator = 1", []() -> std::string {
        Solution solver;
        auto numerator = 2;
        auto denominator = 1;
        auto lc_result = lc::timed([&] { return solver.fractionToDecimal(numerator, denominator); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "numerator = 4, denominator = 333", []() -> std::string {
        Solution solver;
        auto numerator = 4;
        auto denominator = 333;
        auto lc_result = lc::timed([&] { return solver.fractionToDecimal(numerator, denominator); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
