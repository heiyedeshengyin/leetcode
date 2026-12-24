// ============================================================
// LeetCode 292. Nim 游戏 (Nim Game)
// 难度：简单    标签：脑筋急转弯、极小化极大、数学、博弈、Nim 游戏、无偏博弈
// 链接：https://leetcode.cn/problems/nim-game/
// ============================================================
// 用法：./lc run 292      编译并运行样例
//       ./lc bench 292    分析执行用时与内存消耗
//       ./lc show 292 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canWinNim(int n) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("292. Nim 游戏 (Nim Game)");
    suite.add("样例 1", "n = 4", "false", []() -> std::string {
        Solution solver;
        auto n = 4;
        auto lc_result = lc::timed([&] { return solver.canWinNim(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 1", "true", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.canWinNim(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 2", "true", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.canWinNim(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
