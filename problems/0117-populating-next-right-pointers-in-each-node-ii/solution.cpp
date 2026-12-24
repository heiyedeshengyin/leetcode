// ============================================================
// LeetCode 117. 填充每个节点的下一个右侧节点指针 II (Populating Next Right Pointers in Each Node II)
// 难度：中等    标签：树、深度优先搜索、广度优先搜索、链表、二叉树
// 链接：https://leetcode.cn/problems/populating-next-right-pointers-in-each-node-ii/
// ============================================================
// 用法：./lc run 117      编译并运行样例
//       ./lc bench 117    分析执行用时与内存消耗
//       ./lc show 117 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地按 LeetCode 的层序格式输出 [1,#,2,3,#,...]，并在生成过程中校验 next 指针。
// 输出中的 # 表示一层结束；根节点为空时输出 []。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(nullptr), right(nullptr), next(nullptr) {}
    explicit Node(int _val) : val(_val), left(nullptr), right(nullptr), next(nullptr) {}
    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};


class Solution {
public:
    Node* connect(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline Node* lc_node_from_tree(TreeNode* t) {
    if (t == nullptr) return nullptr;
    Node* n = new Node(t->val);
    n->left = lc_node_from_tree(t->left);
    n->right = lc_node_from_tree(t->right);
    return n;
}

// 按层序、沿着 next 指针输出 [1,#,2,3,#,...]；若 next 关系不正确则返回错误标记。
inline std::string lc_next_serialize(Node* root) {
    if (root == nullptr) return "[]";
    std::vector<std::string> tokens;
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        const int level_size = (int)q.size();
        vector<Node*> level;
        level.reserve(level_size);
        for (int i = 0; i < level_size; ++i) {
            Node* cur = q.front();
            q.pop();
            level.push_back(cur);
            if (cur->left != nullptr) q.push(cur->left);
            if (cur->right != nullptr) q.push(cur->right);
        }
        vector<Node*> chain;
        for (Node* cur = level.front(); cur != nullptr && (int)chain.size() <= level_size; cur = cur->next) {
            chain.push_back(cur);
        }
        if ((int)chain.size() != level_size) return "\"__bad_next_link__\"";
        for (int i = 0; i < level_size; ++i) {
            if (chain[i] != level[i]) return "\"__bad_next_order__\"";
            tokens.push_back(lc::to_json(chain[i]->val));
        }
        tokens.emplace_back("\"#\"");
    }
    std::string out = "[";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) out += ",";
        out += tokens[i];
    }
    out += "]";
    // 把带引号的 "#" 替换为不带引号的 #，得到 LeetCode 的展示格式
    std::string legacy;
    for (size_t i = 0; i < out.size(); ++i) {
        if (i + 2 < out.size() && out[i] == '"' && out[i + 1] == '#' && out[i + 2] == '"') {
            legacy.push_back('#');
            i += 2;
        } else {
            legacy.push_back(out[i]);
        }
    }
    return legacy;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("117. 填充每个节点的下一个右侧节点指针 II (Populating Next Right Pointers in Each Node II)");
    suite.add_custom("样例 1", "root = [1,2,3,4,5,null,7]", "[1,#,2,3,#,4,5,7,#]", []() -> std::string {
        TreeNode* lc_tree = lc::make_tree({1, 2, 3, 4, 5, std::nullopt, 7});
        Node* lc_root = lc_node_from_tree(lc_tree);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.connect(lc_root); });
        (void)lc_result;
        return lc_next_serialize(lc_root);
    }, [](const std::string& a, const std::string& e) { return a == e; });
    suite.add_custom("样例 2", "root = []", "[]", []() -> std::string {
        TreeNode* lc_tree = lc::make_tree({});
        Node* lc_root = lc_node_from_tree(lc_tree);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.connect(lc_root); });
        (void)lc_result;
        return lc_next_serialize(lc_root);
    }, [](const std::string& a, const std::string& e) { return a == e; });
    return suite.run(argc, argv);
}
