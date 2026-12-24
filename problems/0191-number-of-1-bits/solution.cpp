// ============================================================
// LeetCode 191. 位1的个数 (Number of 1 Bits)
// 难度：简单    标签：位运算、分治
// 链接：https://leetcode.cn/problems/number-of-1-bits/
// ============================================================
// 用法：./lc run 191      编译并运行样例
//       ./lc bench 191    分析执行用时与内存消耗
//       ./lc show 191 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int hammingWeight(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("191. 位1的个数 (Number of 1 Bits)");
    suite.add("样例 1", "n = 11", "3", []() -> std::string {
        Solution solver;
        auto n = 11;
        auto lc_result = lc::timed([&] { return solver.hammingWeight(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 128", "1", []() -> std::string {
        Solution solver;
        auto n = 128;
        auto lc_result = lc::timed([&] { return solver.hammingWeight(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 2147483645", "30", []() -> std::string {
        Solution solver;
        auto n = 2147483645;
        auto lc_result = lc::timed([&] { return solver.hammingWeight(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
