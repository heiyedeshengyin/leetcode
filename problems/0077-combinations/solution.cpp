// ============================================================
// LeetCode 77. 组合 (Combinations)
// 难度：中等    标签：回溯
// 链接：https://leetcode.cn/problems/combinations/
// ============================================================
// 用法：./lc run 77      编译并运行样例
//       ./lc bench 77    分析执行用时与内存消耗
//       ./lc show 77 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("77. 组合 (Combinations)");
    suite.add("样例 1", "n = 4, k = 2", "[[2,4],[3,4],[2,3],[1,2],[1,3],[1,4]]", []() -> std::string {
        Solution solver;
        auto n = 4;
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.combine(n, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "n = 1, k = 1", "[[1]]", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.combine(n, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
