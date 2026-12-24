// ============================================================
// LeetCode 31. 下一个排列 (Next Permutation)
// 难度：中等    标签：数组、双指针
// 链接：https://leetcode.cn/problems/next-permutation/
// ============================================================
// 用法：./lc run 31      编译并运行样例
//       ./lc bench 31    分析执行用时与内存消耗
//       ./lc show 31 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("31. 下一个排列 (Next Permutation)");
    suite.add("样例 1", "nums = [1,2,3]", "[1,3,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        lc::timed([&] { solver.nextPermutation(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,2,1]", "[1,2,3]", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 1};
        lc::timed([&] { solver.nextPermutation(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,1,5]", "[1,5,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 5};
        lc::timed([&] { solver.nextPermutation(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
