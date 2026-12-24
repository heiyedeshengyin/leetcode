// ============================================================
// LeetCode 452. 用最少数量的箭引爆气球 (Minimum Number of Arrows to Burst Balloons)
// 难度：中等    标签：贪心、数组、排序
// 链接：https://leetcode.cn/problems/minimum-number-of-arrows-to-burst-balloons/
// ============================================================
// 用法：./lc run 452      编译并运行样例
//       ./lc bench 452    分析执行用时与内存消耗
//       ./lc show 452 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("452. 用最少数量的箭引爆气球 (Minimum Number of Arrows to Burst Balloons)");
    suite.add("样例 1", "points = [[10,16],[2,8],[1,6],[7,12]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{10, 16}, {2, 8}, {1, 6}, {7, 12}};
        auto lc_result = lc::timed([&] { return solver.findMinArrowShots(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "points = [[1,2],[3,4],[5,6],[7,8]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
        auto lc_result = lc::timed([&] { return solver.findMinArrowShots(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "points = [[1,2],[2,3],[3,4],[4,5]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 2}, {2, 3}, {3, 4}, {4, 5}};
        auto lc_result = lc::timed([&] { return solver.findMinArrowShots(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
