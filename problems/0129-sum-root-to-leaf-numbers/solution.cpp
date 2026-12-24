// ============================================================
// LeetCode 129. 求根节点到叶节点数字之和 (Sum Root to Leaf Numbers)
// 难度：中等    标签：树、深度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/sum-root-to-leaf-numbers/
// ============================================================
// 用法：./lc run 129      编译并运行样例
//       ./lc bench 129    分析执行用时与内存消耗
//       ./lc show 129 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int sumNumbers(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("129. 求根节点到叶节点数字之和 (Sum Root to Leaf Numbers)");
    suite.add("样例 1", "root = [1,2,3]", "25", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3});
        auto lc_result = lc::timed([&] { return solver.sumNumbers(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [4,9,0,5,1]", "1026", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({4, 9, 0, 5, 1});
        auto lc_result = lc::timed([&] { return solver.sumNumbers(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
