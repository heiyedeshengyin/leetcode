// ============================================================
// LeetCode 254. 因子的组合 (Factor Combinations)
// 难度：中等    标签：回溯、质因数分解
// 链接：https://leetcode.cn/problems/factor-combinations/
// ============================================================
// 用法：./lc run 254      编译并运行样例
//       ./lc bench 254    分析执行用时与内存消耗
//       ./lc show 254 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> getFactors(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("254. 因子的组合 (Factor Combinations)");
    suite.add_manual("样例 1", "1", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.getFactors(n); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "12", []() -> std::string {
        Solution solver;
        auto n = 12;
        auto lc_result = lc::timed([&] { return solver.getFactors(n); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "37", []() -> std::string {
        Solution solver;
        auto n = 37;
        auto lc_result = lc::timed([&] { return solver.getFactors(n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
