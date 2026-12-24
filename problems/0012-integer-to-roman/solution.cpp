// ============================================================
// LeetCode 12. 整数转罗马数字 (Integer to Roman)
// 难度：中等    标签：哈希表、数学、字符串
// 链接：https://leetcode.cn/problems/integer-to-roman/
// ============================================================
// 用法：./lc run 12      编译并运行样例
//       ./lc bench 12    分析执行用时与内存消耗
//       ./lc show 12 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string intToRoman(int num) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("12. 整数转罗马数字 (Integer to Roman)");
    suite.add("样例 1", "num = 3749", "\"MMMDCCXLIX\"", []() -> std::string {
        Solution solver;
        auto num = 3749;
        auto lc_result = lc::timed([&] { return solver.intToRoman(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = 58", "\"LVIII\"", []() -> std::string {
        Solution solver;
        auto num = 58;
        auto lc_result = lc::timed([&] { return solver.intToRoman(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "num = 1994", "\"MCMXCIV\"", []() -> std::string {
        Solution solver;
        auto num = 1994;
        auto lc_result = lc::timed([&] { return solver.intToRoman(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
