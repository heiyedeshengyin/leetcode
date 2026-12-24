// ============================================================
// LeetCode 143. 重排链表 (Reorder List)
// 难度：中等    标签：栈、递归、链表、双指针
// 链接：https://leetcode.cn/problems/reorder-list/
// ============================================================
// 用法：./lc run 143      编译并运行样例
//       ./lc bench 143    分析执行用时与内存消耗
//       ./lc show 143 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void reorderList(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("143. 重排链表 (Reorder List)");
    suite.add("样例 1", "head = [1,2,3,4]", "[1,4,2,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4});
        lc::timed([&] { solver.reorderList(head); });
        return lc::to_json(head);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [1,2,3,4,5]", "[1,5,2,4,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4, 5});
        lc::timed([&] { solver.reorderList(head); });
        return lc::to_json(head);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
