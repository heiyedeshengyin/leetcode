// ============================================================
// LeetCode 149. 直线上最多的点数 (Max Points on a Line)
// 难度：困难    标签：几何、数组、哈希表、数学、最大公约数、欧几里得算法
// 链接：https://leetcode.cn/problems/max-points-on-a-line/
// ============================================================
// 用法：./lc run 149      编译并运行样例
//       ./lc bench 149    分析执行用时与内存消耗
//       ./lc show 149 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("149. 直线上最多的点数 (Max Points on a Line)");
    suite.add("样例 1", "points = [[1,1],[2,2],[3,3]]", "3", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 1}, {2, 2}, {3, 3}};
        auto lc_result = lc::timed([&] { return solver.maxPoints(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
        auto lc_result = lc::timed([&] { return solver.maxPoints(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
