// ============================================================
// LeetCode 378. 有序矩阵中第 K 小的元素 (Kth Smallest Element in a Sorted Matrix)
// 难度：中等    标签：数组、二分查找、矩阵、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/kth-smallest-element-in-a-sorted-matrix/
// ============================================================
// 用法：./lc run 378      编译并运行样例
//       ./lc bench 378    分析执行用时与内存消耗
//       ./lc show 378 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("378. 有序矩阵中第 K 小的元素 (Kth Smallest Element in a Sorted Matrix)");
    suite.add("样例 1", "matrix = [[1,5,9],[10,11,13],[12,13,15]], k = 8", "13", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}};
        auto k = 8;
        auto lc_result = lc::timed([&] { return solver.kthSmallest(matrix, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[-5]], k = 1", "-5", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{-5}};
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.kthSmallest(matrix, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
