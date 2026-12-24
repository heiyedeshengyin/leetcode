// ============================================================
// LeetCode 235. 二叉搜索树的最近公共祖先 (Lowest Common Ancestor of a Binary Search Tree)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、二叉树、最近公共祖先、Binary Lifting
// 链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-search-tree/
// ============================================================
// 用法：./lc run 235      编译并运行样例
//       ./lc bench 235    分析执行用时与内存消耗
//       ./lc show 235 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据输入值找到 p、q 节点并传入；输出的是祖先节点的值（与 LeetCode 题面一致）。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline TreeNode* lc_find_tree_node(TreeNode* root, int value) {
    if (root == nullptr) return nullptr;
    if (root->val == value) return root;
    TreeNode* left = lc_find_tree_node(root->left, value);
    return left != nullptr ? left : lc_find_tree_node(root->right, value);
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("235. 二叉搜索树的最近公共祖先 (Lowest Common Ancestor of a Binary Search Tree)");
    suite.add("样例 1", "root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 8", "6", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});
        TreeNode* lc_p = lc_find_tree_node(lc_root, 2);
        TreeNode* lc_q = lc_find_tree_node(lc_root, 8);
        Solution solver;
        TreeNode* lc_result = lc::timed([&] { return solver.lowestCommonAncestor(lc_root, lc_p, lc_q); });
        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);
    });
    suite.add("样例 2", "root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 4", "2", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});
        TreeNode* lc_p = lc_find_tree_node(lc_root, 2);
        TreeNode* lc_q = lc_find_tree_node(lc_root, 4);
        Solution solver;
        TreeNode* lc_result = lc::timed([&] { return solver.lowestCommonAncestor(lc_root, lc_p, lc_q); });
        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);
    });
    suite.add("样例 3", "root = [2,1], p = 2, q = 1", "2", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({2, 1});
        TreeNode* lc_p = lc_find_tree_node(lc_root, 2);
        TreeNode* lc_q = lc_find_tree_node(lc_root, 1);
        Solution solver;
        TreeNode* lc_result = lc::timed([&] { return solver.lowestCommonAncestor(lc_root, lc_p, lc_q); });
        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);
    });
    return suite.run(argc, argv);
}
