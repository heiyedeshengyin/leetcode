// ============================================================
// LeetCode 97. 交错字符串 (Interleaving String)
// 难度：中等    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/interleaving-string/
// ============================================================
// 用法：./lc run 97      编译并运行样例
//       ./lc bench 97    分析执行用时与内存消耗
//       ./lc show 97 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("97. 交错字符串 (Interleaving String)");
    suite.add("样例 1", "s1 = \"aabcc\", s2 = \"dbbca\", s3 = \"aadbbcbcac\"", "true", []() -> std::string {
        Solution solver;
        auto s1 = "aabcc";
        auto s2 = "dbbca";
        auto s3 = "aadbbcbcac";
        auto lc_result = lc::timed([&] { return solver.isInterleave(s1, s2, s3); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s1 = \"aabcc\", s2 = \"dbbca\", s3 = \"aadbbbaccc\"", "false", []() -> std::string {
        Solution solver;
        auto s1 = "aabcc";
        auto s2 = "dbbca";
        auto s3 = "aadbbbaccc";
        auto lc_result = lc::timed([&] { return solver.isInterleave(s1, s2, s3); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s1 = \"\", s2 = \"\", s3 = \"\"", "true", []() -> std::string {
        Solution solver;
        auto s1 = "";
        auto s2 = "";
        auto s3 = "";
        auto lc_result = lc::timed([&] { return solver.isInterleave(s1, s2, s3); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
