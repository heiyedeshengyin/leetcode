// ============================================================
// LeetCode 394. 字符串解码 (Decode String)
// 难度：中等    标签：栈、递归、字符串
// 链接：https://leetcode.cn/problems/decode-string/
// ============================================================
// 用法：./lc run 394      编译并运行样例
//       ./lc bench 394    分析执行用时与内存消耗
//       ./lc show 394 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string decodeString(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("394. 字符串解码 (Decode String)");
    suite.add("样例 1", "s = \"3[a]2[bc]\"", "\"aaabcbc\"", []() -> std::string {
        Solution solver;
        auto s = "3[a]2[bc]";
        auto lc_result = lc::timed([&] { return solver.decodeString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"3[a2[c]]\"", "\"accaccacc\"", []() -> std::string {
        Solution solver;
        auto s = "3[a2[c]]";
        auto lc_result = lc::timed([&] { return solver.decodeString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"2[abc]3[cd]ef\"", "\"abcabccdcdcdef\"", []() -> std::string {
        Solution solver;
        auto s = "2[abc]3[cd]ef";
        auto lc_result = lc::timed([&] { return solver.decodeString(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
