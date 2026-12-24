// ============================================================
// LeetCode 287. 寻找重复数 (Find the Duplicate Number)
// 难度：中等    标签：位运算、数组、双指针、二分查找、Floyd 判圈算法、抽屉原理
// 链接：https://leetcode.cn/problems/find-the-duplicate-number/
// ============================================================
// 用法：./lc run 287      编译并运行样例
//       ./lc bench 287    分析执行用时与内存消耗
//       ./lc show 287 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("287. 寻找重复数 (Find the Duplicate Number)");
    suite.add("样例 1", "nums = [1,3,4,2,2]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 4, 2, 2};
        auto lc_result = lc::timed([&] { return solver.findDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [3,1,3,4,2]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 1, 3, 4, 2};
        auto lc_result = lc::timed([&] { return solver.findDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [3,3,3,3,3]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 3, 3, 3, 3};
        auto lc_result = lc::timed([&] { return solver.findDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
