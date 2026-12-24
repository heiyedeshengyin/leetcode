// ============================================================
// LeetCode 494. 目标和 (Target Sum)
// 难度：中等    标签：数组、动态规划、回溯、背包问题、0-1 背包
// 链接：https://leetcode.cn/problems/target-sum/
// ============================================================
// 用法：./lc run 494      编译并运行样例
//       ./lc bench 494    分析执行用时与内存消耗
//       ./lc show 494 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("494. 目标和 (Target Sum)");
    suite.add("样例 1", "nums = [1,1,1,1,1], target = 3", "5", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 1, 1, 1};
        auto target = 3;
        auto lc_result = lc::timed([&] { return solver.findTargetSumWays(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1], target = 1", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto target = 1;
        auto lc_result = lc::timed([&] { return solver.findTargetSumWays(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
