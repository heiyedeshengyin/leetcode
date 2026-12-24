// ============================================================
// LeetCode 134. 加油站 (Gas Station)
// 难度：中等    标签：贪心、数组
// 链接：https://leetcode.cn/problems/gas-station/
// ============================================================
// 用法：./lc run 134      编译并运行样例
//       ./lc bench 134    分析执行用时与内存消耗
//       ./lc show 134 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("134. 加油站 (Gas Station)");
    suite.add("样例 1", "gas = [1,2,3,4,5], cost = [3,4,5,1,2]", "3", []() -> std::string {
        Solution solver;
        vector<int> gas = {1, 2, 3, 4, 5};
        vector<int> cost = {3, 4, 5, 1, 2};
        auto lc_result = lc::timed([&] { return solver.canCompleteCircuit(gas, cost); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "gas = [2,3,4], cost = [3,4,3]", "-1", []() -> std::string {
        Solution solver;
        vector<int> gas = {2, 3, 4};
        vector<int> cost = {3, 4, 3};
        auto lc_result = lc::timed([&] { return solver.canCompleteCircuit(gas, cost); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
