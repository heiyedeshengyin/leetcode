// ============================================================
// LeetCode 74. 搜索二维矩阵 (Search a 2D Matrix)
// 难度：中等    标签：数组、二分查找、矩阵
// 链接：https://leetcode.cn/problems/search-a-2d-matrix/
// ============================================================
// 用法：./lc run 74      编译并运行样例
//       ./lc bench 74    分析执行用时与内存消耗
//       ./lc show 74 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("74. 搜索二维矩阵 (Search a 2D Matrix)");
    suite.add("样例 1", "matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3", "true", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
        auto target = 3;
        auto lc_result = lc::timed([&] { return solver.searchMatrix(matrix, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 13", "false", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
        auto target = 13;
        auto lc_result = lc::timed([&] { return solver.searchMatrix(matrix, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
