// ============================================================
// LeetCode 442. 数组中重复的数据 (Find All Duplicates in an Array)
// 难度：中等    标签：数组、哈希表、排序
// 链接：https://leetcode.cn/problems/find-all-duplicates-in-an-array/
// ============================================================
// 用法：./lc run 442      编译并运行样例
//       ./lc bench 442    分析执行用时与内存消耗
//       ./lc show 442 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findDuplicates(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("442. 数组中重复的数据 (Find All Duplicates in an Array)");
    suite.add("样例 1", "nums = [4,3,2,7,8,2,3,1]", "[2,3]", []() -> std::string {
        Solution solver;
        vector<int> nums = {4, 3, 2, 7, 8, 2, 3, 1};
        auto lc_result = lc::timed([&] { return solver.findDuplicates(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums = [1,1,2]", "[1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 2};
        auto lc_result = lc::timed([&] { return solver.findDuplicates(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "nums = [1]", "[]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto lc_result = lc::timed([&] { return solver.findDuplicates(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
