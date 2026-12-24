// ============================================================
// LeetCode 216. 组合总和 III (Combination Sum III)
// 难度：中等    标签：数组、回溯
// 链接：https://leetcode.cn/problems/combination-sum-iii/
// ============================================================
// 用法：./lc run 216      编译并运行样例
//       ./lc bench 216    分析执行用时与内存消耗
//       ./lc show 216 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> combinationSum3(int k, int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("216. 组合总和 III (Combination Sum III)");
    suite.add("样例 1", "k = 3, n = 7", "[[1,2,4]]", []() -> std::string {
        Solution solver;
        auto k = 3;
        auto n = 7;
        auto lc_result = lc::timed([&] { return solver.combinationSum3(k, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "k = 3, n = 9", "[[1,2,6],[1,3,5],[2,3,4]]", []() -> std::string {
        Solution solver;
        auto k = 3;
        auto n = 9;
        auto lc_result = lc::timed([&] { return solver.combinationSum3(k, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 3", "k = 4, n = 1", "[]", []() -> std::string {
        Solution solver;
        auto k = 4;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.combinationSum3(k, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
