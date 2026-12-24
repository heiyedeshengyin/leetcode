// ============================================================
// LeetCode 373. 查找和最小的 K 对数字 (Find K Pairs with Smallest Sums)
// 难度：中等    标签：数组、堆（优先队列）
// 链接：https://leetcode.cn/problems/find-k-pairs-with-smallest-sums/
// ============================================================
// 用法：./lc run 373      编译并运行样例
//       ./lc bench 373    分析执行用时与内存消耗
//       ./lc show 373 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("373. 查找和最小的 K 对数字 (Find K Pairs with Smallest Sums)");
    suite.add("样例 1", "nums1 = [1,7,11], nums2 = [2,4,6], k = 3", "[[1,2],[1,4],[1,6]]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 7, 11};
        vector<int> nums2 = {2, 4, 6};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.kSmallestPairs(nums1, nums2, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums1 = [1,1,2], nums2 = [1,2,3], k = 2", "[[1,1],[1,1]]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 1, 2};
        vector<int> nums2 = {1, 2, 3};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.kSmallestPairs(nums1, nums2, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
