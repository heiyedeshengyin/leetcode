// ============================================================
// LeetCode 458. 可怜的小猪 (Poor Pigs)
// 难度：困难    标签：数学、动态规划、组合数学
// 链接：https://leetcode.cn/problems/poor-pigs/
// ============================================================
// 用法：./lc run 458      编译并运行样例
//       ./lc bench 458    分析执行用时与内存消耗
//       ./lc show 458 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int poorPigs(int buckets, int minutesToDie, int minutesToTest) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("458. 可怜的小猪 (Poor Pigs)");
    suite.add("样例 1", "buckets = 4, minutesToDie = 15, minutesToTest = 15", "2", []() -> std::string {
        Solution solver;
        auto buckets = 4;
        auto minutesToDie = 15;
        auto minutesToTest = 15;
        auto lc_result = lc::timed([&] { return solver.poorPigs(buckets, minutesToDie, minutesToTest); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "buckets = 4, minutesToDie = 15, minutesToTest = 30", "2", []() -> std::string {
        Solution solver;
        auto buckets = 4;
        auto minutesToDie = 15;
        auto minutesToTest = 30;
        auto lc_result = lc::timed([&] { return solver.poorPigs(buckets, minutesToDie, minutesToTest); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
