// ============================================================
// LeetCode 456. 132 模式 (132 Pattern)
// 难度：中等    标签：栈、数组、二分查找、有序集合、单调栈
// 链接：https://leetcode.cn/problems/132-pattern/
// ============================================================
// 用法：./lc run 456      编译并运行样例
//       ./lc bench 456    分析执行用时与内存消耗
//       ./lc show 456 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool find132pattern(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("456. 132 模式 (132 Pattern)");
    suite.add("样例 1", "nums = [1,2,3,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4};
        auto lc_result = lc::timed([&] { return solver.find132pattern(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,1,4,2]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 1, 4, 2};
        auto lc_result = lc::timed([&] { return solver.find132pattern(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [-1,3,2,0]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, 3, 2, 0};
        auto lc_result = lc::timed([&] { return solver.find132pattern(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
