// ============================================================
// LeetCode 256. 粉刷房子 (Paint House)
// 难度：中等    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/paint-house/
// ============================================================
// 用法：./lc run 256      编译并运行样例
//       ./lc bench 256    分析执行用时与内存消耗
//       ./lc show 256 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minCost(vector<vector<int>>& costs) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("256. 粉刷房子 (Paint House)");
    suite.add_manual("样例 1", "[[17,2,17],[16,16,5],[14,3,19]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> costs = {{17, 2, 17}, {16, 16, 5}, {14, 3, 19}};
        auto lc_result = lc::timed([&] { return solver.minCost(costs); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[7,6,2]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> costs = {{7, 6, 2}};
        auto lc_result = lc::timed([&] { return solver.minCost(costs); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
