// ============================================================
// LeetCode 133. 克隆图 (Clone Graph)
// 难度：中等    标签：深度优先搜索、广度优先搜索、图、哈希表
// 链接：https://leetcode.cn/problems/clone-graph/
// ============================================================
// 用法：./lc run 133      编译并运行样例
//       ./lc bench 133    分析执行用时与内存消耗
//       ./lc show 133 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据邻接表构造图；会检查克隆是否深拷贝（未复用原节点）以及邻接关系是否一致。
// 本地输出会按节点值排序邻接表，因此与示例中的邻居顺序可能不同。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0) {}
    explicit Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), neighbors(std::move(_neighbors)) {}
};


class Solution {
public:
    Node* cloneGraph(Node* node) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline Node* lc_build_graph(const vector<vector<int>>& adj) {
    if (adj.empty()) return nullptr;
    const int n = (int)adj.size();
    vector<Node*> nodes(n);
    for (int i = 0; i < n; ++i) nodes[i] = new Node(i + 1);
    for (int i = 0; i < n; ++i) {
        for (int v : adj[i]) {
            if (v >= 1 && v <= n) nodes[i]->neighbors.push_back(nodes[v - 1]);
        }
    }
    return nodes[0];
}

inline std::string lc_graph_serialize(Node* root, int n, Node* original) {
    if (original == nullptr) return root == nullptr ? "[]" : "\"__non_null_clone__\"";
    if (root == nullptr) return "[]";
    std::unordered_set<Node*> lc_original_nodes;
    {
        vector<Node*> stack{original};
        std::unordered_set<Node*> seen;
        while (!stack.empty()) {
            Node* cur = stack.back();
            stack.pop_back();
            if (!seen.insert(cur).second) continue;
            lc_original_nodes.insert(cur);
            for (Node* nb : cur->neighbors) if (nb != nullptr) stack.push_back(nb);
        }
    }
    std::unordered_set<Node*> seen;
    std::unordered_set<Node*> clone_nodes;
    vector<Node*> stack{root};
    while (!stack.empty()) {
        Node* cur = stack.back();
        stack.pop_back();
        if (cur == nullptr) return "\"__null_node__\"";
        if (lc_original_nodes.count(cur)) return "\"__shared_with_input__\"";
        if (!seen.insert(cur).second) continue;
        clone_nodes.insert(cur);
        for (Node* nb : cur->neighbors) {
            if (nb == nullptr) return "\"__null_neighbor__\"";
            stack.push_back(nb);
        }
    }
    if ((int)clone_nodes.size() != n) return "\"__wrong_node_count__\"";
    vector<vector<int>> out(n);
    for (Node* cur : clone_nodes) {
        if (cur->val < 1 || cur->val > n) return "\"__bad_value__\"";
        for (Node* nb : cur->neighbors) {
            if (nb->val < 1 || nb->val > n) return "\"__bad_neighbor__\"";
            out[cur->val - 1].push_back(nb->val);
        }
        std::sort(out[cur->val - 1].begin(), out[cur->val - 1].end());
    }
    return lc::to_json(out);
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("133. 克隆图 (Clone Graph)");
    suite.add("样例 1", "adjList = [[2,4],[1,3],[2,4],[1,3]]", "[[2,4],[1,3],[2,4],[1,3]]", []() -> std::string {
        vector<vector<int>> lc_adj = {{2, 4}, {1, 3}, {2, 4}, {1, 3}};
        Node* lc_input = lc_build_graph(lc_adj);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.cloneGraph(lc_input); });
        return lc_graph_serialize(lc_result, (int)lc_adj.size(), lc_input);
    });
    suite.add("样例 2", "adjList = [[]]", "[[]]", []() -> std::string {
        vector<vector<int>> lc_adj = {{}};
        Node* lc_input = lc_build_graph(lc_adj);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.cloneGraph(lc_input); });
        return lc_graph_serialize(lc_result, (int)lc_adj.size(), lc_input);
    });
    suite.add("样例 3", "adjList = []", "[]", []() -> std::string {
        vector<vector<int>> lc_adj = {};
        Node* lc_input = lc_build_graph(lc_adj);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.cloneGraph(lc_input); });
        return lc_graph_serialize(lc_result, (int)lc_adj.size(), lc_input);
    });
    return suite.run(argc, argv);
}
