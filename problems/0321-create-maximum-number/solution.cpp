// ============================================================
// LeetCode 321. 拼接最大数 (Create Maximum Number)
// 难度：困难    标签：栈、贪心、数组、双指针、单调栈
// 链接：https://leetcode.cn/problems/create-maximum-number/
// ============================================================
// 用法：./lc run 321      编译并运行样例
//       ./lc bench 321    分析执行用时与内存消耗
//       ./lc show 321 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("321. 拼接最大数 (Create Maximum Number)");
    suite.add("样例 1", "nums1 = [3,4,6,5], nums2 = [9,1,2,5,8,3], k = 5", "[9,8,6,5,3]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {3, 4, 6, 5};
        vector<int> nums2 = {9, 1, 2, 5, 8, 3};
        auto k = 5;
        auto lc_result = lc::timed([&] { return solver.maxNumber(nums1, nums2, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums1 = [6,7], nums2 = [6,0,4], k = 5", "[6,7,6,0,4]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {6, 7};
        vector<int> nums2 = {6, 0, 4};
        auto k = 5;
        auto lc_result = lc::timed([&] { return solver.maxNumber(nums1, nums2, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums1 = [3,9], nums2 = [8,9], k = 3", "[9,8,9]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {3, 9};
        vector<int> nums2 = {8, 9};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.maxNumber(nums1, nums2, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
