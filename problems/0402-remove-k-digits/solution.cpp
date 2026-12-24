// ============================================================
// LeetCode 402. 移掉 K 位数字 (Remove K Digits)
// 难度：中等    标签：栈、贪心、字符串、单调栈
// 链接：https://leetcode.cn/problems/remove-k-digits/
// ============================================================
// 用法：./lc run 402      编译并运行样例
//       ./lc bench 402    分析执行用时与内存消耗
//       ./lc show 402 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string removeKdigits(string num, int k) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("402. 移掉 K 位数字 (Remove K Digits)");
    suite.add("样例 1", "num = \"1432219\", k = 3", "\"1219\"", []() -> std::string {
        Solution solver;
        auto num = "1432219";
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.removeKdigits(num, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = \"10200\", k = 1", "\"200\"", []() -> std::string {
        Solution solver;
        auto num = "10200";
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.removeKdigits(num, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "num = \"10\", k = 2", "\"0\"", []() -> std::string {
        Solution solver;
        auto num = "10";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.removeKdigits(num, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
