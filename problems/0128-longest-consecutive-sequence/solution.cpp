// ============================================================
// LeetCode 128. 最长连续序列 (Longest Consecutive Sequence)
// 难度：中等    标签：并查集、数组、哈希表
// 链接：https://leetcode.cn/problems/longest-consecutive-sequence/
// ============================================================
// 用法：./lc run 128      编译并运行样例
//       ./lc bench 128    分析执行用时与内存消耗
//       ./lc show 128 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("128. 最长连续序列 (Longest Consecutive Sequence)");
    suite.add("样例 1", "nums = [100,4,200,1,3,2]", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {100, 4, 200, 1, 3, 2};
        auto lc_result = lc::timed([&] { return solver.longestConsecutive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,3,7,2,5,8,4,6,0,1]", "9", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
        auto lc_result = lc::timed([&] { return solver.longestConsecutive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,0,1,2]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 0, 1, 2};
        auto lc_result = lc::timed([&] { return solver.longestConsecutive(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
