// ============================================================
// LeetCode 141. 环形链表 (Linked List Cycle)
// 难度：简单    标签：哈希表、链表、双指针、Floyd 判圈算法
// 链接：https://leetcode.cn/problems/linked-list-cycle/
// ============================================================
// 用法：./lc run 141      编译并运行样例
//       ./lc bench 141    分析执行用时与内存消耗
//       ./lc show 141 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地根据样例的 pos 构造环形链表，并检查返回值。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Solution {
public:
    bool hasCycle(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("141. 环形链表 (Linked List Cycle)");
    suite.add("样例 1", "head = [3,2,0,-4], pos = 1", "true", []() -> std::string {
        vector<int> lc_values = {3, 2, 0, -4};
        ListNode* lc_head = lc::make_list({3, 2, 0, -4});
        vector<ListNode*> lc_nodes;
        for (ListNode* lc_cur = lc_head; lc_cur != nullptr; lc_cur = lc_cur->next) lc_nodes.push_back(lc_cur);
        if (1 >= 0 && 1 < (int)lc_nodes.size()) lc_nodes.back()->next = lc_nodes[1];
        Solution solver;
        bool lc_result = lc::timed([&] { return solver.hasCycle(lc_head); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "head = [1,2], pos = 0", "true", []() -> std::string {
        vector<int> lc_values = {1, 2};
        ListNode* lc_head = lc::make_list({1, 2});
        vector<ListNode*> lc_nodes;
        for (ListNode* lc_cur = lc_head; lc_cur != nullptr; lc_cur = lc_cur->next) lc_nodes.push_back(lc_cur);
        if (0 >= 0 && 0 < (int)lc_nodes.size()) lc_nodes.back()->next = lc_nodes[0];
        Solution solver;
        bool lc_result = lc::timed([&] { return solver.hasCycle(lc_head); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 3", "head = [1], pos = -1", "false", []() -> std::string {
        vector<int> lc_values = {1};
        ListNode* lc_head = lc::make_list({1});
        vector<ListNode*> lc_nodes;
        for (ListNode* lc_cur = lc_head; lc_cur != nullptr; lc_cur = lc_cur->next) lc_nodes.push_back(lc_cur);
        if (-1 >= 0 && -1 < (int)lc_nodes.size()) lc_nodes.back()->next = lc_nodes[-1];
        Solution solver;
        bool lc_result = lc::timed([&] { return solver.hasCycle(lc_head); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
