// ============================================================
// LeetCode 99. 恢复二叉搜索树 (Recover Binary Search Tree)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、二叉树
// 链接：https://leetcode.cn/problems/recover-binary-search-tree/
// ============================================================
// 用法：./lc run 99      编译并运行样例
//       ./lc bench 99    分析执行用时与内存消耗
//       ./lc show 99 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void recoverTree(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("99. 恢复二叉搜索树 (Recover Binary Search Tree)");
    suite.add("样例 1", "root = [1,3,null,null,2]", "[3,1,null,null,2]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 3, std::nullopt, std::nullopt, 2});
        lc::timed([&] { solver.recoverTree(root); });
        return lc::to_json(root);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [3,1,4,null,null,2]", "[2,1,4,null,null,3]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 1, 4, std::nullopt, std::nullopt, 2});
        lc::timed([&] { solver.recoverTree(root); });
        return lc::to_json(root);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
