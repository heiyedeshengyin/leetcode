// ============================================================
// LeetCode 114. 二叉树展开为链表 (Flatten Binary Tree to Linked List)
// 难度：中等    标签：栈、树、深度优先搜索、链表、二叉树
// 链接：https://leetcode.cn/problems/flatten-binary-tree-to-linked-list/
// ============================================================
// 用法：./lc run 114      编译并运行样例
//       ./lc bench 114    分析执行用时与内存消耗
//       ./lc show 114 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void flatten(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("114. 二叉树展开为链表 (Flatten Binary Tree to Linked List)");
    suite.add("样例 1", "root = [1,2,5,3,4,null,6]", "[1,null,2,null,3,null,4,null,5,null,6]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 5, 3, 4, std::nullopt, 6});
        lc::timed([&] { solver.flatten(root); });
        return lc::to_json(root);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = []", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        lc::timed([&] { solver.flatten(root); });
        return lc::to_json(root);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = [0]", "[0]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({0});
        lc::timed([&] { solver.flatten(root); });
        return lc::to_json(root);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
