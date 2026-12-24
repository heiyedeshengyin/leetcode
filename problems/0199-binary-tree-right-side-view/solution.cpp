// ============================================================
// LeetCode 199. 二叉树的右视图 (Binary Tree Right Side View)
// 难度：中等    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/binary-tree-right-side-view/
// ============================================================
// 用法：./lc run 199      编译并运行样例
//       ./lc bench 199    分析执行用时与内存消耗
//       ./lc show 199 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("199. 二叉树的右视图 (Binary Tree Right Side View)");
    suite.add("样例 1", "root = [1,2,3,null,5,null,4]", "[1,3,4]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, std::nullopt, 5, std::nullopt, 4});
        auto lc_result = lc::timed([&] { return solver.rightSideView(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [1,2,3,4,null,null,null,5]", "[1,3,4,5]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3, 4, std::nullopt, std::nullopt, std::nullopt, 5});
        auto lc_result = lc::timed([&] { return solver.rightSideView(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = [1,null,3]", "[1,3]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, std::nullopt, 3});
        auto lc_result = lc::timed([&] { return solver.rightSideView(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "root = []", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto lc_result = lc::timed([&] { return solver.rightSideView(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
