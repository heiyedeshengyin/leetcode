// ============================================================
// LeetCode 160. 相交链表 (Intersection of Two Linked Lists)
// 难度：简单    标签：哈希表、链表、双指针
// 链接：https://leetcode.cn/problems/intersection-of-two-linked-lists/
// ============================================================
// 用法：./lc run 160      编译并运行样例
//       ./lc bench 160    分析执行用时与内存消耗
//       ./lc show 160 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据 intersectVal/skipA/skipB 构造共享尾部；返回值必须指向公共节点。
// 本地把无交点输出为 null，有交点输出交点值（与 LeetCode 题面的自然语言输出不同）。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline ListNode* lc_find_list_node(ListNode* head, int value) {
    for (ListNode* p = head; p != nullptr; p = p->next) {
        if (p->val == value) return p;
    }
    return nullptr;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("160. 相交链表 (Intersection of Two Linked Lists)");
    suite.add("样例 1", "intersectVal = 8, listA = [4,1,8,4,5], listB = [5,6,1,8,4,5], skipA = 2, skipB = 3", "8", []() -> std::string {
        vector<int> lc_a_values = {4, 1, 8, 4, 5};
        vector<int> lc_b_values = {5, 6, 1, 8, 4, 5};
        int lc_skip_a = 2;
        int lc_skip_b = 3;
        vector<ListNode*> lc_a_nodes;
        for (int x : lc_a_values) lc_a_nodes.push_back(new ListNode(x));
        for (int i = 1; i < (int)lc_a_nodes.size(); ++i) lc_a_nodes[i - 1]->next = lc_a_nodes[i];
        ListNode* lc_headA = lc_a_nodes.empty() ? nullptr : lc_a_nodes[0];
        vector<ListNode*> lc_b_nodes;
        for (int i = 0; i < lc_skip_b && i < (int)lc_b_values.size(); ++i) lc_b_nodes.push_back(new ListNode(lc_b_values[i]));
        for (int i = 1; i < (int)lc_b_nodes.size(); ++i) lc_b_nodes[i - 1]->next = lc_b_nodes[i];
        ListNode* lc_headB = lc_b_nodes.empty() ? nullptr : lc_b_nodes[0];
        if (lc_skip_a >= 0 && lc_skip_a < (int)lc_a_nodes.size()) {
            if (lc_b_nodes.empty()) lc_headB = lc_a_nodes[lc_skip_a];
            else lc_b_nodes.back()->next = lc_a_nodes[lc_skip_a];
        }
        Solution solver;
        ListNode* lc_result = lc::timed([&] { return solver.getIntersectionNode(lc_headA, lc_headB); });
        if (lc_result == nullptr) return std::string("null");
        for (ListNode* lc_node : lc_a_nodes) {
            if (lc_node == lc_result) return lc::to_json(lc_node->val);
        }
        return std::string("\"unexpected_node\"");
    });
    suite.add("样例 2", "intersectVal = 2, listA = [1,9,1,2,4], listB = [3,2,4], skipA = 3, skipB = 1", "2", []() -> std::string {
        vector<int> lc_a_values = {1, 9, 1, 2, 4};
        vector<int> lc_b_values = {3, 2, 4};
        int lc_skip_a = 3;
        int lc_skip_b = 1;
        vector<ListNode*> lc_a_nodes;
        for (int x : lc_a_values) lc_a_nodes.push_back(new ListNode(x));
        for (int i = 1; i < (int)lc_a_nodes.size(); ++i) lc_a_nodes[i - 1]->next = lc_a_nodes[i];
        ListNode* lc_headA = lc_a_nodes.empty() ? nullptr : lc_a_nodes[0];
        vector<ListNode*> lc_b_nodes;
        for (int i = 0; i < lc_skip_b && i < (int)lc_b_values.size(); ++i) lc_b_nodes.push_back(new ListNode(lc_b_values[i]));
        for (int i = 1; i < (int)lc_b_nodes.size(); ++i) lc_b_nodes[i - 1]->next = lc_b_nodes[i];
        ListNode* lc_headB = lc_b_nodes.empty() ? nullptr : lc_b_nodes[0];
        if (lc_skip_a >= 0 && lc_skip_a < (int)lc_a_nodes.size()) {
            if (lc_b_nodes.empty()) lc_headB = lc_a_nodes[lc_skip_a];
            else lc_b_nodes.back()->next = lc_a_nodes[lc_skip_a];
        }
        Solution solver;
        ListNode* lc_result = lc::timed([&] { return solver.getIntersectionNode(lc_headA, lc_headB); });
        if (lc_result == nullptr) return std::string("null");
        for (ListNode* lc_node : lc_a_nodes) {
            if (lc_node == lc_result) return lc::to_json(lc_node->val);
        }
        return std::string("\"unexpected_node\"");
    });
    suite.add("样例 3", "intersectVal = 0, listA = [2,6,4], listB = [1,5], skipA = 3, skipB = 2", "null", []() -> std::string {
        vector<int> lc_a_values = {2, 6, 4};
        vector<int> lc_b_values = {1, 5};
        int lc_skip_a = 3;
        int lc_skip_b = 2;
        vector<ListNode*> lc_a_nodes;
        for (int x : lc_a_values) lc_a_nodes.push_back(new ListNode(x));
        for (int i = 1; i < (int)lc_a_nodes.size(); ++i) lc_a_nodes[i - 1]->next = lc_a_nodes[i];
        ListNode* lc_headA = lc_a_nodes.empty() ? nullptr : lc_a_nodes[0];
        vector<ListNode*> lc_b_nodes;
        for (int i = 0; i < lc_skip_b && i < (int)lc_b_values.size(); ++i) lc_b_nodes.push_back(new ListNode(lc_b_values[i]));
        for (int i = 1; i < (int)lc_b_nodes.size(); ++i) lc_b_nodes[i - 1]->next = lc_b_nodes[i];
        ListNode* lc_headB = lc_b_nodes.empty() ? nullptr : lc_b_nodes[0];
        if (lc_skip_a >= 0 && lc_skip_a < (int)lc_a_nodes.size()) {
            if (lc_b_nodes.empty()) lc_headB = lc_a_nodes[lc_skip_a];
            else lc_b_nodes.back()->next = lc_a_nodes[lc_skip_a];
        }
        Solution solver;
        ListNode* lc_result = lc::timed([&] { return solver.getIntersectionNode(lc_headA, lc_headB); });
        if (lc_result == nullptr) return std::string("null");
        for (ListNode* lc_node : lc_a_nodes) {
            if (lc_node == lc_result) return lc::to_json(lc_node->val);
        }
        return std::string("\"unexpected_node\"");
    });
    return suite.run(argc, argv);
}
