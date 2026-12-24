// ============================================================
// LeetCode 120. 三角形最小路径和 (Triangle)
// 难度：中等    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/triangle/
// ============================================================
// 用法：./lc run 120      编译并运行样例
//       ./lc bench 120    分析执行用时与内存消耗
//       ./lc show 120 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("120. 三角形最小路径和 (Triangle)");
    suite.add("样例 1", "triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]", "11", []() -> std::string {
        Solution solver;
        vector<vector<int>> triangle = {{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}};
        auto lc_result = lc::timed([&] { return solver.minimumTotal(triangle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "triangle = [[-10]]", "-10", []() -> std::string {
        Solution solver;
        vector<vector<int>> triangle = {{-10}};
        auto lc_result = lc::timed([&] { return solver.minimumTotal(triangle); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
