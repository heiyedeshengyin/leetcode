// ============================================================
// LeetCode 55. 跳跃游戏 (Jump Game)
// 难度：中等    标签：贪心、数组、动态规划
// 链接：https://leetcode.cn/problems/jump-game/
// ============================================================
// 用法：./lc run 55      编译并运行样例
//       ./lc bench 55    分析执行用时与内存消耗
//       ./lc show 55 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canJump(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("55. 跳跃游戏 (Jump Game)");
    suite.add("样例 1", "nums = [2,3,1,1,4]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 3, 1, 1, 4};
        auto lc_result = lc::timed([&] { return solver.canJump(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,2,1,0,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 1, 0, 4};
        auto lc_result = lc::timed([&] { return solver.canJump(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
