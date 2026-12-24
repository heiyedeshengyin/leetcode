// ============================================================
// LeetCode 436. 寻找右区间 (Find Right Interval)
// 难度：中等    标签：数组、二分查找、排序
// 链接：https://leetcode.cn/problems/find-right-interval/
// ============================================================
// 用法：./lc run 436      编译并运行样例
//       ./lc bench 436    分析执行用时与内存消耗
//       ./lc show 436 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("436. 寻找右区间 (Find Right Interval)");
    suite.add("样例 1", "intervals = [[1,2]]", "[-1]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 2}};
        auto lc_result = lc::timed([&] { return solver.findRightInterval(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "intervals = [[3,4],[2,3],[1,2]]", "[-1,0,1]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{3, 4}, {2, 3}, {1, 2}};
        auto lc_result = lc::timed([&] { return solver.findRightInterval(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "intervals = [[1,4],[2,3],[3,4]]", "[-1,2,-1]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{1, 4}, {2, 3}, {3, 4}};
        auto lc_result = lc::timed([&] { return solver.findRightInterval(intervals); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
