// ============================================================
// LeetCode 2. 两数相加 (Add Two Numbers)
// 难度：中等    标签：递归、链表、数学
// 链接：https://leetcode.cn/problems/add-two-numbers/
// ============================================================
// 用法：./lc run 2      编译并运行样例
//       ./lc bench 2    分析执行用时与内存消耗
//       ./lc show 2 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"
#include <cstddef>

using namespace std;
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int shiwei = 0;
        ListNode* resultHead = nullptr;
        ListNode* resultTail = nullptr;
        while (l1 || l2) {
            int result = (l1 ? l1->val : 0) + (l2 ? l2->val : 0) + shiwei;
            int gewei = result % 10;
            shiwei = result / 10;

            ListNode* resultNode = new ListNode(gewei);
            if (resultTail) {
                resultTail->next = resultNode;
                resultTail = resultNode;
            }
            else {
                resultHead = resultNode;
                resultTail = resultNode;
            }

            if (l1) l1 = l1->next;
            if (l2) l2 = l2->next;
        }

        if (shiwei > 0) {
            resultTail->next = new ListNode(shiwei);
        }

        return resultHead;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("2. 两数相加 (Add Two Numbers)");
    suite.add("样例 1", "l1 = [2,4,3], l2 = [5,6,4]", "[7,0,8]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({2, 4, 3});
        auto l2 = lc::make_list({5, 6, 4});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "l1 = [0], l2 = [0]", "[0]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({0});
        auto l2 = lc::make_list({0});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]", "[8,9,9,9,0,0,0,1]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({9, 9, 9, 9, 9, 9, 9});
        auto l2 = lc::make_list({9, 9, 9, 9});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
