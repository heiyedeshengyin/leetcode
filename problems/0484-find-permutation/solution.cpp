// ============================================================
// LeetCode 484. 寻找排列 (Find Permutation)
// 难度：中等    标签：栈、贪心、数组、字符串
// 链接：https://leetcode.cn/problems/find-permutation/
// ============================================================
// 用法：./lc run 484      编译并运行样例
//       ./lc bench 484    分析执行用时与内存消耗
//       ./lc show 484 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findPermutation(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("484. 寻找排列 (Find Permutation)");
    suite.add_manual("样例 1", "\"I\"", []() -> std::string {
        Solution solver;
        auto s = "I";
        auto lc_result = lc::timed([&] { return solver.findPermutation(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"DI\"", []() -> std::string {
        Solution solver;
        auto s = "DI";
        auto lc_result = lc::timed([&] { return solver.findPermutation(s); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
