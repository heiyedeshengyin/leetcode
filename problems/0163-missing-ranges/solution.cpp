// ============================================================
// LeetCode 163. 缺失的区间 (Missing Ranges)
// 难度：简单    标签：数组
// 链接：https://leetcode.cn/problems/missing-ranges/
// ============================================================
// 用法：./lc run 163      编译并运行样例
//       ./lc bench 163    分析执行用时与内存消耗
//       ./lc show 163 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> findMissingRanges(vector<int>& nums, int lower, int upper) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("163. 缺失的区间 (Missing Ranges)");
    suite.add_manual("样例 1", "[0,1,3,50,75]\n0\n99", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1, 3, 50, 75};
        auto lower = 0;
        auto upper = 99;
        auto lc_result = lc::timed([&] { return solver.findMissingRanges(nums, lower, upper); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[-1]\n-1\n-1", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1};
        auto lower = -1;
        auto upper = -1;
        auto lc_result = lc::timed([&] { return solver.findMissingRanges(nums, lower, upper); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
