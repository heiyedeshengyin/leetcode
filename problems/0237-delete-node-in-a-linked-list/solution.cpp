// ============================================================
// LeetCode 237. 删除链表中的节点 (Delete Node in a Linked List)
// 难度：中等    标签：链表
// 链接：https://leetcode.cn/problems/delete-node-in-a-linked-list/
// ============================================================
// 用法：./lc run 237      编译并运行样例
//       ./lc bench 237    分析执行用时与内存消耗
//       ./lc show 237 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据输入找到待删除节点并传入 deleteNode；输出删除后的链表。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Solution {
public:
    void deleteNode(ListNode* node) {
        // TODO(leetcode): 在这里写你的解法
    }
};


inline ListNode* lc_find_list_node(ListNode* head, int value) {
    for (ListNode* p = head; p != nullptr; p = p->next) if (p->val == value) return p;
    return nullptr;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("237. 删除链表中的节点 (Delete Node in a Linked List)");
    suite.add("样例 1", "head = [4,5,1,9], node = 5", "[4,1,9]", []() -> std::string {
        vector<int> lc_values = {4, 5, 1, 9};
        ListNode* lc_head = lc::make_list({4, 5, 1, 9});
        ListNode* lc_node = lc_find_list_node(lc_head, 5);
        Solution solver;
        lc::timed([&] { solver.deleteNode(lc_node); });
        return lc::to_json(lc_head);
    });
    suite.add("样例 2", "head = [4,5,1,9], node = 1", "[4,5,9]", []() -> std::string {
        vector<int> lc_values = {4, 5, 1, 9};
        ListNode* lc_head = lc::make_list({4, 5, 1, 9});
        ListNode* lc_node = lc_find_list_node(lc_head, 1);
        Solution solver;
        lc::timed([&] { solver.deleteNode(lc_node); });
        return lc::to_json(lc_head);
    });
    return suite.run(argc, argv);
}
