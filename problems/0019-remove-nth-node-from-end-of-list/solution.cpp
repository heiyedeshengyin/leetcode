// ============================================================
// LeetCode 19. 删除链表的倒数第 N 个结点 (Remove Nth Node From End of List)
// 难度：中等    标签：链表、双指针
// 链接：https://leetcode.cn/problems/remove-nth-node-from-end-of-list/
// ============================================================
// 用法：./lc run 19      编译并运行样例
//       ./lc bench 19    分析执行用时与内存消耗
//       ./lc show 19 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("19. 删除链表的倒数第 N 个结点 (Remove Nth Node From End of List)");
    suite.add("样例 1", "head = [1,2,3,4,5], n = 2", "[1,2,3,5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4, 5});
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.removeNthFromEnd(head, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [1], n = 1", "[]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1});
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.removeNthFromEnd(head, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "head = [1,2], n = 1", "[1]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2});
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.removeNthFromEnd(head, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
