// ============================================================
// LeetCode 9. 回文数 (Palindrome Number)
// 难度：简单    标签：数学
// 链接：https://leetcode.cn/problems/palindrome-number/
// ============================================================
// 用法：./lc run 9      编译并运行样例
//       ./lc bench 9    分析执行用时与内存消耗
//       ./lc show 9 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isPalindrome(int x) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("9. 回文数 (Palindrome Number)");
    suite.add("样例 1", "x = 121", "true", []() -> std::string {
        Solution solver;
        auto x = 121;
        auto lc_result = lc::timed([&] { return solver.isPalindrome(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "x = -121", "false", []() -> std::string {
        Solution solver;
        auto x = -121;
        auto lc_result = lc::timed([&] { return solver.isPalindrome(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "x = 10", "false", []() -> std::string {
        Solution solver;
        auto x = 10;
        auto lc_result = lc::timed([&] { return solver.isPalindrome(x); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
