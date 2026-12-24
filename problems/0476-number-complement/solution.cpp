// ============================================================
// LeetCode 476. 数字的补数 (Number Complement)
// 难度：简单    标签：位运算
// 链接：https://leetcode.cn/problems/number-complement/
// ============================================================
// 用法：./lc run 476      编译并运行样例
//       ./lc bench 476    分析执行用时与内存消耗
//       ./lc show 476 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findComplement(int num) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("476. 数字的补数 (Number Complement)");
    suite.add("样例 1", "num = 5", "2", []() -> std::string {
        Solution solver;
        auto num = 5;
        auto lc_result = lc::timed([&] { return solver.findComplement(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = 1", "0", []() -> std::string {
        Solution solver;
        auto num = 1;
        auto lc_result = lc::timed([&] { return solver.findComplement(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
