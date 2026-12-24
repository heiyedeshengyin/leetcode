// ============================================================
// LeetCode 495. 提莫攻击 (Teemo Attacking)
// 难度：简单    标签：数组、模拟
// 链接：https://leetcode.cn/problems/teemo-attacking/
// ============================================================
// 用法：./lc run 495      编译并运行样例
//       ./lc bench 495    分析执行用时与内存消耗
//       ./lc show 495 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findPoisonedDuration(vector<int>& timeSeries, int duration) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("495. 提莫攻击 (Teemo Attacking)");
    suite.add("样例 1", "timeSeries = [1,4], duration = 2", "4", []() -> std::string {
        Solution solver;
        vector<int> timeSeries = {1, 4};
        auto duration = 2;
        auto lc_result = lc::timed([&] { return solver.findPoisonedDuration(timeSeries, duration); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "timeSeries = [1,2], duration = 2", "3", []() -> std::string {
        Solution solver;
        vector<int> timeSeries = {1, 2};
        auto duration = 2;
        auto lc_result = lc::timed([&] { return solver.findPoisonedDuration(timeSeries, duration); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
