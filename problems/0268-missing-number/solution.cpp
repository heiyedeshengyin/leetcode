// ============================================================
// LeetCode 268. 丢失的数字 (Missing Number)
// 难度：简单    标签：位运算、数组、哈希表、数学、二分查找、排序
// 链接：https://leetcode.cn/problems/missing-number/
// ============================================================
// 用法：./lc run 268      编译并运行样例
//       ./lc bench 268    分析执行用时与内存消耗
//       ./lc show 268 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int missingNumber(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("268. 丢失的数字 (Missing Number)");
    suite.add("样例 1", "nums = [3,0,1]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 0, 1};
        auto lc_result = lc::timed([&] { return solver.missingNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,1]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1};
        auto lc_result = lc::timed([&] { return solver.missingNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [9,6,4,2,3,5,7,0,1]", "8", []() -> std::string {
        Solution solver;
        vector<int> nums = {9, 6, 4, 2, 3, 5, 7, 0, 1};
        auto lc_result = lc::timed([&] { return solver.missingNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
