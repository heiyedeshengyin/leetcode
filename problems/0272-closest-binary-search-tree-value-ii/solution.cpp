// ============================================================
// LeetCode 272. 最接近的二叉搜索树值 II (Closest Binary Search Tree Value II)
// 难度：困难    标签：栈、树、深度优先搜索、二叉搜索树、双指针、二叉树、堆（优先队列）
// 链接：https://leetcode.cn/problems/closest-binary-search-tree-value-ii/
// ============================================================
// 用法：./lc run 272      编译并运行样例
//       ./lc bench 272    分析执行用时与内存消耗
//       ./lc show 272 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> closestKValues(TreeNode* root, double target, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("272. 最接近的二叉搜索树值 II (Closest Binary Search Tree Value II)");
    suite.add_manual("样例 1", "[4,2,5,1,3]\n3.714286\n2", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({4, 2, 5, 1, 3});
        auto target = 3.714286;
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.closestKValues(root, target, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[1]\n0.000000\n1", []() -> std::string {
        Solution solver;
        auto root = lc::make_tree({1});
        auto target = 0.0;
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.closestKValues(root, target, k); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
