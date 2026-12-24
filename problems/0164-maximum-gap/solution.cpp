// ============================================================
// LeetCode 164. 最大间距 (Maximum Gap)
// 难度：中等    标签：数组、桶排序、基数排序、排序、抽屉原理
// 链接：https://leetcode.cn/problems/maximum-gap/
// ============================================================
// 用法：./lc run 164      编译并运行样例
//       ./lc bench 164    分析执行用时与内存消耗
//       ./lc show 164 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("164. 最大间距 (Maximum Gap)");
    suite.add("样例 1", "nums = [3,6,9,1]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 6, 9, 1};
        auto lc_result = lc::timed([&] { return solver.maximumGap(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [10]", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {10};
        auto lc_result = lc::timed([&] { return solver.maximumGap(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
