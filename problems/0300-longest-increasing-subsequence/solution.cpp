// ============================================================
// LeetCode 300. 最长递增子序列 (Longest Increasing Subsequence)
// 难度：中等    标签：数组、二分查找、动态规划、最长上升子序列
// 链接：https://leetcode.cn/problems/longest-increasing-subsequence/
// ============================================================
// 用法：./lc run 300      编译并运行样例
//       ./lc bench 300    分析执行用时与内存消耗
//       ./lc show 300 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("300. 最长递增子序列 (Longest Increasing Subsequence)");
    suite.add("样例 1", "nums = [10,9,2,5,3,7,101,18]", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
        auto lc_result = lc::timed([&] { return solver.lengthOfLIS(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,1,0,3,2,3]", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1, 0, 3, 2, 3};
        auto lc_result = lc::timed([&] { return solver.lengthOfLIS(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [7,7,7,7,7,7,7]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {7, 7, 7, 7, 7, 7, 7};
        auto lc_result = lc::timed([&] { return solver.lengthOfLIS(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
