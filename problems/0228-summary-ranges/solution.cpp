// ============================================================
// LeetCode 228. 汇总区间 (Summary Ranges)
// 难度：简单    标签：数组
// 链接：https://leetcode.cn/problems/summary-ranges/
// ============================================================
// 用法：./lc run 228      编译并运行样例
//       ./lc bench 228    分析执行用时与内存消耗
//       ./lc show 228 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("228. 汇总区间 (Summary Ranges)");
    suite.add("样例 1", "nums = [0,1,2,4,5,7]", "[\"0->2\",\"4->5\",\"7\"]", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1, 2, 4, 5, 7};
        auto lc_result = lc::timed([&] { return solver.summaryRanges(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,2,3,4,6,8,9]", "[\"0\",\"2->4\",\"6\",\"8->9\"]", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 2, 3, 4, 6, 8, 9};
        auto lc_result = lc::timed([&] { return solver.summaryRanges(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
