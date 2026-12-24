// ============================================================
// LeetCode 488. 祖玛游戏 (Zuma Game)
// 难度：困难    标签：栈、广度优先搜索、记忆化、字符串、动态规划
// 链接：https://leetcode.cn/problems/zuma-game/
// ============================================================
// 用法：./lc run 488      编译并运行样例
//       ./lc bench 488    分析执行用时与内存消耗
//       ./lc show 488 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMinStep(string board, string hand) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("488. 祖玛游戏 (Zuma Game)");
    suite.add("样例 1", "board = \"WRRBBW\", hand = \"RB\"", "-1", []() -> std::string {
        Solution solver;
        auto board = "WRRBBW";
        auto hand = "RB";
        auto lc_result = lc::timed([&] { return solver.findMinStep(board, hand); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "board = \"WWRRBBWW\", hand = \"WRBRW\"", "2", []() -> std::string {
        Solution solver;
        auto board = "WWRRBBWW";
        auto hand = "WRBRW";
        auto lc_result = lc::timed([&] { return solver.findMinStep(board, hand); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "board = \"G\", hand = \"GGGGG\"", "2", []() -> std::string {
        Solution solver;
        auto board = "G";
        auto hand = "GGGGG";
        auto lc_result = lc::timed([&] { return solver.findMinStep(board, hand); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
