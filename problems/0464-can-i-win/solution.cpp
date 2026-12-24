// ============================================================
// LeetCode 464. 我能赢吗 (Can I Win)
// 难度：中等    标签：位运算、记忆化、数学、动态规划、位掩码、博弈
// 链接：https://leetcode.cn/problems/can-i-win/
// ============================================================
// 用法：./lc run 464      编译并运行样例
//       ./lc bench 464    分析执行用时与内存消耗
//       ./lc show 464 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canIWin(int maxChoosableInteger, int desiredTotal) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("464. 我能赢吗 (Can I Win)");
    suite.add("样例 1", "maxChoosableInteger = 10, desiredTotal = 11", "false", []() -> std::string {
        Solution solver;
        auto maxChoosableInteger = 10;
        auto desiredTotal = 11;
        auto lc_result = lc::timed([&] { return solver.canIWin(maxChoosableInteger, desiredTotal); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "maxChoosableInteger = 10, desiredTotal = 0", "true", []() -> std::string {
        Solution solver;
        auto maxChoosableInteger = 10;
        auto desiredTotal = 0;
        auto lc_result = lc::timed([&] { return solver.canIWin(maxChoosableInteger, desiredTotal); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "maxChoosableInteger = 10, desiredTotal = 1", "true", []() -> std::string {
        Solution solver;
        auto maxChoosableInteger = 10;
        auto desiredTotal = 1;
        auto lc_result = lc::timed([&] { return solver.canIWin(maxChoosableInteger, desiredTotal); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
