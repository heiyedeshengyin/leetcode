// ============================================================
// LeetCode 396. 旋转函数 (Rotate Function)
// 难度：中等    标签：数组、数学、动态规划
// 链接：https://leetcode.cn/problems/rotate-function/
// ============================================================
// 用法：./lc run 396      编译并运行样例
//       ./lc bench 396    分析执行用时与内存消耗
//       ./lc show 396 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxRotateFunction(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("396. 旋转函数 (Rotate Function)");
    suite.add("样例 1", "nums = [4,3,2,6]", "26", []() -> std::string {
        Solution solver;
        vector<int> nums = {4, 3, 2, 6};
        auto lc_result = lc::timed([&] { return solver.maxRotateFunction(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [100]", "0", []() -> std::string {
        Solution solver;
        vector<int> nums = {100};
        auto lc_result = lc::timed([&] { return solver.maxRotateFunction(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
