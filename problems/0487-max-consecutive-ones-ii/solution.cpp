// ============================================================
// LeetCode 487. 最大连续1的个数 II (Max Consecutive Ones II)
// 难度：中等    标签：数组、动态规划、滑动窗口
// 链接：https://leetcode.cn/problems/max-consecutive-ones-ii/
// ============================================================
// 用法：./lc run 487      编译并运行样例
//       ./lc bench 487    分析执行用时与内存消耗
//       ./lc show 487 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("487. 最大连续1的个数 II (Max Consecutive Ones II)");
    suite.add_manual("样例 1", "[1,0,1,1,0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 0, 1, 1, 0};
        auto lc_result = lc::timed([&] { return solver.findMaxConsecutiveOnes(nums); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[1,0,1,1,0,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 0, 1, 1, 0, 1};
        auto lc_result = lc::timed([&] { return solver.findMaxConsecutiveOnes(nums); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
