// ============================================================
// LeetCode 322. 零钱兑换 (Coin Change)
// 难度：中等    标签：广度优先搜索、数组、动态规划、背包问题、完全背包
// 链接：https://leetcode.cn/problems/coin-change/
// ============================================================
// 用法：./lc run 322      编译并运行样例
//       ./lc bench 322    分析执行用时与内存消耗
//       ./lc show 322 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("322. 零钱兑换 (Coin Change)");
    suite.add("样例 1", "coins = [1, 2, 5], amount = 11", "3", []() -> std::string {
        Solution solver;
        vector<int> coins = {1, 2, 5};
        auto amount = 11;
        auto lc_result = lc::timed([&] { return solver.coinChange(coins, amount); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "coins = [2], amount = 3", "-1", []() -> std::string {
        Solution solver;
        vector<int> coins = {2};
        auto amount = 3;
        auto lc_result = lc::timed([&] { return solver.coinChange(coins, amount); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "coins = [1], amount = 0", "0", []() -> std::string {
        Solution solver;
        vector<int> coins = {1};
        auto amount = 0;
        auto lc_result = lc::timed([&] { return solver.coinChange(coins, amount); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
