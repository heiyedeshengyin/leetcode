// ============================================================
// LeetCode 108. 将有序数组转换为二叉搜索树 (Convert Sorted Array to Binary Search Tree)
// 难度：简单    标签：树、二叉搜索树、数组、分治、二叉树
// 链接：https://leetcode.cn/problems/convert-sorted-array-to-binary-search-tree/
// ============================================================
// 用法：./lc run 108      编译并运行样例
//       ./lc bench 108    分析执行用时与内存消耗
//       ./lc show 108 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("108. 将有序数组转换为二叉搜索树 (Convert Sorted Array to Binary Search Tree)");
    suite.add_manual("样例 1", "nums = [-10,-3,0,5,9]", []() -> std::string {
        Solution solver;
        vector<int> nums = {-10, -3, 0, 5, 9};
        auto lc_result = lc::timed([&] { return solver.sortedArrayToBST(nums); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "nums = [1,3]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3};
        auto lc_result = lc::timed([&] { return solver.sortedArrayToBST(nums); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
