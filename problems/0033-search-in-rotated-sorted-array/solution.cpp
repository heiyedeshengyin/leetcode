// ============================================================
// LeetCode 33. 搜索旋转排序数组 (Search in Rotated Sorted Array)
// 难度：中等    标签：数组、二分查找
// 链接：https://leetcode.cn/problems/search-in-rotated-sorted-array/
// ============================================================
// 用法：./lc run 33      编译并运行样例
//       ./lc bench 33    分析执行用时与内存消耗
//       ./lc show 33 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int search(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("33. 搜索旋转排序数组 (Search in Rotated Sorted Array)");
    suite.add("样例 1", "nums = [4,5,6,7,0,1,2], target = 0", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
        auto target = 0;
        auto lc_result = lc::timed([&] { return solver.search(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [4,5,6,7,0,1,2], target = 3", "-1", []() -> std::string {
        Solution solver;
        vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
        auto target = 3;
        auto lc_result = lc::timed([&] { return solver.search(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1], target = 0", "-1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto target = 0;
        auto lc_result = lc::timed([&] { return solver.search(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
