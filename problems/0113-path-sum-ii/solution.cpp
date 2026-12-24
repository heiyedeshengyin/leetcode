// ============================================================
// LeetCode 113. 路径总和 II (Path Sum II)
// 难度：中等    标签：树、深度优先搜索、回溯、二叉树
// 链接：https://leetcode.cn/problems/path-sum-ii/
// ============================================================
// 用法：./lc run 113      编译并运行样例
//       ./lc bench 113    分析执行用时与内存消耗
//       ./lc show 113 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("113. 路径总和 II (Path Sum II)");
    suite.add("样例 1", "root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22", "[[5,4,11,2],[5,8,4,5]]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 4, 8, 11, std::nullopt, 13, 4, 7, 2, std::nullopt, std::nullopt, 5, 1});
        auto targetSum = 22;
        auto lc_result = lc::timed([&] { return solver.pathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "root = [1,2,3], targetSum = 5", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2, 3});
        auto targetSum = 5;
        auto lc_result = lc::timed([&] { return solver.pathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "root = [1,2], targetSum = 0", "[]", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1, 2});
        auto targetSum = 0;
        auto lc_result = lc::timed([&] { return solver.pathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
