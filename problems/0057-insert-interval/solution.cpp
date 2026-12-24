// ============================================================
// LeetCode 57. 插入区间 (Insert Interval)
// 难度：中等    标签：数组
// 链接：https://leetcode.cn/problems/insert-interval/
// ============================================================
// 用法：./lc run 57      编译并运行样例
//       ./lc bench 57    分析执行用时与内存消耗
//       ./lc show 57 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("57. 插入区间 (Insert Interval)");
    suite.add("样例 1", "intervals = [[1,3],[6,9]], newInterval = [2,5]", "[[1,5],[6,9]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 3}, {6, 9}};
        vector<int> newInterval = {2, 5};
        auto lc_result = lc::timed([&] { return solver.insert(intervals, newInterval); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]", "[[1,2],[3,10],[12,16]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
        vector<int> newInterval = {4, 8};
        auto lc_result = lc::timed([&] { return solver.insert(intervals, newInterval); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
