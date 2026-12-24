// ============================================================
// LeetCode 222. 完全二叉树的节点个数 (Count Complete Tree Nodes)
// 难度：中等    标签：位运算、树、二分查找、二叉树
// 链接：https://leetcode.cn/problems/count-complete-tree-nodes/
// ============================================================
// 用法：./lc run 222      编译并运行样例
//       ./lc bench 222    分析执行用时与内存消耗
//       ./lc show 222 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countNodes(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("222. 完全二叉树的节点个数 (Count Complete Tree Nodes)");
    suite.add("样例 1", "root = [1,2,3,4,5,6]", "6", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, 4, 5, 6});
        auto lc_result = lc::timed([&] { return solver.countNodes(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = []", "0", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto lc_result = lc::timed([&] { return solver.countNodes(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = [1]", "1", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto lc_result = lc::timed([&] { return solver.countNodes(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
