// ============================================================
// LeetCode 255. 验证二叉搜索树的前序遍历序列 (Verify Preorder Sequence in Binary Search Tree)
// 难度：中等    标签：栈、树、二叉搜索树、递归、数组、二叉树、单调栈
// 链接：https://leetcode.cn/problems/verify-preorder-sequence-in-binary-search-tree/
// ============================================================
// 用法：./lc run 255      编译并运行样例
//       ./lc bench 255    分析执行用时与内存消耗
//       ./lc show 255 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool verifyPreorder(vector<int>& preorder) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("255. 验证二叉搜索树的前序遍历序列 (Verify Preorder Sequence in Binary Search Tree)");
    suite.add_manual("样例 1", "[5,2,1,3,6]", []() -> std::string {
        Solution solver;
        vector<int> preorder = {5, 2, 1, 3, 6};
        auto lc_result = lc::timed([&] { return solver.verifyPreorder(preorder); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[5,2,6,1,3]", []() -> std::string {
        Solution solver;
        vector<int> preorder = {5, 2, 6, 1, 3};
        auto lc_result = lc::timed([&] { return solver.verifyPreorder(preorder); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
