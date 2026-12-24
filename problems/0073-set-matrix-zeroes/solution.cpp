// ============================================================
// LeetCode 73. 矩阵置零 (Set Matrix Zeroes)
// 难度：中等    标签：数组、哈希表、矩阵
// 链接：https://leetcode.cn/problems/set-matrix-zeroes/
// ============================================================
// 用法：./lc run 73      编译并运行样例
//       ./lc bench 73    分析执行用时与内存消耗
//       ./lc show 73 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("73. 矩阵置零 (Set Matrix Zeroes)");
    suite.add("样例 1", "matrix = [[1,1,1],[1,0,1],[1,1,1]]", "[[1,0,1],[0,0,0],[1,0,1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
        lc::timed([&] { solver.setZeroes(matrix); });
        return lc::to_json(matrix);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]", "[[0,0,0,0],[0,4,5,0],[0,3,1,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
        lc::timed([&] { solver.setZeroes(matrix); });
        return lc::to_json(matrix);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
