// ============================================================
// LeetCode 34. 在排序数组中查找元素的第一个和最后一个位置 (Find First and Last Position of Element in Sorted Array)
// 难度：中等    标签：数组、二分查找
// 链接：https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/
// ============================================================
// 用法：./lc run 34      编译并运行样例
//       ./lc bench 34    分析执行用时与内存消耗
//       ./lc show 34 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("34. 在排序数组中查找元素的第一个和最后一个位置 (Find First and Last Position of Element in Sorted Array)");
    suite.add("样例 1", "nums = [5,7,7,8,8,10], target = 8", "[3,4]", []() -> std::string {
        Solution solver;
        vector<int> nums = {5, 7, 7, 8, 8, 10};
        auto target = 8;
        auto lc_result = lc::timed([&] { return solver.searchRange(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [5,7,7,8,8,10], target = 6", "[-1,-1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {5, 7, 7, 8, 8, 10};
        auto target = 6;
        auto lc_result = lc::timed([&] { return solver.searchRange(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [], target = 0", "[-1,-1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {};
        auto target = 0;
        auto lc_result = lc::timed([&] { return solver.searchRange(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
