// ============================================================
// LeetCode 98. 验证二叉搜索树 (Validate Binary Search Tree)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、二叉树
// 链接：https://leetcode.cn/problems/validate-binary-search-tree/
// ============================================================
// 用法：./lc run 98      编译并运行样例
//       ./lc bench 98    分析执行用时与内存消耗
//       ./lc show 98 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("98. 验证二叉搜索树 (Validate Binary Search Tree)");
    suite.add("样例 1", "root = [2,1,3]", "true", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({2, 1, 3});
        auto lc_result = lc::timed([&] { return solver.isValidBST(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [5,1,4,null,null,3,6]", "false", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 1, 4, std::nullopt, std::nullopt, 3, 6});
        auto lc_result = lc::timed([&] { return solver.isValidBST(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
