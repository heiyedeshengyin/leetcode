// ============================================================
// LeetCode 16. 最接近的三数之和 (3Sum Closest)
// 难度：中等    标签：数组、双指针、排序
// 链接：https://leetcode.cn/problems/3sum-closest/
// ============================================================
// 用法：./lc run 16      编译并运行样例
//       ./lc bench 16    分析执行用时与内存消耗
//       ./lc show 16 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("16. 最接近的三数之和 (3Sum Closest)");
    suite.add("样例 1", "nums = [-1,2,1,-4], target = 1", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, 2, 1, -4};
        auto target = 1;
        auto lc_result = lc::timed([&] { return solver.threeSumClosest(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,0,0], target = 1", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 0, 0};
        auto target = 1;
        auto lc_result = lc::timed([&] { return solver.threeSumClosest(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
