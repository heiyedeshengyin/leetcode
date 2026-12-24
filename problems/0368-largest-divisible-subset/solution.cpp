// ============================================================
// LeetCode 368. 最大整除子集 (Largest Divisible Subset)
// 难度：中等    标签：数组、数学、动态规划、排序
// 链接：https://leetcode.cn/problems/largest-divisible-subset/
// ============================================================
// 用法：./lc run 368      编译并运行样例
//       ./lc bench 368    分析执行用时与内存消耗
//       ./lc show 368 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("368. 最大整除子集 (Largest Divisible Subset)");
    suite.add_manual("样例 1", "nums = [1,2,3]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        auto lc_result = lc::timed([&] { return solver.largestDivisibleSubset(nums); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "nums = [1,2,4,8]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 4, 8};
        auto lc_result = lc::timed([&] { return solver.largestDivisibleSubset(nums); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
