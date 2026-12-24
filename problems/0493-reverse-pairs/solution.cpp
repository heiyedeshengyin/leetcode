// ============================================================
// LeetCode 493. 翻转对 (Reverse Pairs)
// 难度：困难    标签：树状数组、线段树、数组、二分查找、分治、有序集合、树堆、归并排序
// 链接：https://leetcode.cn/problems/reverse-pairs/
// ============================================================
// 用法：./lc run 493      编译并运行样例
//       ./lc bench 493    分析执行用时与内存消耗
//       ./lc show 493 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int reversePairs(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("493. 翻转对 (Reverse Pairs)");
    suite.add("样例 1", "[1,3,2,3,1]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 2, 3, 1};
        auto lc_result = lc::timed([&] { return solver.reversePairs(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "[2,4,3,5,1]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 4, 3, 5, 1};
        auto lc_result = lc::timed([&] { return solver.reversePairs(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
