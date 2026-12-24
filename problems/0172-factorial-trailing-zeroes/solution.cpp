// ============================================================
// LeetCode 172. 阶乘后的零 (Factorial Trailing Zeroes)
// 难度：中等    标签：数学
// 链接：https://leetcode.cn/problems/factorial-trailing-zeroes/
// ============================================================
// 用法：./lc run 172      编译并运行样例
//       ./lc bench 172    分析执行用时与内存消耗
//       ./lc show 172 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int trailingZeroes(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("172. 阶乘后的零 (Factorial Trailing Zeroes)");
    suite.add("样例 1", "n = 3", "0", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.trailingZeroes(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 5", "1", []() -> std::string {
        Solution solver;
        auto n = 5;
        auto lc_result = lc::timed([&] { return solver.trailingZeroes(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 0", "0", []() -> std::string {
        Solution solver;
        auto n = 0;
        auto lc_result = lc::timed([&] { return solver.trailingZeroes(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
