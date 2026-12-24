// ============================================================
// LeetCode 168. Excel 表列名称 (Excel Sheet Column Title)
// 难度：简单    标签：数学、字符串
// 链接：https://leetcode.cn/problems/excel-sheet-column-title/
// ============================================================
// 用法：./lc run 168      编译并运行样例
//       ./lc bench 168    分析执行用时与内存消耗
//       ./lc show 168 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string convertToTitle(int columnNumber) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("168. Excel 表列名称 (Excel Sheet Column Title)");
    suite.add("样例 1", "columnNumber = 1", "\"A\"", []() -> std::string {
        Solution solver;
        auto columnNumber = 1;
        auto lc_result = lc::timed([&] { return solver.convertToTitle(columnNumber); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "columnNumber = 28", "\"AB\"", []() -> std::string {
        Solution solver;
        auto columnNumber = 28;
        auto lc_result = lc::timed([&] { return solver.convertToTitle(columnNumber); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "columnNumber = 701", "\"ZY\"", []() -> std::string {
        Solution solver;
        auto columnNumber = 701;
        auto lc_result = lc::timed([&] { return solver.convertToTitle(columnNumber); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
