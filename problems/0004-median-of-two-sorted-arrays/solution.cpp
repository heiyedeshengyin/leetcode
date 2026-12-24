// ============================================================
// LeetCode 4. 寻找两个正序数组的中位数 (Median of Two Sorted Arrays)
// 难度：困难    标签：数组、二分查找、分治
// 链接：https://leetcode.cn/problems/median-of-two-sorted-arrays/
// ============================================================
// 用法：./lc run 4      编译并运行样例
//       ./lc bench 4    分析执行用时与内存消耗
//       ./lc show 4 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：浮点结果默认按 1e-5 容差比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // TODO(leetcode): 在这里写你的解法
        return 0.0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("4. 寻找两个正序数组的中位数 (Median of Two Sorted Arrays)");
    suite.add("样例 1", "nums1 = [1,3], nums2 = [2]", "2.0", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 3};
        vector<int> nums2 = {2};
        auto lc_result = lc::timed([&] { return solver.findMedianSortedArrays(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 2", "nums1 = [1,2], nums2 = [3,4]", "2.5", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 2};
        vector<int> nums2 = {3, 4};
        auto lc_result = lc::timed([&] { return solver.findMedianSortedArrays(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    return suite.run(argc, argv);
}
