// ============================================================
// LeetCode 118. 杨辉三角 (Pascal's Triangle)
// 难度：简单    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/pascals-triangle/
// ============================================================
// 用法：./lc run 118      编译并运行样例
//       ./lc bench 118    分析执行用时与内存消耗
//       ./lc show 118 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("118. 杨辉三角 (Pascal's Triangle)");
    suite.add("样例 1", "numRows = 5", "[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]", []() -> std::string {
        Solution solver;
        auto numRows = 5;
        auto lc_result = lc::timed([&] { return solver.generate(numRows); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "numRows = 1", "[[1]]", []() -> std::string {
        Solution solver;
        auto numRows = 1;
        auto lc_result = lc::timed([&] { return solver.generate(numRows); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
