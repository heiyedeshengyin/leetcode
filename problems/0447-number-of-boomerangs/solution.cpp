// ============================================================
// LeetCode 447. 回旋镖的数量 (Number of Boomerangs)
// 难度：中等    标签：数组、哈希表、数学
// 链接：https://leetcode.cn/problems/number-of-boomerangs/
// ============================================================
// 用法：./lc run 447      编译并运行样例
//       ./lc bench 447    分析执行用时与内存消耗
//       ./lc show 447 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numberOfBoomerangs(vector<vector<int>>& points) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("447. 回旋镖的数量 (Number of Boomerangs)");
    suite.add("样例 1", "points = [[0,0],[1,0],[2,0]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{0, 0}, {1, 0}, {2, 0}};
        auto lc_result = lc::timed([&] { return solver.numberOfBoomerangs(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "points = [[1,1],[2,2],[3,3]]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 1}, {2, 2}, {3, 3}};
        auto lc_result = lc::timed([&] { return solver.numberOfBoomerangs(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "points = [[1,1]]", "0", []() -> std::string {
        Solution solver;
        vector<vector<int>> points = {{1, 1}};
        auto lc_result = lc::timed([&] { return solver.numberOfBoomerangs(points); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
