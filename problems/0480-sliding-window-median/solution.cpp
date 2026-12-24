// ============================================================
// LeetCode 480. 滑动窗口中位数 (Sliding Window Median)
// 难度：困难    标签：数组、哈希表、树堆、滑动窗口、堆（优先队列）
// 链接：https://leetcode.cn/problems/sliding-window-median/
// ============================================================
// 用法：./lc run 480      编译并运行样例
//       ./lc bench 480    分析执行用时与内存消耗
//       ./lc show 480 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：浮点结果默认按 1e-5 容差比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("480. 滑动窗口中位数 (Sliding Window Median)");
    suite.add("样例 1", "nums = [1,3,-1,-3,5,3,6,7], k = 3", "[1.0,-1.0,-1.0,3.0,5.0,6.0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.medianSlidingWindow(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 2", "nums = [1,2,3,4,2,3,1,4,2], k = 3", "[2.0,3.0,3.0,3.0,2.0,3.0,2.0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4, 2, 3, 1, 4, 2};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.medianSlidingWindow(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    return suite.run(argc, argv);
}
