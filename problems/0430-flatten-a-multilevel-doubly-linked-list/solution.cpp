// ============================================================
// LeetCode 430. 扁平化多级双向链表 (Flatten a Multilevel Doubly Linked List)
// 难度：中等    标签：深度优先搜索、链表、双向链表
// 链接：https://leetcode.cn/problems/flatten-a-multilevel-doubly-linked-list/
// ============================================================
// 用法：./lc run 430      编译并运行样例
//       ./lc bench 430    分析执行用时与内存消耗
//       ./lc show 430 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地按题目的多级链表格式构造样例，并检查 next/prev 指针与扁平化结果。
// 输出为扁平化后从头到尾的节点值数组。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
    Node() : val(0), prev(nullptr), next(nullptr), child(nullptr) {}
    explicit Node(int _val) : val(_val), prev(nullptr), next(nullptr), child(nullptr) {}
};


class Solution {
public:
    Node* flatten(Node* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline std::string lc_flatten_serialize(Node* head, int n) {
    if (n == 0) return head == nullptr ? "[]" : "\"__non_null_for_empty__\"";
    if (head == nullptr) return "[]";
    vector<int> vals;
    Node* prev = nullptr;
    Node* cur = head;
    for (int i = 0; i < n; ++i) {
        if (cur == nullptr) return "\"__short_list__\"";
        if (cur->prev != prev) return "\"__bad_prev_pointer__\"";
        vals.push_back(cur->val);
        prev = cur;
        cur = cur->next;
    }
    if (cur != nullptr) return "\"__too_long__\"";
    return lc::to_json(vals);
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("430. 扁平化多级双向链表 (Flatten a Multilevel Doubly Linked List)");
    suite.add("样例 1", "head = [1,2,3,4,5,6,null,null,null,7,8,9,10,null,null,11,12]", "[1,2,3,7,8,11,12,9,10,4,5,6]", []() -> std::string {
        Node* lc_n1 = new Node(1);
        Node* lc_n2 = new Node(2);
        Node* lc_n3 = new Node(3);
        Node* lc_n4 = new Node(4);
        Node* lc_n5 = new Node(5);
        Node* lc_n6 = new Node(6);
        Node* lc_n7 = new Node(7);
        Node* lc_n8 = new Node(8);
        Node* lc_n9 = new Node(9);
        Node* lc_n10 = new Node(10);
        Node* lc_n11 = new Node(11);
        Node* lc_n12 = new Node(12);
        lc_n1->next = lc_n2; lc_n2->prev = lc_n1;
        lc_n2->next = lc_n3; lc_n3->prev = lc_n2;
        lc_n3->next = lc_n4; lc_n4->prev = lc_n3;
        lc_n4->next = lc_n5; lc_n5->prev = lc_n4;
        lc_n5->next = lc_n6; lc_n6->prev = lc_n5;
        lc_n7->next = lc_n8; lc_n8->prev = lc_n7;
        lc_n8->next = lc_n9; lc_n9->prev = lc_n8;
        lc_n9->next = lc_n10; lc_n10->prev = lc_n9;
        lc_n3->child = lc_n7;
        lc_n11->next = lc_n12; lc_n12->prev = lc_n11;
        lc_n8->child = lc_n11;
        Node* lc_head = lc_n1;
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.flatten(lc_head); });
        return lc_flatten_serialize(lc_result, 12);
    });
    suite.add("样例 2", "head = [1,2,null,3]", "[1,3,2]", []() -> std::string {
        Node* lc_n1 = new Node(1);
        Node* lc_n2 = new Node(2);
        Node* lc_n3 = new Node(3);
        lc_n1->next = lc_n2; lc_n2->prev = lc_n1;
        lc_n1->child = lc_n3;
        Node* lc_head = lc_n1;
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.flatten(lc_head); });
        return lc_flatten_serialize(lc_result, 3);
    });
    suite.add("样例 3", "head = []", "[]", []() -> std::string {
        Node* lc_head = nullptr;
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.flatten(lc_head); });
        return lc_flatten_serialize(lc_result, 0);
    });
    return suite.run(argc, argv);
}
