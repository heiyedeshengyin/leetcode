// ============================================================
// LeetCode 350. 两个数组的交集 II (Intersection of Two Arrays II)
// 难度：简单    标签：数组、哈希表、双指针、二分查找、排序
// 链接：https://leetcode.cn/problems/intersection-of-two-arrays-ii/
// ============================================================
// 用法：./lc run 350      编译并运行样例
//       ./lc bench 350    分析执行用时与内存消耗
//       ./lc show 350 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("350. 两个数组的交集 II (Intersection of Two Arrays II)");
    suite.add("样例 1", "nums1 = [1,2,2,1], nums2 = [2,2]", "[2,2]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 2, 2, 1};
        vector<int> nums2 = {2, 2};
        auto lc_result = lc::timed([&] { return solver.intersect(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums1 = [4,9,5], nums2 = [9,4,9,8,4]", "[4,9]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {4, 9, 5};
        vector<int> nums2 = {9, 4, 9, 8, 4};
        auto lc_result = lc::timed([&] { return solver.intersect(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
