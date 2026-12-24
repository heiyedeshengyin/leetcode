// ============================================================
// LeetCode 309. 买卖股票的最佳时机含冷冻期 (Best Time to Buy and Sell Stock with Cooldown)
// 难度：中等    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-cooldown/
// ============================================================
// 用法：./lc run 309      编译并运行样例
//       ./lc bench 309    分析执行用时与内存消耗
//       ./lc show 309 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("309. 买卖股票的最佳时机含冷冻期 (Best Time to Buy and Sell Stock with Cooldown)");
    suite.add("样例 1", "prices = [1,2,3,0,2]", "3", []() -> std::string {
        Solution solver;
        vector<int> prices = {1, 2, 3, 0, 2};
        auto lc_result = lc::timed([&] { return solver.maxProfit(prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "prices = [1]", "0", []() -> std::string {
        Solution solver;
        vector<int> prices = {1};
        auto lc_result = lc::timed([&] { return solver.maxProfit(prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
