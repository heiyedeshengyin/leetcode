// ============================================================
// LeetCode 421. 数组中两个数的最大异或值 (Maximum XOR of Two Numbers in an Array)
// 难度：中等    标签：位运算、字典树、数组、哈希表
// 链接：https://leetcode.cn/problems/maximum-xor-of-two-numbers-in-an-array/
// ============================================================
// 用法：./lc run 421      编译并运行样例
//       ./lc bench 421    分析执行用时与内存消耗
//       ./lc show 421 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMaximumXOR(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("421. 数组中两个数的最大异或值 (Maximum XOR of Two Numbers in an Array)");
    suite.add("样例 1", "nums = [3,10,5,25,2,8]", "28", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 10, 5, 25, 2, 8};
        auto lc_result = lc::timed([&] { return solver.findMaximumXOR(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [14,70,53,83,49,91,36,80,92,51,66,70]", "127", []() -> std::string {
        Solution solver;
        vector<int> nums = {14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70};
        auto lc_result = lc::timed([&] { return solver.findMaximumXOR(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
