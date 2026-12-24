// ============================================================
// LeetCode 311. 稀疏矩阵的乘法 (Sparse Matrix Multiplication)
// 难度：中等    标签：数组、哈希表、线性代数、矩阵
// 链接：https://leetcode.cn/problems/sparse-matrix-multiplication/
// ============================================================
// 用法：./lc run 311      编译并运行样例
//       ./lc bench 311    分析执行用时与内存消耗
//       ./lc show 311 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> multiply(vector<vector<int>>& mat1, vector<vector<int>>& mat2) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("311. 稀疏矩阵的乘法 (Sparse Matrix Multiplication)");
    suite.add_manual("样例 1", "[[1,0,0],[-1,0,3]]\n[[7,0,0],[0,0,0],[0,0,1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> mat1 = {{1, 0, 0}, {-1, 0, 3}};
        vector<vector<int>> mat2 = {{7, 0, 0}, {0, 0, 0}, {0, 0, 1}};
        auto lc_result = lc::timed([&] { return solver.multiply(mat1, mat2); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[0]]\n[[0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> mat1 = {{0}};
        vector<vector<int>> mat2 = {{0}};
        auto lc_result = lc::timed([&] { return solver.multiply(mat1, mat2); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
