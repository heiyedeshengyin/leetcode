// ============================================================
// LeetCode 220. 存在重复元素 III (Contains Duplicate III)
// 难度：困难    标签：数组、桶排序、有序集合、排序、滑动窗口
// 链接：https://leetcode.cn/problems/contains-duplicate-iii/
// ============================================================
// 用法：./lc run 220      编译并运行样例
//       ./lc bench 220    分析执行用时与内存消耗
//       ./lc show 220 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("220. 存在重复元素 III (Contains Duplicate III)");
    suite.add("样例 1", "nums = [1,2,3,1], indexDiff = 3, valueDiff = 0", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 1};
        auto indexDiff = 3;
        auto valueDiff = 0;
        auto lc_result = lc::timed([&] { return solver.containsNearbyAlmostDuplicate(nums, indexDiff, valueDiff); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,5,9,1,5,9], indexDiff = 2, valueDiff = 3", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 9, 1, 5, 9};
        auto indexDiff = 2;
        auto valueDiff = 3;
        auto lc_result = lc::timed([&] { return solver.containsNearbyAlmostDuplicate(nums, indexDiff, valueDiff); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
