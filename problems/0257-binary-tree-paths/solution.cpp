// ============================================================
// LeetCode 257. 二叉树的所有路径 (Binary Tree Paths)
// 难度：简单    标签：树、深度优先搜索、字符串、回溯、二叉树
// 链接：https://leetcode.cn/problems/binary-tree-paths/
// ============================================================
// 用法：./lc run 257      编译并运行样例
//       ./lc bench 257    分析执行用时与内存消耗
//       ./lc show 257 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> binaryTreePaths(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("257. 二叉树的所有路径 (Binary Tree Paths)");
    suite.add("样例 1", "root = [1,2,3,null,5]", "[\"1->2->5\",\"1->3\"]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, std::nullopt, 5});
        auto lc_result = lc::timed([&] { return solver.binaryTreePaths(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "root = [1]", "[\"1\"]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto lc_result = lc::timed([&] { return solver.binaryTreePaths(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
