// ============================================================
// LeetCode 437. 路径总和 III (Path Sum III)
// 难度：中等    标签：树、深度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/path-sum-iii/
// ============================================================
// 用法：./lc run 437      编译并运行样例
//       ./lc bench 437    分析执行用时与内存消耗
//       ./lc show 437 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("437. 路径总和 III (Path Sum III)");
    suite.add("样例 1", "root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8", "3", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({10, 5, -3, 3, 2, std::nullopt, 11, 3, -2, std::nullopt, 1});
        auto targetSum = 8;
        auto lc_result = lc::timed([&] { return solver.pathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22", "3", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({5, 4, 8, 11, std::nullopt, 13, 4, 7, 2, std::nullopt, std::nullopt, 5, 1});
        auto targetSum = 22;
        auto lc_result = lc::timed([&] { return solver.pathSum(root, targetSum); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
