// ============================================================
// LeetCode 453. 最小操作次数使数组元素相等 (Minimum Moves to Equal Array Elements)
// 难度：中等    标签：数组、数学
// 链接：https://leetcode.cn/problems/minimum-moves-to-equal-array-elements/
// ============================================================
// 用法：./lc run 453      编译并运行样例
//       ./lc bench 453    分析执行用时与内存消耗
//       ./lc show 453 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minMoves(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("453. 最小操作次数使数组元素相等 (Minimum Moves to Equal Array Elements)");
    suite.add("样例 1", "nums = [1,2,3]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        auto lc_result = lc::timed([&] { return solver.minMoves(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,1,1]", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 1};
        auto lc_result = lc::timed([&] { return solver.minMoves(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
