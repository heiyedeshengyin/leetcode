// ============================================================
// LeetCode 6. Z 字形变换 (Zigzag Conversion)
// 难度：中等    标签：字符串
// 链接：https://leetcode.cn/problems/zigzag-conversion/
// ============================================================
// 用法：./lc run 6      编译并运行样例
//       ./lc bench 6    分析执行用时与内存消耗
//       ./lc show 6 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string convert(string s, int numRows) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("6. Z 字形变换 (Zigzag Conversion)");
    suite.add("样例 1", "s = \"PAYPALISHIRING\", numRows = 3", "\"PAHNAPLSIIGYIR\"", []() -> std::string {
        Solution solver;
        auto s = "PAYPALISHIRING";
        auto numRows = 3;
        auto lc_result = lc::timed([&] { return solver.convert(s, numRows); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"PAYPALISHIRING\", numRows = 4", "\"PINALSIGYAHRPI\"", []() -> std::string {
        Solution solver;
        auto s = "PAYPALISHIRING";
        auto numRows = 4;
        auto lc_result = lc::timed([&] { return solver.convert(s, numRows); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"A\", numRows = 1", "\"A\"", []() -> std::string {
        Solution solver;
        auto s = "A";
        auto numRows = 1;
        auto lc_result = lc::timed([&] { return solver.convert(s, numRows); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
