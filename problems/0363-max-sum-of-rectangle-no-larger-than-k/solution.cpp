// ============================================================
// LeetCode 363. 矩形区域不超过 K 的最大数值和 (Max Sum of Rectangle No Larger Than K)
// 难度：困难    标签：数组、二分查找、矩阵、有序集合、前缀和
// 链接：https://leetcode.cn/problems/max-sum-of-rectangle-no-larger-than-k/
// ============================================================
// 用法：./lc run 363      编译并运行样例
//       ./lc bench 363    分析执行用时与内存消耗
//       ./lc show 363 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("363. 矩形区域不超过 K 的最大数值和 (Max Sum of Rectangle No Larger Than K)");
    suite.add("样例 1", "matrix = [[1,0,1],[0,-2,3]], k = 2", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 0, 1}, {0, -2, 3}};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.maxSumSubmatrix(matrix, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[2,2,-1]], k = 3", "3", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{2, 2, -1}};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.maxSumSubmatrix(matrix, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
