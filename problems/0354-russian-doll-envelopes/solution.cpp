// ============================================================
// LeetCode 354. 俄罗斯套娃信封问题 (Russian Doll Envelopes)
// 难度：困难    标签：数组、二分查找、动态规划、排序、最长上升子序列
// 链接：https://leetcode.cn/problems/russian-doll-envelopes/
// ============================================================
// 用法：./lc run 354      编译并运行样例
//       ./lc bench 354    分析执行用时与内存消耗
//       ./lc show 354 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("354. 俄罗斯套娃信封问题 (Russian Doll Envelopes)");
    suite.add("样例 1", "envelopes = [[5,4],[6,4],[6,7],[2,3]]", "3", []() -> std::string {
        Solution solver;
        vector<vector<int>> envelopes = {{5, 4}, {6, 4}, {6, 7}, {2, 3}};
        auto lc_result = lc::timed([&] { return solver.maxEnvelopes(envelopes); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "envelopes = [[1,1],[1,1],[1,1]]", "1", []() -> std::string {
        Solution solver;
        vector<vector<int>> envelopes = {{1, 1}, {1, 1}, {1, 1}};
        auto lc_result = lc::timed([&] { return solver.maxEnvelopes(envelopes); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
