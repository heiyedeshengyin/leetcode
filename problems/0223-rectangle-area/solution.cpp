// ============================================================
// LeetCode 223. 矩形面积 (Rectangle Area)
// 难度：中等    标签：几何、数学
// 链接：https://leetcode.cn/problems/rectangle-area/
// ============================================================
// 用法：./lc run 223      编译并运行样例
//       ./lc bench 223    分析执行用时与内存消耗
//       ./lc show 223 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("223. 矩形面积 (Rectangle Area)");
    suite.add("样例 1", "ax1 = -3, ay1 = 0, ax2 = 3, ay2 = 4, bx1 = 0, by1 = -1, bx2 = 9, by2 = 2", "45", []() -> std::string {
        Solution solver;
        auto ax1 = -3;
        auto ay1 = 0;
        auto ax2 = 3;
        auto ay2 = 4;
        auto bx1 = 0;
        auto by1 = -1;
        auto bx2 = 9;
        auto by2 = 2;
        auto lc_result = lc::timed([&] { return solver.computeArea(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "ax1 = -2, ay1 = -2, ax2 = 2, ay2 = 2, bx1 = -2, by1 = -2, bx2 = 2, by2 = 2", "16", []() -> std::string {
        Solution solver;
        auto ax1 = -2;
        auto ay1 = -2;
        auto ax2 = 2;
        auto ay2 = 2;
        auto bx1 = -2;
        auto by1 = -2;
        auto bx2 = 2;
        auto by2 = 2;
        auto lc_result = lc::timed([&] { return solver.computeArea(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
