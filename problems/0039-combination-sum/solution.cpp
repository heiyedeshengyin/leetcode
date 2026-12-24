// ============================================================
// LeetCode 39. 组合总和 (Combination Sum)
// 难度：中等    标签：数组、回溯
// 链接：https://leetcode.cn/problems/combination-sum/
// ============================================================
// 用法：./lc run 39      编译并运行样例
//       ./lc bench 39    分析执行用时与内存消耗
//       ./lc show 39 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("39. 组合总和 (Combination Sum)");
    suite.add("样例 1", "candidates = [2,3,6,7], target = 7", "[[2,2,3],[7]]", []() -> std::string {
        Solution solver;
        vector<int> candidates = {2, 3, 6, 7};
        auto target = 7;
        auto lc_result = lc::timed([&] { return solver.combinationSum(candidates, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "candidates = [2,3,5], target = 8", "[[2,2,2,2],[2,3,3],[3,5]]", []() -> std::string {
        Solution solver;
        vector<int> candidates = {2, 3, 5};
        auto target = 8;
        auto lc_result = lc::timed([&] { return solver.combinationSum(candidates, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 3", "candidates = [2], target = 1", "[]", []() -> std::string {
        Solution solver;
        vector<int> candidates = {2};
        auto target = 1;
        auto lc_result = lc::timed([&] { return solver.combinationSum(candidates, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
