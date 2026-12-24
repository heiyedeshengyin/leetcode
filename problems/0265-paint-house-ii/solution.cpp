// ============================================================
// LeetCode 265. 粉刷房子 II (Paint House II)
// 难度：困难    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/paint-house-ii/
// ============================================================
// 用法：./lc run 265      编译并运行样例
//       ./lc bench 265    分析执行用时与内存消耗
//       ./lc show 265 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minCostII(vector<vector<int>>& costs) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("265. 粉刷房子 II (Paint House II)");
    suite.add_manual("样例 1", "[[1,5,3],[2,9,4]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> costs = {{1, 5, 3}, {2, 9, 4}};
        auto lc_result = lc::timed([&] { return solver.minCostII(costs); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[1,3],[2,4]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> costs = {{1, 3}, {2, 4}};
        auto lc_result = lc::timed([&] { return solver.minCostII(costs); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
