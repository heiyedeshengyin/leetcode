// ============================================================
// LeetCode 109. 有序链表转换二叉搜索树 (Convert Sorted List to Binary Search Tree)
// 难度：中等    标签：树、二叉搜索树、链表、分治、二叉树
// 链接：https://leetcode.cn/problems/convert-sorted-list-to-binary-search-tree/
// ============================================================
// 用法：./lc run 109      编译并运行样例
//       ./lc bench 109    分析执行用时与内存消耗
//       ./lc show 109 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("109. 有序链表转换二叉搜索树 (Convert Sorted List to Binary Search Tree)");
    suite.add_manual("样例 1", "head = [-10,-3,0,5,9]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({-10, -3, 0, 5, 9});
        auto lc_result = lc::timed([&] { return solver.sortedListToBST(head); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "head = []", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({});
        auto lc_result = lc::timed([&] { return solver.sortedListToBST(head); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
