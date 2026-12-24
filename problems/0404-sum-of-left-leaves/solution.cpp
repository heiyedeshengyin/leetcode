// ============================================================
// LeetCode 404. 左叶子之和 (Sum of Left Leaves)
// 难度：简单    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/sum-of-left-leaves/
// ============================================================
// 用法：./lc run 404      编译并运行样例
//       ./lc bench 404    分析执行用时与内存消耗
//       ./lc show 404 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int sumOfLeftLeaves(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("404. 左叶子之和 (Sum of Left Leaves)");
    suite.add("样例 1", "root = [3,9,20,null,null,15,7]", "24", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
        auto lc_result = lc::timed([&] { return solver.sumOfLeftLeaves(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [1]", "0", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto lc_result = lc::timed([&] { return solver.sumOfLeftLeaves(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
