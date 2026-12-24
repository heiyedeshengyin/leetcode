// ============================================================
// LeetCode 203. 移除链表元素 (Remove Linked List Elements)
// 难度：简单    标签：递归、链表
// 链接：https://leetcode.cn/problems/remove-linked-list-elements/
// ============================================================
// 用法：./lc run 203      编译并运行样例
//       ./lc bench 203    分析执行用时与内存消耗
//       ./lc show 203 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("203. 移除链表元素 (Remove Linked List Elements)");
    suite.add("样例 1", "head = [1,2,6,3,4,5,6], val = 6", "[1,2,3,4,5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 6, 3, 4, 5, 6});
        auto val = 6;
        auto lc_result = lc::timed([&] { return solver.removeElements(head, val); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [], val = 1", "[]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({});
        auto val = 1;
        auto lc_result = lc::timed([&] { return solver.removeElements(head, val); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "head = [7,7,7,7], val = 7", "[]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({7, 7, 7, 7});
        auto val = 7;
        auto lc_result = lc::timed([&] { return solver.removeElements(head, val); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
