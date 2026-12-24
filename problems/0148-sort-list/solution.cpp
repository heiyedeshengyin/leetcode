// ============================================================
// LeetCode 148. 排序链表 (Sort List)
// 难度：中等    标签：链表、双指针、分治、排序、归并排序
// 链接：https://leetcode.cn/problems/sort-list/
// ============================================================
// 用法：./lc run 148      编译并运行样例
//       ./lc bench 148    分析执行用时与内存消耗
//       ./lc show 148 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("148. 排序链表 (Sort List)");
    suite.add("样例 1", "head = [4,2,1,3]", "[1,2,3,4]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({4, 2, 1, 3});
        auto lc_result = lc::timed([&] { return solver.sortList(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [-1,5,3,4,0]", "[-1,0,3,4,5]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({-1, 5, 3, 4, 0});
        auto lc_result = lc::timed([&] { return solver.sortList(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "head = []", "[]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({});
        auto lc_result = lc::timed([&] { return solver.sortList(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
