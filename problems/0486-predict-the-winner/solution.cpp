// ============================================================
// LeetCode 486. 预测赢家 (Predict the Winner)
// 难度：中等    标签：递归、极小化极大、数组、数学、动态规划、博弈、零和博弈
// 链接：https://leetcode.cn/problems/predict-the-winner/
// ============================================================
// 用法：./lc run 486      编译并运行样例
//       ./lc bench 486    分析执行用时与内存消耗
//       ./lc show 486 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("486. 预测赢家 (Predict the Winner)");
    suite.add("样例 1", "nums = [1,5,2]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 2};
        auto lc_result = lc::timed([&] { return solver.predictTheWinner(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,5,233,7]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 233, 7};
        auto lc_result = lc::timed([&] { return solver.predictTheWinner(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
