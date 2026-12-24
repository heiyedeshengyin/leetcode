// ============================================================
// LeetCode 376. 摆动序列 (Wiggle Subsequence)
// 难度：中等    标签：贪心、数组、动态规划
// 链接：https://leetcode.cn/problems/wiggle-subsequence/
// ============================================================
// 用法：./lc run 376      编译并运行样例
//       ./lc bench 376    分析执行用时与内存消耗
//       ./lc show 376 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("376. 摆动序列 (Wiggle Subsequence)");
    suite.add("样例 1", "nums = [1,7,4,9,2,5]", "6", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 7, 4, 9, 2, 5};
        auto lc_result = lc::timed([&] { return solver.wiggleMaxLength(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,17,5,10,13,15,10,5,16,8]", "7", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 17, 5, 10, 13, 15, 10, 5, 16, 8};
        auto lc_result = lc::timed([&] { return solver.wiggleMaxLength(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,2,3,4,5,6,7,8,9]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        auto lc_result = lc::timed([&] { return solver.wiggleMaxLength(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
