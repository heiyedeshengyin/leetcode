// ============================================================
// LeetCode 40. 组合总和 II (Combination Sum II)
// 难度：中等    标签：数组、回溯
// 链接：https://leetcode.cn/problems/combination-sum-ii/
// ============================================================
// 用法：./lc run 40      编译并运行样例
//       ./lc bench 40    分析执行用时与内存消耗
//       ./lc show 40 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("40. 组合总和 II (Combination Sum II)");
    suite.add("样例 1", "candidates = [10,1,2,7,6,1,5], target = 8,", "[[1,1,6],[1,2,5],[1,7],[2,6]]", []() -> std::string {
        Solution solver;
        vector<int> candidates = {10, 1, 2, 7, 6, 1, 5};
        auto target = 8;
        auto lc_result = lc::timed([&] { return solver.combinationSum2(candidates, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "candidates = [2,5,2,1,2], target = 5,", "[[1,2,2],[5]]", []() -> std::string {
        Solution solver;
        vector<int> candidates = {2, 5, 2, 1, 2};
        auto target = 5;
        auto lc_result = lc::timed([&] { return solver.combinationSum2(candidates, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
