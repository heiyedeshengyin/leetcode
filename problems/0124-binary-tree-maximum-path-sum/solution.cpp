// ============================================================
// LeetCode 124. 二叉树中的最大路径和 (Binary Tree Maximum Path Sum)
// 难度：困难    标签：树、深度优先搜索、动态规划、二叉树、树形 DP
// 链接：https://leetcode.cn/problems/binary-tree-maximum-path-sum/
// ============================================================
// 用法：./lc run 124      编译并运行样例
//       ./lc bench 124    分析执行用时与内存消耗
//       ./lc show 124 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("124. 二叉树中的最大路径和 (Binary Tree Maximum Path Sum)");
    suite.add("样例 1", "root = [1,2,3]", "6", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3});
        auto lc_result = lc::timed([&] { return solver.maxPathSum(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [-10,9,20,null,null,15,7]", "42", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({-10, 9, 20, std::nullopt, std::nullopt, 15, 7});
        auto lc_result = lc::timed([&] { return solver.maxPathSum(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
