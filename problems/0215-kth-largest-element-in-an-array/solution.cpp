// ============================================================
// LeetCode 215. 数组中的第K个最大元素 (Kth Largest Element in an Array)
// 难度：中等    标签：数组、分治、快速选择、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/kth-largest-element-in-an-array/
// ============================================================
// 用法：./lc run 215      编译并运行样例
//       ./lc bench 215    分析执行用时与内存消耗
//       ./lc show 215 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("215. 数组中的第K个最大元素 (Kth Largest Element in an Array)");
    suite.add("样例 1", "[3,2,1,5,6,4], k = 2", "5", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 1, 5, 6, 4};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.findKthLargest(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "[3,2,3,1,2,4,5,5,6], k = 4", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 3, 1, 2, 4, 5, 5, 6};
        auto k = 4;
        auto lc_result = lc::timed([&] { return solver.findKthLargest(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
