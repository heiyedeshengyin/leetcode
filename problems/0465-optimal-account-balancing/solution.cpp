// ============================================================
// LeetCode 465. 最优账单平衡 (Optimal Account Balancing)
// 难度：困难    标签：位运算、数组、动态规划、回溯、位掩码
// 链接：https://leetcode.cn/problems/optimal-account-balancing/
// ============================================================
// 用法：./lc run 465      编译并运行样例
//       ./lc bench 465    分析执行用时与内存消耗
//       ./lc show 465 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minTransfers(vector<vector<int>>& transactions) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("465. 最优账单平衡 (Optimal Account Balancing)");
    suite.add_manual("样例 1", "[[0,1,10],[2,0,5]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> transactions = {{0, 1, 10}, {2, 0, 5}};
        auto lc_result = lc::timed([&] { return solver.minTransfers(transactions); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[0,1,10],[1,0,1],[1,2,5],[2,0,5]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> transactions = {{0, 1, 10}, {1, 0, 1}, {1, 2, 5}, {2, 0, 5}};
        auto lc_result = lc::timed([&] { return solver.minTransfers(transactions); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
