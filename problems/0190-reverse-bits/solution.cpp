// ============================================================
// LeetCode 190. 颠倒二进制位 (Reverse Bits)
// 难度：简单    标签：位运算、分治
// 链接：https://leetcode.cn/problems/reverse-bits/
// ============================================================
// 用法：./lc run 190      编译并运行样例
//       ./lc bench 190    分析执行用时与内存消耗
//       ./lc show 190 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int reverseBits(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("190. 颠倒二进制位 (Reverse Bits)");
    suite.add("样例 1", "n = 43261596", "964176192", []() -> std::string {
        Solution solver;
        auto n = 43261596;
        auto lc_result = lc::timed([&] { return solver.reverseBits(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 2147483644", "1073741822", []() -> std::string {
        Solution solver;
        auto n = 2147483644;
        auto lc_result = lc::timed([&] { return solver.reverseBits(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
