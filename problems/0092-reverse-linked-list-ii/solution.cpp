// ============================================================
// LeetCode 92. 反转链表 II (Reverse Linked List II)
// 难度：中等    标签：链表
// 链接：https://leetcode.cn/problems/reverse-linked-list-ii/
// ============================================================
// 用法：./lc run 92      编译并运行样例
//       ./lc bench 92    分析执行用时与内存消耗
//       ./lc show 92 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("92. 反转链表 II (Reverse Linked List II)");
    suite.add("样例 1", "head = [1,2,3,4,5], left = 2, right = 4", "[1,4,3,2,5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4, 5});
        auto left = 2;
        auto right = 4;
        auto lc_result = lc::timed([&] { return solver.reverseBetween(head, left, right); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [5], left = 1, right = 1", "[5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({5});
        auto left = 1;
        auto right = 1;
        auto lc_result = lc::timed([&] { return solver.reverseBetween(head, left, right); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
