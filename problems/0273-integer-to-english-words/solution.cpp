// ============================================================
// LeetCode 273. 整数转换英文表示 (Integer to English Words)
// 难度：困难    标签：递归、数学、字符串
// 链接：https://leetcode.cn/problems/integer-to-english-words/
// ============================================================
// 用法：./lc run 273      编译并运行样例
//       ./lc bench 273    分析执行用时与内存消耗
//       ./lc show 273 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string numberToWords(int num) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("273. 整数转换英文表示 (Integer to English Words)");
    suite.add("样例 1", "num = 123", "\"One Hundred Twenty Three\"", []() -> std::string {
        Solution solver;
        auto num = 123;
        auto lc_result = lc::timed([&] { return solver.numberToWords(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = 12345", "\"Twelve Thousand Three Hundred Forty Five\"", []() -> std::string {
        Solution solver;
        auto num = 12345;
        auto lc_result = lc::timed([&] { return solver.numberToWords(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "num = 1234567", "\"One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven\"", []() -> std::string {
        Solution solver;
        auto num = 1234567;
        auto lc_result = lc::timed([&] { return solver.numberToWords(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
