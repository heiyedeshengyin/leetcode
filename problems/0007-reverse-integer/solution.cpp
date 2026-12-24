// ============================================================
// LeetCode 7. 整数反转 (Reverse Integer)
// 难度：中等    标签：数学
// 链接：https://leetcode.cn/problems/reverse-integer/
// ============================================================
// 用法：./lc run 7      编译并运行样例
//       ./lc bench 7    分析执行用时与内存消耗
//       ./lc show 7 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int reverse(int x) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("7. 整数反转 (Reverse Integer)");
    suite.add("样例 1", "x = 123", "321", []() -> std::string {
        Solution solver;
        auto x = 123;
        auto lc_result = lc::timed([&] { return solver.reverse(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "x = -123", "-321", []() -> std::string {
        Solution solver;
        auto x = -123;
        auto lc_result = lc::timed([&] { return solver.reverse(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "x = 120", "21", []() -> std::string {
        Solution solver;
        auto x = 120;
        auto lc_result = lc::timed([&] { return solver.reverse(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
