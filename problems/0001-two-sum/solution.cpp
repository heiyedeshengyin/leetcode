// ============================================================
// LeetCode 1. 两数之和 (Two Sum)
// 难度：简单    标签：数组、哈希表
// 链接：https://leetcode.cn/problems/two-sum/
// ============================================================
// 用法：./lc run 1      编译并运行样例
//       ./lc bench 1    分析执行用时与内存消耗
//       ./lc show 1 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> map;

        for (int i = 0; i < nums.size(); i++) {
            auto find = map.find(target - nums[i]);
            if (find != map.end()) {
                return {find->second, i};
            }
            map.insert({nums[i], i});
        }

        return {0, 0};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("1. 两数之和 (Two Sum)");
    suite.add("样例 1", "nums = [2,7,11,15], target = 9", "[0,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 7, 11, 15};
        auto target = 9;
        auto lc_result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums = [3,2,4], target = 6", "[1,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 4};
        auto target = 6;
        auto lc_result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "nums = [3,3], target = 6", "[0,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 3};
        auto target = 6;
        auto lc_result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
