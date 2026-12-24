// ============================================================
// LeetCode 351. 安卓系统手势解锁 (Android Unlock Patterns)
// 难度：中等    标签：位运算、动态规划、回溯、位掩码
// 链接：https://leetcode.cn/problems/android-unlock-patterns/
// ============================================================
// 用法：./lc run 351      编译并运行样例
//       ./lc bench 351    分析执行用时与内存消耗
//       ./lc show 351 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numberOfPatterns(int m, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("351. 安卓系统手势解锁 (Android Unlock Patterns)");
    suite.add_manual("样例 1", "1\n1", []() -> std::string {
        Solution solver;
        auto m = 1;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.numberOfPatterns(m, n); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "1\n2", []() -> std::string {
        Solution solver;
        auto m = 1;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.numberOfPatterns(m, n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
