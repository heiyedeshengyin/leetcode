// ============================================================
// LeetCode 209. 长度最小的子数组 (Minimum Size Subarray Sum)
// 难度：中等    标签：数组、二分查找、前缀和、滑动窗口
// 链接：https://leetcode.cn/problems/minimum-size-subarray-sum/
// ============================================================
// 用法：./lc run 209      编译并运行样例
//       ./lc bench 209    分析执行用时与内存消耗
//       ./lc show 209 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("209. 长度最小的子数组 (Minimum Size Subarray Sum)");
    suite.add("样例 1", "target = 7, nums = [2,3,1,2,4,3]", "2", []() -> std::string {
        Solution solver;
        auto target = 7;
        vector<int> nums = {2, 3, 1, 2, 4, 3};
        auto lc_result = lc::timed([&] { return solver.minSubArrayLen(target, nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "target = 4, nums = [1,4,4]", "1", []() -> std::string {
        Solution solver;
        auto target = 4;
        vector<int> nums = {1, 4, 4};
        auto lc_result = lc::timed([&] { return solver.minSubArrayLen(target, nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "target = 11, nums = [1,1,1,1,1,1,1,1]", "0", []() -> std::string {
        Solution solver;
        auto target = 11;
        vector<int> nums = {1, 1, 1, 1, 1, 1, 1, 1};
        auto lc_result = lc::timed([&] { return solver.minSubArrayLen(target, nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
