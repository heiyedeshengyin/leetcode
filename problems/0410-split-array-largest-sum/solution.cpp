// ============================================================
// LeetCode 410. 分割数组的最大值 (Split Array Largest Sum)
// 难度：困难    标签：贪心、数组、二分查找、动态规划、前缀和
// 链接：https://leetcode.cn/problems/split-array-largest-sum/
// ============================================================
// 用法：./lc run 410      编译并运行样例
//       ./lc bench 410    分析执行用时与内存消耗
//       ./lc show 410 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("410. 分割数组的最大值 (Split Array Largest Sum)");
    suite.add("样例 1", "nums = [7,2,5,10,8], k = 2", "18", []() -> std::string {
        Solution solver;
        vector<int> nums = {7, 2, 5, 10, 8};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.splitArray(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,2,3,4,5], k = 2", "9", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4, 5};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.splitArray(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
