// ============================================================
// LeetCode 151. 反转字符串中的单词 (Reverse Words in a String)
// 难度：中等    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/reverse-words-in-a-string/
// ============================================================
// 用法：./lc run 151      编译并运行样例
//       ./lc bench 151    分析执行用时与内存消耗
//       ./lc show 151 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string reverseWords(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("151. 反转字符串中的单词 (Reverse Words in a String)");
    suite.add("样例 1", "s = \"the sky is blue\"", "\"blue is sky the\"", []() -> std::string {
        Solution solver;
        auto s = "the sky is blue";
        auto lc_result = lc::timed([&] { return solver.reverseWords(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \" hello world \"", "\"world hello\"", []() -> std::string {
        Solution solver;
        auto s = " hello world ";
        auto lc_result = lc::timed([&] { return solver.reverseWords(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"a good example\"", "\"example good a\"", []() -> std::string {
        Solution solver;
        auto s = "a good example";
        auto lc_result = lc::timed([&] { return solver.reverseWords(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
