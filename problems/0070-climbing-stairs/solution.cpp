// ============================================================
// LeetCode 70. 爬楼梯 (Climbing Stairs)
// 难度：简单    标签：记忆化、数学、动态规划
// 链接：https://leetcode.cn/problems/climbing-stairs/
// ============================================================
// 用法：./lc run 70      编译并运行样例
//       ./lc bench 70    分析执行用时与内存消耗
//       ./lc show 70 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int climbStairs(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("70. 爬楼梯 (Climbing Stairs)");
    suite.add("样例 1", "n = 2", "2", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.climbStairs(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 3", "3", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.climbStairs(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
