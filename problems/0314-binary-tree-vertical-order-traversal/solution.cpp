// ============================================================
// LeetCode 314. 二叉树的垂直遍历 (Binary Tree Vertical Order Traversal)
// 难度：中等    标签：树、深度优先搜索、广度优先搜索、哈希表、二叉树、排序
// 链接：https://leetcode.cn/problems/binary-tree-vertical-order-traversal/
// ============================================================
// 用法：./lc run 314      编译并运行样例
//       ./lc bench 314    分析执行用时与内存消耗
//       ./lc show 314 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> verticalOrder(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("314. 二叉树的垂直遍历 (Binary Tree Vertical Order Traversal)");
    suite.add_manual("样例 1", "[3,9,20,null,null,15,7]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
        auto lc_result = lc::timed([&] { return solver.verticalOrder(root); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[3,9,8,4,0,1,7]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 9, 8, 4, 0, 1, 7});
        auto lc_result = lc::timed([&] { return solver.verticalOrder(root); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[1,2,3,4,10,9,11,null,5,null,null,null,null,null,null,null,6]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, 4, 10, 9, 11, std::nullopt, 5, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, 6});
        auto lc_result = lc::timed([&] { return solver.verticalOrder(root); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
