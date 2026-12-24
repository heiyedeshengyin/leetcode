// ============================================================
// LeetCode 279. 完全平方数 (Perfect Squares)
// 难度：中等    标签：广度优先搜索、数学、动态规划、背包问题、完全背包
// 链接：https://leetcode.cn/problems/perfect-squares/
// ============================================================
// 用法：./lc run 279      编译并运行样例
//       ./lc bench 279    分析执行用时与内存消耗
//       ./lc show 279 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numSquares(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("279. 完全平方数 (Perfect Squares)");
    suite.add("样例 1", "n = 12", "3", []() -> std::string {
        Solution solver;
        auto n = 12;
        auto lc_result = lc::timed([&] { return solver.numSquares(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 13", "2", []() -> std::string {
        Solution solver;
        auto n = 13;
        auto lc_result = lc::timed([&] { return solver.numSquares(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
