// ============================================================
// LeetCode 330. 按要求补齐数组 (Patching Array)
// 难度：困难    标签：贪心、数组
// 链接：https://leetcode.cn/problems/patching-array/
// ============================================================
// 用法：./lc run 330      编译并运行样例
//       ./lc bench 330    分析执行用时与内存消耗
//       ./lc show 330 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minPatches(vector<int>& nums, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("330. 按要求补齐数组 (Patching Array)");
    suite.add("样例 1", "nums = [1,3], n = 6", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3};
        auto n = 6;
        auto lc_result = lc::timed([&] { return solver.minPatches(nums, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,5,10], n = 20", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 10};
        auto n = 20;
        auto lc_result = lc::timed([&] { return solver.minPatches(nums, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,2,2], n = 5", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 2};
        auto n = 5;
        auto lc_result = lc::timed([&] { return solver.minPatches(nums, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
