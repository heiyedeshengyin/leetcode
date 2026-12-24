// ============================================================
// LeetCode 426. 将二叉搜索树转化为排序的双向链表 (Convert Binary Search Tree to Sorted Doubly Linked List)
// 难度：中等    标签：栈、树、深度优先搜索、二叉搜索树、链表、二叉树、双向链表
// 链接：https://leetcode.cn/problems/convert-binary-search-tree-to-sorted-doubly-linked-list/
// ============================================================
// 用法：./lc run 426      编译并运行样例
//       ./lc bench 426    分析执行用时与内存消耗
//       ./lc show 426 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地按题意把二叉树转为排序的循环双向链表。
// 本地输出为中序遍历值数组，并检查双向/循环指针是否全部正确。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node() : val(0), left(nullptr), right(nullptr) {}
    explicit Node(int _val) : val(_val), left(nullptr), right(nullptr) {}
    Node(int _val, Node* _left, Node* _right) : val(_val), left(_left), right(_right) {}
};


class Solution {
public:
    Node* treeToDoublyList(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline Node* lc_dll_node_from_tree(TreeNode* t) {
    if (t == nullptr) return nullptr;
    Node* n = new Node(t->val);
    n->left = lc_dll_node_from_tree(t->left);
    n->right = lc_dll_node_from_tree(t->right);
    return n;
}

inline std::string lc_dll_serialize(Node* head, int n) {
    if (n == 0) return head == nullptr ? "[]" : "\"__non_null_for_empty__\"";
    if (head == nullptr) return "[]";
    vector<Node*> nodes;
    Node* cur = head;
    for (int i = 0; i <= n; ++i) {
        if (cur == nullptr) return "\"__null_next__\"";
        if (i == n) {
            if (cur != head) return "\"__not_circular__\"";
            break;
        }
        nodes.push_back(cur);
        cur = cur->right;
    }
    for (int i = 0; i < n; ++i) {
        Node* expected_prev = (i == 0) ? nodes[n - 1] : nodes[i - 1];
        if (nodes[i]->left != expected_prev) return "\"__bad_prev__\"";
        if (nodes[i]->right != (i + 1 == n ? nodes[0] : nodes[i + 1])) return "\"__bad_next__\"";
    }
    std::string out = "[";
    for (int i = 0; i < n; ++i) {
        if (i) out += ",";
        out += std::to_string(nodes[i]->val);
    }
    out += "]";
    return out;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("426. 将二叉搜索树转化为排序的双向链表 (Convert Binary Search Tree to Sorted Doubly Linked List)");
    suite.add("样例 1", "[4,2,5,1,3]", "[1,2,3,4,5]", []() -> std::string {
        TreeNode* lc_tree = lc::make_tree({4, 2, 5, 1, 3});
        Node* lc_root = lc_dll_node_from_tree(lc_tree);
        Solution solver;
        Node* lc_head = lc::timed([&] { return solver.treeToDoublyList(lc_root); });
        return lc_dll_serialize(lc_head, 5);
    });
    suite.add("样例 2", "[2,1,3]", "[1,2,3]", []() -> std::string {
        TreeNode* lc_tree = lc::make_tree({2, 1, 3});
        Node* lc_root = lc_dll_node_from_tree(lc_tree);
        Solution solver;
        Node* lc_head = lc::timed([&] { return solver.treeToDoublyList(lc_root); });
        return lc_dll_serialize(lc_head, 3);
    });
    return suite.run(argc, argv);
}
