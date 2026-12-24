// ============================================================
// LeetCode 188. 买卖股票的最佳时机 IV (Best Time to Buy and Sell Stock IV)
// 难度：困难    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iv/
// ============================================================
// 用法：./lc run 188      编译并运行样例
//       ./lc bench 188    分析执行用时与内存消耗
//       ./lc show 188 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("188. 买卖股票的最佳时机 IV (Best Time to Buy and Sell Stock IV)");
    suite.add("样例 1", "k = 2, prices = [2,4,1]", "2", []() -> std::string {
        Solution solver;
        auto k = 2;
        vector<int> prices = {2, 4, 1};
        auto lc_result = lc::timed([&] { return solver.maxProfit(k, prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "k = 2, prices = [3,2,6,5,0,3]", "7", []() -> std::string {
        Solution solver;
        auto k = 2;
        vector<int> prices = {3, 2, 6, 5, 0, 3};
        auto lc_result = lc::timed([&] { return solver.maxProfit(k, prices); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
