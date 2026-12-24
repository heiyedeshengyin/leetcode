// ============================================================
// LeetCode 100. 相同的树 (Same Tree)
// 难度：简单    标签：树、深度优先搜索、广度优先搜索、二叉树
// 链接：https://leetcode.cn/problems/same-tree/
// ============================================================
// 用法：./lc run 100      编译并运行样例
//       ./lc bench 100    分析执行用时与内存消耗
//       ./lc show 100 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("100. 相同的树 (Same Tree)");
    suite.add("样例 1", "p = [1,2,3], q = [1,2,3]", "true", []() -> std::string {
        Solution solver;
        auto p = lc::make_tree({1, 2, 3});
        auto q = lc::make_tree({1, 2, 3});
        auto lc_result = lc::timed([&] { return solver.isSameTree(p, q); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "p = [1,2], q = [1,null,2]", "false", []() -> std::string {
        Solution solver;
        auto p = lc::make_tree({1, 2});
        auto q = lc::make_tree({1, std::nullopt, 2});
        auto lc_result = lc::timed([&] { return solver.isSameTree(p, q); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "p = [1,2,1], q = [1,1,2]", "false", []() -> std::string {
        Solution solver;
        auto p = lc::make_tree({1, 2, 1});
        auto q = lc::make_tree({1, 1, 2});
        auto lc_result = lc::timed([&] { return solver.isSameTree(p, q); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
