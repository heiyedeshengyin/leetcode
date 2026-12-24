// ============================================================
// LeetCode 377. 组合总和 Ⅳ (Combination Sum IV)
// 难度：中等    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/combination-sum-iv/
// ============================================================
// 用法：./lc run 377      编译并运行样例
//       ./lc bench 377    分析执行用时与内存消耗
//       ./lc show 377 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int combinationSum4(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("377. 组合总和 Ⅳ (Combination Sum IV)");
    suite.add("样例 1", "nums = [1,2,3], target = 4", "7", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        auto target = 4;
        auto lc_result = lc::timed([&] { return solver.combinationSum4(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [9], target = 3", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {9};
        auto target = 3;
        auto lc_result = lc::timed([&] { return solver.combinationSum4(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
