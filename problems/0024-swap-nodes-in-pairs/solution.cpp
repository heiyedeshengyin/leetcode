// ============================================================
// LeetCode 24. 两两交换链表中的节点 (Swap Nodes in Pairs)
// 难度：中等    标签：递归、链表
// 链接：https://leetcode.cn/problems/swap-nodes-in-pairs/
// ============================================================
// 用法：./lc run 24      编译并运行样例
//       ./lc bench 24    分析执行用时与内存消耗
//       ./lc show 24 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("24. 两两交换链表中的节点 (Swap Nodes in Pairs)");
    suite.add("样例 1", "head = [1,2,3,4]", "[2,1,4,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4});
        auto lc_result = lc::timed([&] { return solver.swapPairs(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = []", "[]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({});
        auto lc_result = lc::timed([&] { return solver.swapPairs(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "head = [1]", "[1]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1});
        auto lc_result = lc::timed([&] { return solver.swapPairs(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "head = [1,2,3]", "[2,1,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3});
        auto lc_result = lc::timed([&] { return solver.swapPairs(head); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
