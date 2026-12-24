// ============================================================
// LeetCode 131. 分割回文串 (Palindrome Partitioning)
// 难度：中等    标签：字符串、动态规划、回溯
// 链接：https://leetcode.cn/problems/palindrome-partitioning/
// ============================================================
// 用法：./lc run 131      编译并运行样例
//       ./lc bench 131    分析执行用时与内存消耗
//       ./lc show 131 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<string>> partition(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("131. 分割回文串 (Palindrome Partitioning)");
    suite.add("样例 1", "s = \"aab\"", "[[\"a\",\"a\",\"b\"],[\"aa\",\"b\"]]", []() -> std::string {
        Solution solver;
        auto s = "aab";
        auto lc_result = lc::timed([&] { return solver.partition(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "s = \"a\"", "[[\"a\"]]", []() -> std::string {
        Solution solver;
        auto s = "a";
        auto lc_result = lc::timed([&] { return solver.partition(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
