// ============================================================
// LeetCode 111. 二叉树的最小深度 (Minimum Depth of Binary Tree)
// 难度：简单    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/minimum-depth-of-binary-tree/
// ============================================================
// 用法：./lc run 111      编译并运行样例
//       ./lc bench 111    分析执行用时与内存消耗
//       ./lc show 111 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minDepth(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("111. 二叉树的最小深度 (Minimum Depth of Binary Tree)");
    suite.add("样例 1", "root = [3,9,20,null,null,15,7]", "2", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
        auto lc_result = lc::timed([&] { return solver.minDepth(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [2,null,3,null,4,null,5,null,6]", "5", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({2, std::nullopt, 3, std::nullopt, 4, std::nullopt, 5, std::nullopt, 6});
        auto lc_result = lc::timed([&] { return solver.minDepth(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
