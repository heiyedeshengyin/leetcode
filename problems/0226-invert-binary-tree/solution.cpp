// ============================================================
// LeetCode 226. 翻转二叉树 (Invert Binary Tree)
// 难度：简单    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/invert-binary-tree/
// ============================================================
// 用法：./lc run 226      编译并运行样例
//       ./lc bench 226    分析执行用时与内存消耗
//       ./lc show 226 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("226. 翻转二叉树 (Invert Binary Tree)");
    suite.add("样例 1", "root = [4,2,7,1,3,6,9]", "[4,7,2,9,6,3,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({4, 2, 7, 1, 3, 6, 9});
        auto lc_result = lc::timed([&] { return solver.invertTree(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [2,1,3]", "[2,3,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({2, 1, 3});
        auto lc_result = lc::timed([&] { return solver.invertTree(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = []", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto lc_result = lc::timed([&] { return solver.invertTree(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
