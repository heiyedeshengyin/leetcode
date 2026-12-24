// ============================================================
// LeetCode 334. 递增的三元子序列 (Increasing Triplet Subsequence)
// 难度：中等    标签：贪心、数组、最长上升子序列
// 链接：https://leetcode.cn/problems/increasing-triplet-subsequence/
// ============================================================
// 用法：./lc run 334      编译并运行样例
//       ./lc bench 334    分析执行用时与内存消耗
//       ./lc show 334 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("334. 递增的三元子序列 (Increasing Triplet Subsequence)");
    suite.add("样例 1", "nums = [1,2,3,4,5]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4, 5};
        auto lc_result = lc::timed([&] { return solver.increasingTriplet(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [5,4,3,2,1]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {5, 4, 3, 2, 1};
        auto lc_result = lc::timed([&] { return solver.increasingTriplet(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [2,1,5,0,4,6]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 1, 5, 0, 4, 6};
        auto lc_result = lc::timed([&] { return solver.increasingTriplet(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
