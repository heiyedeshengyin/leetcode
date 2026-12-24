// ============================================================
// LeetCode 138. 随机链表的复制 (Copy List with Random Pointer)
// 难度：中等    标签：哈希表、链表
// 链接：https://leetcode.cn/problems/copy-list-with-random-pointer/
// ============================================================
// 用法：./lc run 138      编译并运行样例
//       ./lc bench 138    分析执行用时与内存消耗
//       ./lc show 138 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据 [[值, random 下标], ...] 构造带随机指针的链表。
// 会检查返回链表是否深拷贝且 next/random 指向正确。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    explicit Node(int _val) : val(_val), next(nullptr), random(nullptr) {}
};


class Solution {
public:
    Node* copyRandomList(Node* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline Node* lc_build_random_list(const vector<pair<int, std::optional<int>>>& data) {
    vector<Node*> nodes;
    nodes.reserve(data.size());
    for (const auto& item : data) nodes.push_back(new Node(item.first));
    for (size_t i = 0; i + 1 < nodes.size(); ++i) nodes[i]->next = nodes[i + 1];
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (data[i].second.has_value()) {
            int idx = *data[i].second;
            nodes[i]->random = (idx >= 0 && idx < (int)nodes.size()) ? nodes[idx] : nullptr;
        }
    }
    return nodes.empty() ? nullptr : nodes[0];
}

inline std::string lc_random_list_serialize(Node* head, Node* original) {
    if (head == nullptr) return original == nullptr ? "[]" : "[]";
    std::unordered_set<Node*> lc_original_nodes;
    for (Node* cur = original; cur != nullptr; cur = cur->next) lc_original_nodes.insert(cur);
    std::unordered_map<Node*, int> index;
    vector<Node*> nodes;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (index.count(cur)) return "\"__cycle_in_clone__\"";
        if (lc_original_nodes.count(cur)) return "\"__shared_with_input__\"";
        index[cur] = (int)nodes.size();
        nodes.push_back(cur);
    }
    std::string out = "[";
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (i) out += ",";
        out += "[" + lc::to_json(nodes[i]->val) + ",";
        Node* r = nodes[i]->random;
        if (r == nullptr) out += "null";
        else if (index.count(r)) out += std::to_string(index[r]);
        else return "\"__random_outside_list__\"";
        out += "]";
    }
    out += "]";
    return out;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("138. 随机链表的复制 (Copy List with Random Pointer)");
    suite.add("样例 1", "head = [[7,null],[13,0],[11,4],[10,2],[1,0]]", "[[7,null],[13,0],[11,4],[10,2],[1,0]]", []() -> std::string {
        vector<pair<int, std::optional<int>>> lc_data = {{7, std::nullopt}, {13, 0}, {11, 4}, {10, 2}, {1, 0}};
        Node* lc_input = lc_build_random_list(lc_data);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.copyRandomList(lc_input); });
        return lc_random_list_serialize(lc_result, lc_input);
    });
    suite.add("样例 2", "head = [[1,1],[2,1]]", "[[1,1],[2,1]]", []() -> std::string {
        vector<pair<int, std::optional<int>>> lc_data = {{1, 1}, {2, 1}};
        Node* lc_input = lc_build_random_list(lc_data);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.copyRandomList(lc_input); });
        return lc_random_list_serialize(lc_result, lc_input);
    });
    suite.add("样例 3", "head = [[3,null],[3,0],[3,null]]", "[[3,null],[3,0],[3,null]]", []() -> std::string {
        vector<pair<int, std::optional<int>>> lc_data = {{3, std::nullopt}, {3, 0}, {3, std::nullopt}};
        Node* lc_input = lc_build_random_list(lc_data);
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.copyRandomList(lc_input); });
        return lc_random_list_serialize(lc_result, lc_input);
    });
    return suite.run(argc, argv);
}
