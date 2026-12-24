// ============================================================
// LeetCode 51. N 皇后 (N-Queens)
// 难度：困难    标签：数组、回溯、X 算法
// 链接：https://leetcode.cn/problems/n-queens/
// ============================================================
// 用法：./lc run 51      编译并运行样例
//       ./lc bench 51    分析执行用时与内存消耗
//       ./lc show 51 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("51. N 皇后 (N-Queens)");
    suite.add("样例 1", "n = 4", "[[\".Q..\",\"...Q\",\"Q...\",\"..Q.\"],[\"..Q.\",\"Q...\",\"...Q\",\".Q..\"]]", []() -> std::string {
        Solution solver;
        auto n = 4;
        auto lc_result = lc::timed([&] { return solver.solveNQueens(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "n = 1", "[[\"Q\"]]", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.solveNQueens(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
