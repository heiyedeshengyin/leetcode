// ============================================================
// LeetCode 179. 最大数 (Largest Number)
// 难度：中等    标签：贪心、数组、字符串、排序
// 链接：https://leetcode.cn/problems/largest-number/
// ============================================================
// 用法：./lc run 179      编译并运行样例
//       ./lc bench 179    分析执行用时与内存消耗
//       ./lc show 179 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string largestNumber(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("179. 最大数 (Largest Number)");
    suite.add("样例 1", "nums = [10,2]", "\"210\"", []() -> std::string {
        Solution solver;
        vector<int> nums = {10, 2};
        auto lc_result = lc::timed([&] { return solver.largestNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,30,34,5,9]", "\"9534330\"", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 30, 34, 5, 9};
        auto lc_result = lc::timed([&] { return solver.largestNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
