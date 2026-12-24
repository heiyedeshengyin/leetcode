// ============================================================
// LeetCode 218. 天际线问题 (The Skyline Problem)
// 难度：困难    标签：树状数组、线段树、数组、分治、有序集合、排序、扫描线、堆（优先队列）
// 链接：https://leetcode.cn/problems/the-skyline-problem/
// ============================================================
// 用法：./lc run 218      编译并运行样例
//       ./lc bench 218    分析执行用时与内存消耗
//       ./lc show 218 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("218. 天际线问题 (The Skyline Problem)");
    suite.add("样例 1", "buildings = [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]", "[[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> buildings = {{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};
        auto lc_result = lc::timed([&] { return solver.getSkyline(buildings); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "buildings = [[0,2,3],[2,5,3]]", "[[0,3],[5,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> buildings = {{0, 2, 3}, {2, 5, 3}};
        auto lc_result = lc::timed([&] { return solver.getSkyline(buildings); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
