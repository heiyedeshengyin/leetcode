// ============================================================
// LeetCode 420. 强密码检验器 (Strong Password Checker)
// 难度：困难    标签：贪心、字符串、堆（优先队列）
// 链接：https://leetcode.cn/problems/strong-password-checker/
// ============================================================
// 用法：./lc run 420      编译并运行样例
//       ./lc bench 420    分析执行用时与内存消耗
//       ./lc show 420 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int strongPasswordChecker(string password) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("420. 强密码检验器 (Strong Password Checker)");
    suite.add("样例 1", "password = \"a\"", "5", []() -> std::string {
        Solution solver;
        auto password = "a";
        auto lc_result = lc::timed([&] { return solver.strongPasswordChecker(password); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "password = \"aA1\"", "3", []() -> std::string {
        Solution solver;
        auto password = "aA1";
        auto lc_result = lc::timed([&] { return solver.strongPasswordChecker(password); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "password = \"1337C0d3\"", "0", []() -> std::string {
        Solution solver;
        auto password = "1337C0d3";
        auto lc_result = lc::timed([&] { return solver.strongPasswordChecker(password); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
