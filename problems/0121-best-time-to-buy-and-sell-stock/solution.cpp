// ============================================================
// LeetCode 121. 买卖股票的最佳时机 (Best Time to Buy and Sell Stock)
// 难度：简单    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/
// ============================================================
// 用法：./lc run 121      编译并运行样例
//       ./lc bench 121    分析执行用时与内存消耗
//       ./lc show 121 --statement   查看本地题面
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
    lc::TestSuite suite("121. 买卖股票的最佳时机 (Best Time to Buy and Sell Stock)");
    suite.add("样例 1", "[7,1,5,3,6,4]", "5", []() -> std::string {
        Solution solver;
        vector<int> prices = {7, 1, 5, 3, 6, 4};
        auto lc_result = lc::timed([&] { return solver.maxProfit(prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "prices = [7,6,4,3,1]", "0", []() -> std::string {
        Solution solver;
        vector<int> prices = {7, 6, 4, 3, 1};
        auto lc_result = lc::timed([&] { return solver.maxProfit(prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
