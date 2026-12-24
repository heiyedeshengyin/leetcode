// ============================================================
// LeetCode 407. 接雨水 II (Trapping Rain Water II)
// 难度：困难    标签：广度优先搜索、数组、矩阵、堆（优先队列）
// 链接：https://leetcode.cn/problems/trapping-rain-water-ii/
// ============================================================
// 用法：./lc run 407      编译并运行样例
//       ./lc bench 407    分析执行用时与内存消耗
//       ./lc show 407 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("407. 接雨水 II (Trapping Rain Water II)");
    suite.add("样例 1", "heightMap = [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]", "4", []() -> std::string {
        Solution solver;
        vector<vector<int>> heightMap = {{1, 4, 3, 1, 3, 2}, {3, 2, 1, 3, 2, 4}, {2, 3, 3, 2, 3, 1}};
        auto lc_result = lc::timed([&] { return solver.trapRainWater(heightMap); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "heightMap = [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]", "10", []() -> std::string {
        Solution solver;
        vector<vector<int>> heightMap = {{3, 3, 3, 3, 3}, {3, 2, 2, 2, 3}, {3, 2, 1, 2, 3}, {3, 2, 2, 2, 3}, {3, 3, 3, 3, 3}};
        auto lc_result = lc::timed([&] { return solver.trapRainWater(heightMap); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
