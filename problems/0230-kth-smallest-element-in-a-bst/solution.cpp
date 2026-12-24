// ============================================================
// LeetCode 230. 二叉搜索树中第 K 小的元素 (Kth Smallest Element in a BST)
// 难度：中等    标签：树、深度优先搜索、二叉搜索树、二叉树
// 链接：https://leetcode.cn/problems/kth-smallest-element-in-a-bst/
// ============================================================
// 用法：./lc run 230      编译并运行样例
//       ./lc bench 230    分析执行用时与内存消耗
//       ./lc show 230 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("230. 二叉搜索树中第 K 小的元素 (Kth Smallest Element in a BST)");
    suite.add("样例 1", "root = [3,1,4,null,2], k = 1", "1", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 1, 4, std::nullopt, 2});
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.kthSmallest(root, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [5,3,6,2,4,null,null,1], k = 3", "3", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 3, 6, 2, 4, std::nullopt, std::nullopt, 1});
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.kthSmallest(root, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
