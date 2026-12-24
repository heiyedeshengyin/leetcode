// ============================================================
// LeetCode 171. Excel 表列序号 (Excel Sheet Column Number)
// 难度：简单    标签：数学、字符串
// 链接：https://leetcode.cn/problems/excel-sheet-column-number/
// ============================================================
// 用法：./lc run 171      编译并运行样例
//       ./lc bench 171    分析执行用时与内存消耗
//       ./lc show 171 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int titleToNumber(string columnTitle) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("171. Excel 表列序号 (Excel Sheet Column Number)");
    suite.add("样例 1", "columnTitle = \"A\"", "1", []() -> std::string {
        Solution solver;
        auto columnTitle = "A";
        auto lc_result = lc::timed([&] { return solver.titleToNumber(columnTitle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "columnTitle = \"AB\"", "28", []() -> std::string {
        Solution solver;
        auto columnTitle = "AB";
        auto lc_result = lc::timed([&] { return solver.titleToNumber(columnTitle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "columnTitle = \"ZY\"", "701", []() -> std::string {
        Solution solver;
        auto columnTitle = "ZY";
        auto lc_result = lc::timed([&] { return solver.titleToNumber(columnTitle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
