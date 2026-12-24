// ============================================================
// LeetCode 88. 合并两个有序数组 (Merge Sorted Array)
// 难度：简单    标签：数组、双指针、排序
// 链接：https://leetcode.cn/problems/merge-sorted-array/
// ============================================================
// 用法：./lc run 88      编译并运行样例
//       ./lc bench 88    分析执行用时与内存消耗
//       ./lc show 88 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("88. 合并两个有序数组 (Merge Sorted Array)");
    suite.add("样例 1", "nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3", "[1,2,2,3,5,6]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 2, 3, 0, 0, 0};
        auto m = 3;
        vector<int> nums2 = {2, 5, 6};
        auto n = 3;
        lc::timed([&] { solver.merge(nums1, m, nums2, n); });
        return lc::to_json(nums1);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums1 = [1], m = 1, nums2 = [], n = 0", "[1]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1};
        auto m = 1;
        vector<int> nums2 = {};
        auto n = 0;
        lc::timed([&] { solver.merge(nums1, m, nums2, n); });
        return lc::to_json(nums1);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums1 = [0], m = 0, nums2 = [1], n = 1", "[1]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {0};
        auto m = 0;
        vector<int> nums2 = {1};
        auto n = 1;
        lc::timed([&] { solver.merge(nums1, m, nums2, n); });
        return lc::to_json(nums1);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
