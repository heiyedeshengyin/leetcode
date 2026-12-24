// ============================================================
// LeetCode 435. 无重叠区间 (Non-overlapping Intervals)
// 难度：中等    标签：贪心、数组、动态规划、排序
// 链接：https://leetcode.cn/problems/non-overlapping-intervals/
// ============================================================
// 用法：./lc run 435      编译并运行样例
//       ./lc bench 435    分析执行用时与内存消耗
//       ./lc show 435 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("435. 无重叠区间 (Non-overlapping Intervals)");
    suite.add("样例 1", "intervals = [[1,2],[2,3],[3,4],[1,3]]", "1", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 2}, {2, 3}, {3, 4}, {1, 3}};
        auto lc_result = lc::timed([&] { return solver.eraseOverlapIntervals(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "intervals = [ [1,2], [1,2], [1,2] ]", "2", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 2}, {1, 2}, {1, 2}};
        auto lc_result = lc::timed([&] { return solver.eraseOverlapIntervals(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "intervals = [ [1,2], [2,3] ]", "0", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 2}, {2, 3}};
        auto lc_result = lc::timed([&] { return solver.eraseOverlapIntervals(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
