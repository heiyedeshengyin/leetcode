// ============================================================
// LeetCode 82. 删除排序链表中的重复元素 II (Remove Duplicates from Sorted List II)
// 难度：中等    标签：链表、双指针
// 链接：https://leetcode.cn/problems/remove-duplicates-from-sorted-list-ii/
// ============================================================
// 用法：./lc run 82      编译并运行样例
//       ./lc bench 82    分析执行用时与内存消耗
//       ./lc show 82 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("82. 删除排序链表中的重复元素 II (Remove Duplicates from Sorted List II)");
    suite.add("样例 1", "head = [1,2,3,3,4,4,5]", "[1,2,5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 3, 4, 4, 5});
        auto lc_result = lc::timed([&] { return solver.deleteDuplicates(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [1,1,1,2,3]", "[2,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 1, 1, 2, 3});
        auto lc_result = lc::timed([&] { return solver.deleteDuplicates(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
