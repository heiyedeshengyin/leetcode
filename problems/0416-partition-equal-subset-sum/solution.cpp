// ============================================================
// LeetCode 416. 分割等和子集 (Partition Equal Subset Sum)
// 难度：中等    标签：数组、动态规划、背包问题、0-1 背包
// 链接：https://leetcode.cn/problems/partition-equal-subset-sum/
// ============================================================
// 用法：./lc run 416      编译并运行样例
//       ./lc bench 416    分析执行用时与内存消耗
//       ./lc show 416 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("416. 分割等和子集 (Partition Equal Subset Sum)");
    suite.add("样例 1", "nums = [1,5,11,5]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 11, 5};
        auto lc_result = lc::timed([&] { return solver.canPartition(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,2,3,5]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 5};
        auto lc_result = lc::timed([&] { return solver.canPartition(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
