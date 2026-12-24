// ============================================================
// LeetCode 41. 缺失的第一个正数 (First Missing Positive)
// 难度：困难    标签：数组、哈希表
// 链接：https://leetcode.cn/problems/first-missing-positive/
// ============================================================
// 用法：./lc run 41      编译并运行样例
//       ./lc bench 41    分析执行用时与内存消耗
//       ./lc show 41 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("41. 缺失的第一个正数 (First Missing Positive)");
    suite.add("样例 1", "nums = [1,2,0]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 0};
        auto lc_result = lc::timed([&] { return solver.firstMissingPositive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,4,-1,1]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 4, -1, 1};
        auto lc_result = lc::timed([&] { return solver.firstMissingPositive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [7,8,9,11,12]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {7, 8, 9, 11, 12};
        auto lc_result = lc::timed([&] { return solver.firstMissingPositive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
