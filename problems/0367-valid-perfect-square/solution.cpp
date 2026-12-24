// ============================================================
// LeetCode 367. 有效的完全平方数 (Valid Perfect Square)
// 难度：简单    标签：数学、二分查找
// 链接：https://leetcode.cn/problems/valid-perfect-square/
// ============================================================
// 用法：./lc run 367      编译并运行样例
//       ./lc bench 367    分析执行用时与内存消耗
//       ./lc show 367 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isPerfectSquare(int num) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("367. 有效的完全平方数 (Valid Perfect Square)");
    suite.add("样例 1", "num = 16", "true", []() -> std::string {
        Solution solver;
        auto num = 16;
        auto lc_result = lc::timed([&] { return solver.isPerfectSquare(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = 14", "false", []() -> std::string {
        Solution solver;
        auto num = 14;
        auto lc_result = lc::timed([&] { return solver.isPerfectSquare(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
