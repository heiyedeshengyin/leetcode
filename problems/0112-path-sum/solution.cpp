// ============================================================
// LeetCode 112. 路径总和 (Path Sum)
// 难度：简单    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/path-sum/
// ============================================================
// 用法：./lc run 112      编译并运行样例
//       ./lc bench 112    分析执行用时与内存消耗
//       ./lc show 112 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("112. 路径总和 (Path Sum)");
    suite.add("样例 1", "root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22", "true", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 4, 8, 11, std::nullopt, 13, 4, 7, 2, std::nullopt, std::nullopt, std::nullopt, 1});
        auto targetSum = 22;
        auto lc_result = lc::timed([&] { return solver.hasPathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [1,2,3], targetSum = 5", "false", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3});
        auto targetSum = 5;
        auto lc_result = lc::timed([&] { return solver.hasPathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "root = [], targetSum = 0", "false", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({});
        auto targetSum = 0;
        auto lc_result = lc::timed([&] { return solver.hasPathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
