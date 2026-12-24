// ============================================================
// LeetCode 17. 电话号码的字母组合 (Letter Combinations of a Phone Number)
// 难度：中等    标签：哈希表、字符串、回溯
// 链接：https://leetcode.cn/problems/letter-combinations-of-a-phone-number/
// ============================================================
// 用法：./lc run 17      编译并运行样例
//       ./lc bench 17    分析执行用时与内存消耗
//       ./lc show 17 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("17. 电话号码的字母组合 (Letter Combinations of a Phone Number)");
    suite.add("样例 1", "digits = \"23\"", "[\"ad\",\"ae\",\"af\",\"bd\",\"be\",\"bf\",\"cd\",\"ce\",\"cf\"]", []() -> std::string {
        Solution solver;
        auto digits = "23";
        auto lc_result = lc::timed([&] { return solver.letterCombinations(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "digits = \"2\"", "[\"a\",\"b\",\"c\"]", []() -> std::string {
        Solution solver;
        auto digits = "2";
        auto lc_result = lc::timed([&] { return solver.letterCombinations(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
