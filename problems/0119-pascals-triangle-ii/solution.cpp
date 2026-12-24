// ============================================================
// LeetCode 119. 杨辉三角 II (Pascal's Triangle II)
// 难度：简单    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/pascals-triangle-ii/
// ============================================================
// 用法：./lc run 119      编译并运行样例
//       ./lc bench 119    分析执行用时与内存消耗
//       ./lc show 119 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> getRow(int rowIndex) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("119. 杨辉三角 II (Pascal's Triangle II)");
    suite.add("样例 1", "rowIndex = 3", "[1,3,3,1]", []() -> std::string {
        Solution solver;
        auto rowIndex = 3;
        auto lc_result = lc::timed([&] { return solver.getRow(rowIndex); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "rowIndex = 0", "[1]", []() -> std::string {
        Solution solver;
        auto rowIndex = 0;
        auto lc_result = lc::timed([&] { return solver.getRow(rowIndex); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "rowIndex = 1", "[1,1]", []() -> std::string {
        Solution solver;
        auto rowIndex = 1;
        auto lc_result = lc::timed([&] { return solver.getRow(rowIndex); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
