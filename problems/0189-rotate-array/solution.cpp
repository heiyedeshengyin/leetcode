// ============================================================
// LeetCode 189. 轮转数组 (Rotate Array)
// 难度：中等    标签：数组、数学、双指针
// 链接：https://leetcode.cn/problems/rotate-array/
// ============================================================
// 用法：./lc run 189      编译并运行样例
//       ./lc bench 189    分析执行用时与内存消耗
//       ./lc show 189 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("189. 轮转数组 (Rotate Array)");
    suite.add("样例 1", "nums = [1,2,3,4,5,6,7], k = 3", "[5,6,7,1,2,3,4]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4, 5, 6, 7};
        auto k = 3;
        lc::timed([&] { solver.rotate(nums, k); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [-1,-100,3,99], k = 2", "[3,99,-1,-100]", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, -100, 3, 99};
        auto k = 2;
        lc::timed([&] { solver.rotate(nums, k); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
