// ============================================================
// LeetCode 42. 接雨水 (Trapping Rain Water)
// 难度：困难    标签：栈、数组、双指针、动态规划、单调栈
// 链接：https://leetcode.cn/problems/trapping-rain-water/
// ============================================================
// 用法：./lc run 42      编译并运行样例
//       ./lc bench 42    分析执行用时与内存消耗
//       ./lc show 42 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int trap(vector<int>& height) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("42. 接雨水 (Trapping Rain Water)");
    suite.add("样例 1", "height = [0,1,0,2,1,0,1,3,2,1,2,1]", "6", []() -> std::string {
        Solution solver;
        vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
        auto lc_result = lc::timed([&] { return solver.trap(height); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "height = [4,2,0,3,2,5]", "9", []() -> std::string {
        Solution solver;
        vector<int> height = {4, 2, 0, 3, 2, 5};
        auto lc_result = lc::timed([&] { return solver.trap(height); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
