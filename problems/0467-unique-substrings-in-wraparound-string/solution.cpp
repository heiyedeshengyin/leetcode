// ============================================================
// LeetCode 467. 环绕字符串中唯一的子字符串 (Unique Substrings in Wraparound String)
// 难度：中等    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/unique-substrings-in-wraparound-string/
// ============================================================
// 用法：./lc run 467      编译并运行样例
//       ./lc bench 467    分析执行用时与内存消耗
//       ./lc show 467 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findSubstringInWraproundString(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("467. 环绕字符串中唯一的子字符串 (Unique Substrings in Wraparound String)");
    suite.add("样例 1", "s = \"a\"", "1", []() -> std::string {
        Solution solver;
        auto s = "a";
        auto lc_result = lc::timed([&] { return solver.findSubstringInWraproundString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"cac\"", "2", []() -> std::string {
        Solution solver;
        auto s = "cac";
        auto lc_result = lc::timed([&] { return solver.findSubstringInWraproundString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"zab\"", "6", []() -> std::string {
        Solution solver;
        auto s = "zab";
        auto lc_result = lc::timed([&] { return solver.findSubstringInWraproundString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
