// ============================================================
// LeetCode 152. 乘积最大子数组 (Maximum Product Subarray)
// 难度：中等    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/maximum-product-subarray/
// ============================================================
// 用法：./lc run 152      编译并运行样例
//       ./lc bench 152    分析执行用时与内存消耗
//       ./lc show 152 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("152. 乘积最大子数组 (Maximum Product Subarray)");
    suite.add("样例 1", "nums = [2,3,-2,4]", "6", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 3, -2, 4};
        auto lc_result = lc::timed([&] { return solver.maxProduct(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [-2,0,-1]", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {-2, 0, -1};
        auto lc_result = lc::timed([&] { return solver.maxProduct(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
