// ============================================================
// LeetCode 270. 最接近的二叉搜索树值 (Closest Binary Search Tree Value)
// 难度：简单    标签：树、深度优先搜索、二叉搜索树、二分查找、二叉树
// 链接：https://leetcode.cn/problems/closest-binary-search-tree-value/
// ============================================================
// 用法：./lc run 270      编译并运行样例
//       ./lc bench 270    分析执行用时与内存消耗
//       ./lc show 270 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int closestValue(TreeNode* root, double target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("270. 最接近的二叉搜索树值 (Closest Binary Search Tree Value)");
    suite.add_manual("样例 1", "[4,2,5,1,3]\n3.714286", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({4, 2, 5, 1, 3});
        auto target = 3.714286;
        auto lc_result = lc::timed([&] { return solver.closestValue(root, target); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[1]\n4.428571", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto target = 4.428571;
        auto lc_result = lc::timed([&] { return solver.closestValue(root, target); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
