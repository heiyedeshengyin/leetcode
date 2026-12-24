// ============================================================
// LeetCode 457. 环形数组是否存在循环 (Circular Array Loop)
// 难度：中等    标签：数组、哈希表、双指针、Floyd 判圈算法
// 链接：https://leetcode.cn/problems/circular-array-loop/
// ============================================================
// 用法：./lc run 457      编译并运行样例
//       ./lc bench 457    分析执行用时与内存消耗
//       ./lc show 457 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool circularArrayLoop(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("457. 环形数组是否存在循环 (Circular Array Loop)");
    suite.add("样例 1", "nums = [2,-1,1,2,2]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, -1, 1, 2, 2};
        auto lc_result = lc::timed([&] { return solver.circularArrayLoop(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [-1,-2,-3,-4,-5,6]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, -2, -3, -4, -5, 6};
        auto lc_result = lc::timed([&] { return solver.circularArrayLoop(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,-1,5,1,4]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, -1, 5, 1, 4};
        auto lc_result = lc::timed([&] { return solver.circularArrayLoop(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
