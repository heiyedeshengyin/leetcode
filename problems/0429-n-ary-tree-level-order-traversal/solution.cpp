// ============================================================
// LeetCode 429. N 叉树的层序遍历 (N-ary Tree Level Order Traversal)
// 难度：中等    标签：树、广度优先搜索
// 链接：https://leetcode.cn/problems/n-ary-tree-level-order-traversal/
// ============================================================
// 用法：./lc run 429      编译并运行样例
//       ./lc bench 429    分析执行用时与内存消耗
//       ./lc show 429 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 N 叉树的 Node 定义，并按输入构造 N 叉树。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() : val(0) {}
    explicit Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _children) : val(_val), children(std::move(_children)) {}
};

inline Node* lc_nary_from_level(std::initializer_list<std::optional<int>> values) {
    if (values.size() == 0) return nullptr;
    auto it = values.begin();
    if (!it->has_value()) return nullptr;
    Node* root = new Node(it->value());
    ++it;
    queue<Node*> q;
    q.push(root);
    if (it != values.end() && !it->has_value()) ++it;
    while (!q.empty() && it != values.end()) {
        Node* parent = q.front();
        q.pop();
        while (it != values.end() && it->has_value()) {
            Node* child = new Node(it->value());
            parent->children.push_back(child);
            q.push(child);
            ++it;
        }
        if (it != values.end() && !it->has_value()) ++it;
    }
    return root;
}

inline std::string lc_nary_canon(Node* node) {
    if (node == nullptr) return "null";
    std::string out = "[" + std::to_string(node->val);
    for (Node* child : node->children) out += lc_nary_canon(child);
    out += "]";
    return out;
}


class Solution {
public:
    vector<vector<int>> levelOrder(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("429. N 叉树的层序遍历 (N-ary Tree Level Order Traversal)");
    suite.add("样例 1", "root = [1,null,3,2,4,null,5,6]", "[[1],[3,2,4],[5,6]]", []() -> std::string {
        Node* lc_root = lc_nary_from_level({1, std::nullopt, 3, 2, 4, std::nullopt, 5, 6});
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.levelOrder(lc_root); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "root = [1,null,2,3,4,5,null,null,6,7,null,8,null,9,10,null,null,11,null,12,null,13,null,null,14]", "[[1],[2,3,4,5],[6,7,8,9,10],[11,12,13],[14]]", []() -> std::string {
        Node* lc_root = lc_nary_from_level({1, std::nullopt, 2, 3, 4, 5, std::nullopt, std::nullopt, 6, 7, std::nullopt, 8, std::nullopt, 9, 10, std::nullopt, std::nullopt, 11, std::nullopt, 12, std::nullopt, 13, std::nullopt, std::nullopt, 14});
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.levelOrder(lc_root); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
