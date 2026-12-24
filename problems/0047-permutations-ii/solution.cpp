// ============================================================
// LeetCode 47. 全排列 II (Permutations II)
// 难度：中等    标签：数组、回溯、排序
// 链接：https://leetcode.cn/problems/permutations-ii/
// ============================================================
// 用法：./lc run 47      编译并运行样例
//       ./lc bench 47    分析执行用时与内存消耗
//       ./lc show 47 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("47. 全排列 II (Permutations II)");
    suite.add("样例 1", "nums = [1,1,2]", "[[1,1,2],[1,2,1],[2,1,1]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 2};
        auto lc_result = lc::timed([&] { return solver.permuteUnique(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums = [1,2,3]", "[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        auto lc_result = lc::timed([&] { return solver.permuteUnique(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
