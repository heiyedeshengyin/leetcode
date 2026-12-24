// ============================================================
// LeetCode 106. 从中序与后序遍历序列构造二叉树 (Construct Binary Tree from Inorder and Postorder Traversal)
// 难度：中等    标签：树、数组、哈希表、分治、二叉树
// 链接：https://leetcode.cn/problems/construct-binary-tree-from-inorder-and-postorder-traversal/
// ============================================================
// 用法：./lc run 106      编译并运行样例
//       ./lc bench 106    分析执行用时与内存消耗
//       ./lc show 106 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("106. 从中序与后序遍历序列构造二叉树 (Construct Binary Tree from Inorder and Postorder Traversal)");
    suite.add("样例 1", "inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]", "[3,9,20,null,null,15,7]", []() -> std::string {
        Solution solver;
        vector<int> inorder = {9, 3, 15, 20, 7};
        vector<int> postorder = {9, 15, 7, 20, 3};
        auto lc_result = lc::timed([&] { return solver.buildTree(inorder, postorder); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "inorder = [-1], postorder = [-1]", "[-1]", []() -> std::string {
        Solution solver;
        vector<int> inorder = {-1};
        vector<int> postorder = {-1};
        auto lc_result = lc::timed([&] { return solver.buildTree(inorder, postorder); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
