// ============================================================
// LeetCode 238. 除了自身以外数组的乘积 (Product of Array Except Self)
// 难度：中等    标签：数组、前缀和
// 链接：https://leetcode.cn/problems/product-of-array-except-self/
// ============================================================
// 用法：./lc run 238      编译并运行样例
//       ./lc bench 238    分析执行用时与内存消耗
//       ./lc show 238 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("238. 除了自身以外数组的乘积 (Product of Array Except Self)");
    suite.add("样例 1", "nums = [1,2,3,4]", "[24,12,8,6]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4};
        auto lc_result = lc::timed([&] { return solver.productExceptSelf(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [-1,1,0,-3,3]", "[0,0,9,0,0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, 1, 0, -3, 3};
        auto lc_result = lc::timed([&] { return solver.productExceptSelf(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
