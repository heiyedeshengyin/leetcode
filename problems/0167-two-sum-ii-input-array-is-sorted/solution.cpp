// ============================================================
// LeetCode 167. 两数之和 II - 输入有序数组 (Two Sum II - Input Array Is Sorted)
// 难度：中等    标签：数组、双指针、二分查找
// 链接：https://leetcode.cn/problems/two-sum-ii-input-array-is-sorted/
// ============================================================
// 用法：./lc run 167      编译并运行样例
//       ./lc bench 167    分析执行用时与内存消耗
//       ./lc show 167 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("167. 两数之和 II - 输入有序数组 (Two Sum II - Input Array Is Sorted)");
    suite.add("样例 1", "numbers = [2,7,11,15], target = 9", "[1,2]", []() -> std::string {
        Solution solver;
        vector<int> numbers = {2, 7, 11, 15};
        auto target = 9;
        auto lc_result = lc::timed([&] { return solver.twoSum(numbers, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "numbers = [2,3,4], target = 6", "[1,3]", []() -> std::string {
        Solution solver;
        vector<int> numbers = {2, 3, 4};
        auto target = 6;
        auto lc_result = lc::timed([&] { return solver.twoSum(numbers, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "numbers = [-1,0], target = -1", "[1,2]", []() -> std::string {
        Solution solver;
        vector<int> numbers = {-1, 0};
        auto target = -1;
        auto lc_result = lc::timed([&] { return solver.twoSum(numbers, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
