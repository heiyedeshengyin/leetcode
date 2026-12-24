// ============================================================
// LeetCode 23. 合并 K 个升序链表 (Merge k Sorted Lists)
// 难度：困难    标签：链表、分治、堆（优先队列）、归并排序、锦标赛排序
// 链接：https://leetcode.cn/problems/merge-k-sorted-lists/
// ============================================================
// 用法：./lc run 23      编译并运行样例
//       ./lc bench 23    分析执行用时与内存消耗
//       ./lc show 23 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("23. 合并 K 个升序链表 (Merge k Sorted Lists)");
    suite.add("样例 1", "lists = [[1,4,5],[1,3,4],[2,6]]", "[1,1,2,3,4,4,5,6]", []() -> std::string {
        Solution solver;
        vector<ListNode*> lists = {lc::make_list({1, 4, 5}), lc::make_list({1, 3, 4}), lc::make_list({2, 6})};
        auto lc_result = lc::timed([&] { return solver.mergeKLists(lists); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "lists = []", "[]", []() -> std::string {
        Solution solver;
        vector<ListNode*> lists = {};
        auto lc_result = lc::timed([&] { return solver.mergeKLists(lists); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "lists = [[]]", "[]", []() -> std::string {
        Solution solver;
        vector<ListNode*> lists = {lc::make_list({})};
        auto lc_result = lc::timed([&] { return solver.mergeKLists(lists); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
