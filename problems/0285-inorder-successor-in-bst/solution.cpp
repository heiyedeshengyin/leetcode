// ============================================================
// LeetCode 285. 二叉搜索树中的中序后继 (Inorder Successor in BST)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、二叉树
// 链接：https://leetcode.cn/problems/inorder-successor-in-bst/
// ============================================================
// 用法：./lc run 285      编译并运行样例
//       ./lc bench 285    分析执行用时与内存消耗
//       ./lc show 285 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地补全了“metaData 里的 p 实际是节点值”这一签名差异，并按中序遍历计算后继值。
// 本地输出为后继节点的值；不存在时输出 null。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Solution {
public:
    TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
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
    lc::TestSuite suite("285. 二叉搜索树中的中序后继 (Inorder Successor in BST)");
    suite.add("样例 1", "[2,1,3]\n1", "2", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({2, 1, 3});
        TreeNode* lc_p = lc_find_tree_node(lc_root, 1);
        Solution solver;
        TreeNode* lc_result = lc::timed([&] { return solver.inorderSuccessor(lc_root, lc_p); });
        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);
    });
    suite.add("样例 2", "[5,3,6,2,4,null,null,1]\n6", "null", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({5, 3, 6, 2, 4, std::nullopt, std::nullopt, 1});
        TreeNode* lc_p = lc_find_tree_node(lc_root, 6);
        Solution solver;
        TreeNode* lc_result = lc::timed([&] { return solver.inorderSuccessor(lc_root, lc_p); });
        return lc_result == nullptr ? std::string("null") : lc::to_json(lc_result->val);
    });
    return suite.run(argc, argv);
}
