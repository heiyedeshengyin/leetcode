// ============================================================
// LeetCode 76. 最小覆盖子串 (Minimum Window Substring)
// 难度：困难    标签：哈希表、字符串、滑动窗口
// 链接：https://leetcode.cn/problems/minimum-window-substring/
// ============================================================
// 用法：./lc run 76      编译并运行样例
//       ./lc bench 76    分析执行用时与内存消耗
//       ./lc show 76 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string minWindow(string s, string t) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("76. 最小覆盖子串 (Minimum Window Substring)");
    suite.add("样例 1", "s = \"ADOBECODEBANC\", t = \"ABC\"", "\"BANC\"", []() -> std::string {
        Solution solver;
        auto s = "ADOBECODEBANC";
        auto t = "ABC";
        auto lc_result = lc::timed([&] { return solver.minWindow(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"a\", t = \"a\"", "\"a\"", []() -> std::string {
        Solution solver;
        auto s = "a";
        auto t = "a";
        auto lc_result = lc::timed([&] { return solver.minWindow(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"a\", t = \"aa\"", "\"\"", []() -> std::string {
        Solution solver;
        auto s = "a";
        auto t = "aa";
        auto lc_result = lc::timed([&] { return solver.minWindow(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
