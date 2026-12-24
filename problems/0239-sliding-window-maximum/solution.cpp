// ============================================================
// LeetCode 239. 滑动窗口最大值 (Sliding Window Maximum)
// 难度：困难    标签：队列、数组、滑动窗口、单调队列、堆（优先队列）、区间最值查询
// 链接：https://leetcode.cn/problems/sliding-window-maximum/
// ============================================================
// 用法：./lc run 239      编译并运行样例
//       ./lc bench 239    分析执行用时与内存消耗
//       ./lc show 239 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("239. 滑动窗口最大值 (Sliding Window Maximum)");
    suite.add("样例 1", "nums = [1,3,-1,-3,5,3,6,7], k = 3", "[3,3,5,5,6,7]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.maxSlidingWindow(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1], k = 1", "[1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.maxSlidingWindow(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
