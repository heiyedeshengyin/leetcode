// ============================================================
// LeetCode 441. 排列硬币 (Arranging Coins)
// 难度：简单    标签：数学、二分查找
// 链接：https://leetcode.cn/problems/arranging-coins/
// ============================================================
// 用法：./lc run 441      编译并运行样例
//       ./lc bench 441    分析执行用时与内存消耗
//       ./lc show 441 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int arrangeCoins(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("441. 排列硬币 (Arranging Coins)");
    suite.add("样例 1", "n = 5", "2", []() -> std::string {
        Solution solver;
        auto n = 5;
        auto lc_result = lc::timed([&] { return solver.arrangeCoins(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 8", "3", []() -> std::string {
        Solution solver;
        auto n = 8;
        auto lc_result = lc::timed([&] { return solver.arrangeCoins(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
