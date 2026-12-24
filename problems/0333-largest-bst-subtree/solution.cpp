// ============================================================
// LeetCode 333. 最大二叉搜索子树 (Largest BST Subtree)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、动态规划、二叉树、树形 DP
// 链接：https://leetcode.cn/problems/largest-bst-subtree/
// ============================================================
// 用法：./lc run 333      编译并运行样例
//       ./lc bench 333    分析执行用时与内存消耗
//       ./lc show 333 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int largestBSTSubtree(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("333. 最大二叉搜索子树 (Largest BST Subtree)");
    suite.add_manual("样例 1", "[10,5,15,1,8,null,7]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({10, 5, 15, 1, 8, std::nullopt, 7});
        auto lc_result = lc::timed([&] { return solver.largestBSTSubtree(root); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[4,2,7,2,3,5,null,2,null,null,null,null,null,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({4, 2, 7, 2, 3, 5, std::nullopt, 2, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, 1});
        auto lc_result = lc::timed([&] { return solver.largestBSTSubtree(root); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
