// ============================================================
// LeetCode 337. 打家劫舍 III (House Robber III)
// 难度：中等    标签：树、深度优先搜索、动态规划、二叉树、树形 DP
// 链接：https://leetcode.cn/problems/house-robber-iii/
// ============================================================
// 用法：./lc run 337      编译并运行样例
//       ./lc bench 337    分析执行用时与内存消耗
//       ./lc show 337 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int rob(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("337. 打家劫舍 III (House Robber III)");
    suite.add("样例 1", "root = [3,2,3,null,3,null,1]", "7", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 2, 3, std::nullopt, 3, std::nullopt, 1});
        auto lc_result = lc::timed([&] { return solver.rob(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "root = [3,4,5,1,3,null,1]", "9", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({3, 4, 5, 1, 3, std::nullopt, 1});
        auto lc_result = lc::timed([&] { return solver.rob(root); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
