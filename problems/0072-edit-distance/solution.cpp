// ============================================================
// LeetCode 72. 编辑距离 (Edit Distance)
// 难度：中等    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/edit-distance/
// ============================================================
// 用法：./lc run 72      编译并运行样例
//       ./lc bench 72    分析执行用时与内存消耗
//       ./lc show 72 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minDistance(string word1, string word2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("72. 编辑距离 (Edit Distance)");
    suite.add("样例 1", "word1 = \"horse\", word2 = \"ros\"", "3", []() -> std::string {
        Solution solver;
        auto word1 = "horse";
        auto word2 = "ros";
        auto lc_result = lc::timed([&] { return solver.minDistance(word1, word2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "word1 = \"intention\", word2 = \"execution\"", "5", []() -> std::string {
        Solution solver;
        auto word1 = "intention";
        auto word2 = "execution";
        auto lc_result = lc::timed([&] { return solver.minDistance(word1, word2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
