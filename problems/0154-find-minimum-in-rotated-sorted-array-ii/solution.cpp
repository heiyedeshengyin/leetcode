// ============================================================
// LeetCode 154. 寻找旋转排序数组中的最小值 II (Find Minimum in Rotated Sorted Array II)
// 难度：困难    标签：数组、二分查找
// 链接：https://leetcode.cn/problems/find-minimum-in-rotated-sorted-array-ii/
// ============================================================
// 用法：./lc run 154      编译并运行样例
//       ./lc bench 154    分析执行用时与内存消耗
//       ./lc show 154 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMin(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("154. 寻找旋转排序数组中的最小值 II (Find Minimum in Rotated Sorted Array II)");
    suite.add("样例 1", "nums = [1,3,5]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 5};
        auto lc_result = lc::timed([&] { return solver.findMin(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [2,2,2,0,1]", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 2, 2, 0, 1};
        auto lc_result = lc::timed([&] { return solver.findMin(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
