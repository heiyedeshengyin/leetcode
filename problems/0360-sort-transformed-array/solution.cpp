// ============================================================
// LeetCode 360. 有序转化数组 (Sort Transformed Array)
// 难度：中等    标签：数组、数学、双指针、排序
// 链接：https://leetcode.cn/problems/sort-transformed-array/
// ============================================================
// 用法：./lc run 360      编译并运行样例
//       ./lc bench 360    分析执行用时与内存消耗
//       ./lc show 360 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> sortTransformedArray(vector<int>& nums, int a, int b, int c) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("360. 有序转化数组 (Sort Transformed Array)");
    suite.add_manual("样例 1", "[-4,-2,2,4]\n1\n3\n5", []() -> std::string {
        Solution solver;
        vector<int> nums = {-4, -2, 2, 4};
        auto a = 1;
        auto b = 3;
        auto c = 5;
        auto lc_result = lc::timed([&] { return solver.sortTransformedArray(nums, a, b, c); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[-4,-2,2,4]\n-1\n3\n5", []() -> std::string {
        Solution solver;
        vector<int> nums = {-4, -2, 2, 4};
        auto a = -1;
        auto b = 3;
        auto c = 5;
        auto lc_result = lc::timed([&] { return solver.sortTransformedArray(nums, a, b, c); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
