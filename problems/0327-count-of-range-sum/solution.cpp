// ============================================================
// LeetCode 327. 区间和的个数 (Count of Range Sum)
// 难度：困难    标签：树状数组、线段树、数组、二分查找、分治、有序集合、树堆、归并排序
// 链接：https://leetcode.cn/problems/count-of-range-sum/
// ============================================================
// 用法：./lc run 327      编译并运行样例
//       ./lc bench 327    分析执行用时与内存消耗
//       ./lc show 327 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("327. 区间和的个数 (Count of Range Sum)");
    suite.add("样例 1", "nums = [-2,5,-1], lower = -2, upper = 2", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {-2, 5, -1};
        auto lower = -2;
        auto upper = 2;
        auto lc_result = lc::timed([&] { return solver.countRangeSum(nums, lower, upper); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0], lower = 0, upper = 0", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {0};
        auto lower = 0;
        auto upper = 0;
        auto lc_result = lc::timed([&] { return solver.countRangeSum(nums, lower, upper); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
