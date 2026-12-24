// ============================================================
// LeetCode 450. 删除二叉搜索树中的节点 (Delete Node in a BST)
// 难度：中等    标签：树、二叉搜索树、二叉树
// 链接：https://leetcode.cn/problems/delete-node-in-a-bst/
// ============================================================
// 用法：./lc run 450      编译并运行样例
//       ./lc bench 450    分析执行用时与内存消耗
//       ./lc show 450 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("450. 删除二叉搜索树中的节点 (Delete Node in a BST)");
    suite.add_manual("样例 1", "root = [5,3,6,2,4,null,7], key = 3", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 3, 6, 2, 4, std::nullopt, 7});
        auto key = 3;
        auto lc_result = lc::timed([&] { return solver.deleteNode(root, key); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "root = [5,3,6,2,4,null,7], key = 0", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 3, 6, 2, 4, std::nullopt, 7});
        auto key = 0;
        auto lc_result = lc::timed([&] { return solver.deleteNode(root, key); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "root = [], key = 0", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto key = 0;
        auto lc_result = lc::timed([&] { return solver.deleteNode(root, key); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
