// ============================================================
// LeetCode 18. 四数之和 (4Sum)
// 难度：中等    标签：数组、双指针、排序
// 链接：https://leetcode.cn/problems/4sum/
// ============================================================
// 用法：./lc run 18      编译并运行样例
//       ./lc bench 18    分析执行用时与内存消耗
//       ./lc show 18 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("18. 四数之和 (4Sum)");
    suite.add("样例 1", "nums = [1,0,-1,0,-2,2], target = 0", "[[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 0, -1, 0, -2, 2};
        auto target = 0;
        auto lc_result = lc::timed([&] { return solver.fourSum(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "nums = [2,2,2,2,2], target = 8", "[[2,2,2,2]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 2, 2, 2, 2};
        auto target = 8;
        auto lc_result = lc::timed([&] { return solver.fourSum(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
