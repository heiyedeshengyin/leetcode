// ============================================================
// LeetCode 326. 3 的幂 (Power of Three)
// 难度：简单    标签：递归、数学
// 链接：https://leetcode.cn/problems/power-of-three/
// ============================================================
// 用法：./lc run 326      编译并运行样例
//       ./lc bench 326    分析执行用时与内存消耗
//       ./lc show 326 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isPowerOfThree(int n) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("326. 3 的幂 (Power of Three)");
    suite.add("样例 1", "n = 27", "true", []() -> std::string {
        Solution solver;
        auto n = 27;
        auto lc_result = lc::timed([&] { return solver.isPowerOfThree(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 0", "false", []() -> std::string {
        Solution solver;
        auto n = 0;
        auto lc_result = lc::timed([&] { return solver.isPowerOfThree(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = -1", "false", []() -> std::string {
        Solution solver;
        auto n = -1;
        auto lc_result = lc::timed([&] { return solver.isPowerOfThree(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
