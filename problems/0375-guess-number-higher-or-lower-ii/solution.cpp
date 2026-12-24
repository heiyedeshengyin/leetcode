// ============================================================
// LeetCode 375. 猜数字大小 II (Guess Number Higher or Lower II)
// 难度：中等    标签：极小化极大、数学、动态规划、博弈
// 链接：https://leetcode.cn/problems/guess-number-higher-or-lower-ii/
// ============================================================
// 用法：./lc run 375      编译并运行样例
//       ./lc bench 375    分析执行用时与内存消耗
//       ./lc show 375 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int getMoneyAmount(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("375. 猜数字大小 II (Guess Number Higher or Lower II)");
    suite.add("样例 1", "n = 10", "16", []() -> std::string {
        Solution solver;
        auto n = 10;
        auto lc_result = lc::timed([&] { return solver.getMoneyAmount(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 1", "0", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.getMoneyAmount(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 2", "1", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.getMoneyAmount(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
