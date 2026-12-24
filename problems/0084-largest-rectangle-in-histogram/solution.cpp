// ============================================================
// LeetCode 84. 柱状图中最大的矩形 (Largest Rectangle in Histogram)
// 难度：困难    标签：栈、数组、单调栈、区间最值查询
// 链接：https://leetcode.cn/problems/largest-rectangle-in-histogram/
// ============================================================
// 用法：./lc run 84      编译并运行样例
//       ./lc bench 84    分析执行用时与内存消耗
//       ./lc show 84 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("84. 柱状图中最大的矩形 (Largest Rectangle in Histogram)");
    suite.add("样例 1", "heights = [2,1,5,6,2,3]", "10", []() -> std::string {
        Solution solver;
        vector<int> heights = {2, 1, 5, 6, 2, 3};
        auto lc_result = lc::timed([&] { return solver.largestRectangleArea(heights); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "heights = [2,4]", "4", []() -> std::string {
        Solution solver;
        vector<int> heights = {2, 4};
        auto lc_result = lc::timed([&] { return solver.largestRectangleArea(heights); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
