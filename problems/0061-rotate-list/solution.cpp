// ============================================================
// LeetCode 61. 旋转链表 (Rotate List)
// 难度：中等    标签：链表、双指针
// 链接：https://leetcode.cn/problems/rotate-list/
// ============================================================
// 用法：./lc run 61      编译并运行样例
//       ./lc bench 61    分析执行用时与内存消耗
//       ./lc show 61 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("61. 旋转链表 (Rotate List)");
    suite.add("样例 1", "head = [1,2,3,4,5], k = 2", "[4,5,1,2,3]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({1, 2, 3, 4, 5});
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.rotateRight(head, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "head = [0,1,2], k = 4", "[2,0,1]", []() -> std::string {
        Solution solver;
        auto head = lc::make_list({0, 1, 2});
        auto k = 4;
        auto lc_result = lc::timed([&] { return solver.rotateRight(head, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
