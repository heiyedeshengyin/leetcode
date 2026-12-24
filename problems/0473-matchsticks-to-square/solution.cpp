// ============================================================
// LeetCode 473. 火柴拼正方形 (Matchsticks to Square)
// 难度：中等    标签：位运算、数组、动态规划、回溯、位掩码
// 链接：https://leetcode.cn/problems/matchsticks-to-square/
// ============================================================
// 用法：./lc run 473      编译并运行样例
//       ./lc bench 473    分析执行用时与内存消耗
//       ./lc show 473 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool makesquare(vector<int>& matchsticks) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("473. 火柴拼正方形 (Matchsticks to Square)");
    suite.add("样例 1", "matchsticks = [1,1,2,2,2]", "true", []() -> std::string {
        Solution solver;
        vector<int> matchsticks = {1, 1, 2, 2, 2};
        auto lc_result = lc::timed([&] { return solver.makesquare(matchsticks); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matchsticks = [3,3,3,3,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> matchsticks = {3, 3, 3, 3, 4};
        auto lc_result = lc::timed([&] { return solver.makesquare(matchsticks); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
