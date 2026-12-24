// ============================================================
// LeetCode 233. 数字 1 的个数 (Number of Digit One)
// 难度：困难    标签：递归、数学、动态规划
// 链接：https://leetcode.cn/problems/number-of-digit-one/
// ============================================================
// 用法：./lc run 233      编译并运行样例
//       ./lc bench 233    分析执行用时与内存消耗
//       ./lc show 233 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countDigitOne(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("233. 数字 1 的个数 (Number of Digit One)");
    suite.add("样例 1", "n = 13", "6", []() -> std::string {
        Solution solver;
        auto n = 13;
        auto lc_result = lc::timed([&] { return solver.countDigitOne(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 0", "0", []() -> std::string {
        Solution solver;
        auto n = 0;
        auto lc_result = lc::timed([&] { return solver.countDigitOne(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
