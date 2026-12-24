// ============================================================
// LeetCode 298. 二叉树最长连续序列 (Binary Tree Longest Consecutive Sequence)
// 难度：中等    标签：树、深度优先搜索、二叉树、树形 DP
// 链接：https://leetcode.cn/problems/binary-tree-longest-consecutive-sequence/
// ============================================================
// 用法：./lc run 298      编译并运行样例
//       ./lc bench 298    分析执行用时与内存消耗
//       ./lc show 298 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int longestConsecutive(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("298. 二叉树最长连续序列 (Binary Tree Longest Consecutive Sequence)");
    suite.add_manual("样例 1", "[1,null,3,2,4,null,null,null,5]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, std::nullopt, 3, 2, 4, std::nullopt, std::nullopt, std::nullopt, 5});
        auto lc_result = lc::timed([&] { return solver.longestConsecutive(root); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[2,null,3,2,null,1]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({2, std::nullopt, 3, 2, std::nullopt, 1});
        auto lc_result = lc::timed([&] { return solver.longestConsecutive(root); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
