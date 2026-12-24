// ============================================================
// LeetCode 357. 统计各位数字都不同的数字个数 (Count Numbers with Unique Digits)
// 难度：中等    标签：数学、动态规划、回溯
// 链接：https://leetcode.cn/problems/count-numbers-with-unique-digits/
// ============================================================
// 用法：./lc run 357      编译并运行样例
//       ./lc bench 357    分析执行用时与内存消耗
//       ./lc show 357 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countNumbersWithUniqueDigits(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("357. 统计各位数字都不同的数字个数 (Count Numbers with Unique Digits)");
    suite.add("样例 1", "n = 2", "91", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.countNumbersWithUniqueDigits(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 0", "1", []() -> std::string {
        Solution solver;
        auto n = 0;
        auto lc_result = lc::timed([&] { return solver.countNumbersWithUniqueDigits(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
