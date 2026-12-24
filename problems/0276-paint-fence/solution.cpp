// ============================================================
// LeetCode 276. 栅栏涂色 (Paint Fence)
// 难度：中等    标签：动态规划
// 链接：https://leetcode.cn/problems/paint-fence/
// ============================================================
// 用法：./lc run 276      编译并运行样例
//       ./lc bench 276    分析执行用时与内存消耗
//       ./lc show 276 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numWays(int n, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("276. 栅栏涂色 (Paint Fence)");
    suite.add_manual("样例 1", "3\n2", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.numWays(n, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "1\n1", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.numWays(n, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "7\n2", []() -> std::string {
        Solution solver;
        auto n = 7;
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.numWays(n, k); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
