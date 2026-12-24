// ============================================================
// LeetCode 21. 合并两个有序链表 (Merge Two Sorted Lists)
// 难度：简单    标签：递归、链表
// 链接：https://leetcode.cn/problems/merge-two-sorted-lists/
// ============================================================
// 用法：./lc run 21      编译并运行样例
//       ./lc bench 21    分析执行用时与内存消耗
//       ./lc show 21 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("21. 合并两个有序链表 (Merge Two Sorted Lists)");
    suite.add("样例 1", "l1 = [1,2,4], l2 = [1,3,4]", "[1,1,2,3,4,4]", []() -> std::string {
        Solution solver;
        auto list1 = lc::make_list({1, 2, 4});
        auto list2 = lc::make_list({1, 3, 4});
        auto lc_result = lc::timed([&] { return solver.mergeTwoLists(list1, list2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "l1 = [], l2 = []", "[]", []() -> std::string {
        Solution solver;
        auto list1 = lc::make_list({});
        auto list2 = lc::make_list({});
        auto lc_result = lc::timed([&] { return solver.mergeTwoLists(list1, list2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "l1 = [], l2 = [0]", "[0]", []() -> std::string {
        Solution solver;
        auto list1 = lc::make_list({});
        auto list2 = lc::make_list({0});
        auto lc_result = lc::timed([&] { return solver.mergeTwoLists(list1, list2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
