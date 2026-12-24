// ============================================================
// LeetCode 145. 二叉树的后序遍历 (Binary Tree Postorder Traversal)
// 难度：简单    标签：栈、树、深度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/binary-tree-postorder-traversal/
// ============================================================
// 用法：./lc run 145      编译并运行样例
//       ./lc bench 145    分析执行用时与内存消耗
//       ./lc show 145 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("145. 二叉树的后序遍历 (Binary Tree Postorder Traversal)");
    suite.add("样例 1", "root = [1,null,2,3]", "[3,2,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, std::nullopt, 2, 3});
        auto lc_result = lc::timed([&] { return solver.postorderTraversal(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [1,2,3,4,5,null,8,null,null,6,7,9]", "[4,6,7,5,2,9,8,3,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, 4, 5, std::nullopt, 8, std::nullopt, std::nullopt, 6, 7, 9});
        auto lc_result = lc::timed([&] { return solver.postorderTraversal(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = []", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto lc_result = lc::timed([&] { return solver.postorderTraversal(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "root = [1]", "[1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto lc_result = lc::timed([&] { return solver.postorderTraversal(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
