// ============================================================
// LeetCode 75. 颜色分类 (Sort Colors)
// 难度：中等    标签：数组、双指针、冒泡排序、排序、快速排序
// 链接：https://leetcode.cn/problems/sort-colors/
// ============================================================
// 用法：./lc run 75      编译并运行样例
//       ./lc bench 75    分析执行用时与内存消耗
//       ./lc show 75 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void sortColors(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("75. 颜色分类 (Sort Colors)");
    suite.add("样例 1", "nums = [2,0,2,1,1,0]", "[0,0,1,1,2,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 0, 2, 1, 1, 0};
        lc::timed([&] { solver.sortColors(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [2,0,1]", "[0,1,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 0, 1};
        lc::timed([&] { solver.sortColors(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
