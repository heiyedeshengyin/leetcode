// ============================================================
// LeetCode 80. 删除有序数组中的重复项 II (Remove Duplicates from Sorted Array II)
// 难度：中等    标签：数组、双指针
// 链接：https://leetcode.cn/problems/remove-duplicates-from-sorted-array-ii/
// ============================================================
// 用法：./lc run 80      编译并运行样例
//       ./lc bench 80    分析执行用时与内存消耗
//       ./lc show 80 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题按 LeetCode 判题方式检查“返回值 + 原地修改后的有效前缀”。
// 本地输出格式为 [返回值, 有效前缀]；这能同时验证返回值与前缀内容。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("80. 删除有序数组中的重复项 II (Remove Duplicates from Sorted Array II)");
    suite.add("样例 1", "nums = [1,1,1,2,2,3]", "[5,[1,1,2,2,3]]", []() -> std::string {
        vector<int> nums = {1, 1, 1, 2, 2, 3};
        Solution solver;
        int lc_result = lc::timed([&] { return solver.removeDuplicates(nums); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)nums.size()) lc_len = (int)nums.size();
        vector<int> lc_prefix(nums.begin(), nums.begin() + lc_len);
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_prefix) + "]";
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,0,1,1,1,1,2,3,3]", "[7,[0,0,1,1,2,3,3]]", []() -> std::string {
        vector<int> nums = {0, 0, 1, 1, 1, 1, 2, 3, 3};
        Solution solver;
        int lc_result = lc::timed([&] { return solver.removeDuplicates(nums); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)nums.size()) lc_len = (int)nums.size();
        vector<int> lc_prefix(nums.begin(), nums.begin() + lc_len);
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_prefix) + "]";
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
