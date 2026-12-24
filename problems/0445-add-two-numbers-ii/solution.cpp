// ============================================================
// LeetCode 445. 两数相加 II (Add Two Numbers II)
// 难度：中等    标签：栈、链表、数学
// 链接：https://leetcode.cn/problems/add-two-numbers-ii/
// ============================================================
// 用法：./lc run 445      编译并运行样例
//       ./lc bench 445    分析执行用时与内存消耗
//       ./lc show 445 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("445. 两数相加 II (Add Two Numbers II)");
    suite.add("样例 1", "l1 = [7,2,4,3], l2 = [5,6,4]", "[7,8,0,7]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({7, 2, 4, 3});
        auto l2 = lc::make_list({5, 6, 4});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "l1 = [2,4,3], l2 = [5,6,4]", "[8,0,7]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({2, 4, 3});
        auto l2 = lc::make_list({5, 6, 4});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "l1 = [0], l2 = [0]", "[0]", []() -> std::string {
        Solution solver;
        auto l1 = lc::make_list({0});
        auto l2 = lc::make_list({0});
        auto lc_result = lc::timed([&] { return solver.addTwoNumbers(l1, l2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
