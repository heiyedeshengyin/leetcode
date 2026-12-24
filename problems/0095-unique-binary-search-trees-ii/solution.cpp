// ============================================================
// LeetCode 95. 不同的二叉搜索树 II (Unique Binary Search Trees II)
// 难度：中等    标签：树、二叉搜索树、动态规划、回溯、二叉树
// 链接：https://leetcode.cn/problems/unique-binary-search-trees-ii/
// ============================================================
// 用法：./lc run 95      编译并运行样例
//       ./lc bench 95    分析执行用时与内存消耗
//       ./lc show 95 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<TreeNode*> generateTrees(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("95. 不同的二叉搜索树 II (Unique Binary Search Trees II)");
    suite.add("样例 1", "n = 3", "[[1,null,2,null,3],[1,null,3,2],[2,1,3],[3,1,null,null,2],[3,2,null,1]]", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.generateTrees(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "n = 1", "[[1]]", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.generateTrees(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
