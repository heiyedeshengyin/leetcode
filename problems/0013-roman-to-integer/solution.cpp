// ============================================================
// LeetCode 13. 罗马数字转整数 (Roman to Integer)
// 难度：简单    标签：哈希表、数学、字符串
// 链接：https://leetcode.cn/problems/roman-to-integer/
// ============================================================
// 用法：./lc run 13      编译并运行样例
//       ./lc bench 13    分析执行用时与内存消耗
//       ./lc show 13 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int romanToInt(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("13. 罗马数字转整数 (Roman to Integer)");
    suite.add("样例 1", "s = \"III\"", "3", []() -> std::string {
        Solution solver;
        auto s = "III";
        auto lc_result = lc::timed([&] { return solver.romanToInt(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"LVIII\"", "58", []() -> std::string {
        Solution solver;
        auto s = "LVIII";
        auto lc_result = lc::timed([&] { return solver.romanToInt(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"MCMXCIV\"", "1994", []() -> std::string {
        Solution solver;
        auto s = "MCMXCIV";
        auto lc_result = lc::timed([&] { return solver.romanToInt(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
