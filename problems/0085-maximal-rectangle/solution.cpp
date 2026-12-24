// ============================================================
// LeetCode 85. 最大矩形 (Maximal Rectangle)
// 难度：困难    标签：栈、数组、动态规划、矩阵、单调栈
// 链接：https://leetcode.cn/problems/maximal-rectangle/
// ============================================================
// 用法：./lc run 85      编译并运行样例
//       ./lc bench 85    分析执行用时与内存消耗
//       ./lc show 85 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("85. 最大矩形 (Maximal Rectangle)");
    suite.add("样例 1", "matrix = [[\"1\",\"0\",\"1\",\"0\",\"0\"],[\"1\",\"0\",\"1\",\"1\",\"1\"],[\"1\",\"1\",\"1\",\"1\",\"1\"],[\"1\",\"0\",\"0\",\"1\",\"0\"]]", "6", []() -> std::string {
        Solution solver;
        vector<vector<char>> matrix = {{'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}};
        auto lc_result = lc::timed([&] { return solver.maximalRectangle(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[\"0\"]]", "0", []() -> std::string {
        Solution solver;
        vector<vector<char>> matrix = {{'0'}};
        auto lc_result = lc::timed([&] { return solver.maximalRectangle(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "matrix = [[\"1\"]]", "1", []() -> std::string {
        Solution solver;
        vector<vector<char>> matrix = {{'1'}};
        auto lc_result = lc::timed([&] { return solver.maximalRectangle(matrix); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
