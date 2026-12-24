// ============================================================
// LeetCode 35. 搜索插入位置 (Search Insert Position)
// 难度：简单    标签：数组、二分查找
// 链接：https://leetcode.cn/problems/search-insert-position/
// ============================================================
// 用法：./lc run 35      编译并运行样例
//       ./lc bench 35    分析执行用时与内存消耗
//       ./lc show 35 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("35. 搜索插入位置 (Search Insert Position)");
    suite.add("样例 1", "nums = [1,3,5,6], target = 5", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 5, 6};
        auto target = 5;
        auto lc_result = lc::timed([&] { return solver.searchInsert(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,3,5,6], target = 2", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 5, 6};
        auto target = 2;
        auto lc_result = lc::timed([&] { return solver.searchInsert(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,3,5,6], target = 7", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 5, 6};
        auto target = 7;
        auto lc_result = lc::timed([&] { return solver.searchInsert(nums, target); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
