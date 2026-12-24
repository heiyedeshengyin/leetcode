// ============================================================
// LeetCode 28. 找出字符串中第一个匹配项的下标 (Find the Index of the First Occurrence in a String)
// 难度：简单    标签：双指针、字符串、字符串匹配、KMP 算法、Boyer–Moore 算法、扩展 KMP
// 链接：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
// ============================================================
// 用法：./lc run 28      编译并运行样例
//       ./lc bench 28    分析执行用时与内存消耗
//       ./lc show 28 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int strStr(string haystack, string needle) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("28. 找出字符串中第一个匹配项的下标 (Find the Index of the First Occurrence in a String)");
    suite.add("样例 1", "haystack = \"sadbutsad\", needle = \"sad\"", "0", []() -> std::string {
        Solution solver;
        auto haystack = "sadbutsad";
        auto needle = "sad";
        auto lc_result = lc::timed([&] { return solver.strStr(haystack, needle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "haystack = \"leetcode\", needle = \"leeto\"", "-1", []() -> std::string {
        Solution solver;
        auto haystack = "leetcode";
        auto needle = "leeto";
        auto lc_result = lc::timed([&] { return solver.strStr(haystack, needle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
