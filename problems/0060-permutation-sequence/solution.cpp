// ============================================================
// LeetCode 60. 排列序列 (Permutation Sequence)
// 难度：困难    标签：递归、数学
// 链接：https://leetcode.cn/problems/permutation-sequence/
// ============================================================
// 用法：./lc run 60      编译并运行样例
//       ./lc bench 60    分析执行用时与内存消耗
//       ./lc show 60 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string getPermutation(int n, int k) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("60. 排列序列 (Permutation Sequence)");
    suite.add("样例 1", "n = 3, k = 3", "\"213\"", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.getPermutation(n, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 4, k = 9", "\"2314\"", []() -> std::string {
        Solution solver;
        auto n = 4;
        auto k = 9;
        auto lc_result = lc::timed([&] { return solver.getPermutation(n, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 3, k = 1", "\"123\"", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.getPermutation(n, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
