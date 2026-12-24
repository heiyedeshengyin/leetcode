// ============================================================
// LeetCode 48. 旋转图像 (Rotate Image)
// 难度：中等    标签：数组、数学、矩阵
// 链接：https://leetcode.cn/problems/rotate-image/
// ============================================================
// 用法：./lc run 48      编译并运行样例
//       ./lc bench 48    分析执行用时与内存消耗
//       ./lc show 48 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("48. 旋转图像 (Rotate Image)");
    suite.add("样例 1", "matrix = [[1,2,3],[4,5,6],[7,8,9]]", "[[7,4,1],[8,5,2],[9,6,3]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        lc::timed([&] { solver.rotate(matrix); });
        return lc::to_json(matrix);
    }, lc::Compare::Exact);
    suite.add("样例 2", "matrix = [[5,1,9,11],[2,4,8,10],[13,3,6,7],[15,14,12,16]]", "[[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> matrix = {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
        lc::timed([&] { solver.rotate(matrix); });
        return lc::to_json(matrix);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
