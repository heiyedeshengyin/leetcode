// ============================================================
// LeetCode 67. 二进制求和 (Add Binary)
// 难度：中等    标签：位运算、数学、字符串、模拟
// 链接：https://leetcode.cn/problems/add-binary/
// ============================================================
// 用法：./lc run 67      编译并运行样例
//       ./lc bench 67    分析执行用时与内存消耗
//       ./lc show 67 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string addBinary(string a, string b) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("67. 二进制求和 (Add Binary)");
    suite.add("样例 1", "a = \"11\", b = \"1\"", "\"100\"", []() -> std::string {
        Solution solver;
        auto a = "11";
        auto b = "1";
        auto lc_result = lc::timed([&] { return solver.addBinary(a, b); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "a = \"1010\", b = \"1011\"", "\"10101\"", []() -> std::string {
        Solution solver;
        auto a = "1010";
        auto b = "1011";
        auto lc_result = lc::timed([&] { return solver.addBinary(a, b); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
