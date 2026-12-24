// ============================================================
// LeetCode 466. 统计重复个数 (Count The Repetitions)
// 难度：困难    标签：双指针、字符串、动态规划
// 链接：https://leetcode.cn/problems/count-the-repetitions/
// ============================================================
// 用法：./lc run 466      编译并运行样例
//       ./lc bench 466    分析执行用时与内存消耗
//       ./lc show 466 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("466. 统计重复个数 (Count The Repetitions)");
    suite.add("样例 1", "s1 = \"acb\", n1 = 4, s2 = \"ab\", n2 = 2", "2", []() -> std::string {
        Solution solver;
        auto s1 = "acb";
        auto n1 = 4;
        auto s2 = "ab";
        auto n2 = 2;
        auto lc_result = lc::timed([&] { return solver.getMaxRepetitions(s1, n1, s2, n2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s1 = \"acb\", n1 = 1, s2 = \"acb\", n2 = 1", "1", []() -> std::string {
        Solution solver;
        auto s1 = "acb";
        auto n1 = 1;
        auto s2 = "acb";
        auto n2 = 1;
        auto lc_result = lc::timed([&] { return solver.getMaxRepetitions(s1, n1, s2, n2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
