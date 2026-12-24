// ============================================================
// LeetCode 56. 合并区间 (Merge Intervals)
// 难度：中等    标签：数组、排序、快速排序
// 链接：https://leetcode.cn/problems/merge-intervals/
// ============================================================
// 用法：./lc run 56      编译并运行样例
//       ./lc bench 56    分析执行用时与内存消耗
//       ./lc show 56 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("56. 合并区间 (Merge Intervals)");
    suite.add("样例 1", "intervals = [[1,3],[2,6],[8,10],[15,18]]", "[[1,6],[8,10],[15,18]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
        auto lc_result = lc::timed([&] { return solver.merge(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "intervals = [[1,4],[4,5]]", "[[1,5]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 4}, {4, 5}};
        auto lc_result = lc::timed([&] { return solver.merge(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "intervals = [[4,7],[1,4]]", "[[1,7]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{4, 7}, {1, 4}};
        auto lc_result = lc::timed([&] { return solver.merge(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
