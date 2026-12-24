// ============================================================
// LeetCode 8. 字符串转换整数 (atoi) (String to Integer (atoi))
// 难度：中等    标签：字符串
// 链接：https://leetcode.cn/problems/string-to-integer-atoi/
// ============================================================
// 用法：./lc run 8      编译并运行样例
//       ./lc bench 8    分析执行用时与内存消耗
//       ./lc show 8 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int myAtoi(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("8. 字符串转换整数 (atoi) (String to Integer (atoi))");
    suite.add("样例 1", "s = \"42\"", "42", []() -> std::string {
        Solution solver;
        auto s = "42";
        auto lc_result = lc::timed([&] { return solver.myAtoi(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \" -042\"", "-42", []() -> std::string {
        Solution solver;
        auto s = " -042";
        auto lc_result = lc::timed([&] { return solver.myAtoi(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"1337c0d3\"", "1337", []() -> std::string {
        Solution solver;
        auto s = "1337c0d3";
        auto lc_result = lc::timed([&] { return solver.myAtoi(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "s = \"0-1\"", "0", []() -> std::string {
        Solution solver;
        auto s = "0-1";
        auto lc_result = lc::timed([&] { return solver.myAtoi(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 5", "s = \"words and 987\"", "0", []() -> std::string {
        Solution solver;
        auto s = "words and 987";
        auto lc_result = lc::timed([&] { return solver.myAtoi(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
