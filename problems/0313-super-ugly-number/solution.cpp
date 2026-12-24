// ============================================================
// LeetCode 313. 超级丑数 (Super Ugly Number)
// 难度：中等    标签：数组、数学、动态规划
// 链接：https://leetcode.cn/problems/super-ugly-number/
// ============================================================
// 用法：./lc run 313      编译并运行样例
//       ./lc bench 313    分析执行用时与内存消耗
//       ./lc show 313 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int nthSuperUglyNumber(int n, vector<int>& primes) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("313. 超级丑数 (Super Ugly Number)");
    suite.add("样例 1", "n = 12, primes = [2,7,13,19]", "32", []() -> std::string {
        Solution solver;
        auto n = 12;
        vector<int> primes = {2, 7, 13, 19};
        auto lc_result = lc::timed([&] { return solver.nthSuperUglyNumber(n, primes); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 1, primes = [2,3,5]", "1", []() -> std::string {
        Solution solver;
        auto n = 1;
        vector<int> primes = {2, 3, 5};
        auto lc_result = lc::timed([&] { return solver.nthSuperUglyNumber(n, primes); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
