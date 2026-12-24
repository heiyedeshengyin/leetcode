// ============================================================
// LeetCode 201. 数字范围按位与 (Bitwise AND of Numbers Range)
// 难度：中等    标签：位运算
// 链接：https://leetcode.cn/problems/bitwise-and-of-numbers-range/
// ============================================================
// 用法：./lc run 201      编译并运行样例
//       ./lc bench 201    分析执行用时与内存消耗
//       ./lc show 201 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("201. 数字范围按位与 (Bitwise AND of Numbers Range)");
    suite.add("样例 1", "left = 5, right = 7", "4", []() -> std::string {
        Solution solver;
        auto left = 5;
        auto right = 7;
        auto lc_result = lc::timed([&] { return solver.rangeBitwiseAnd(left, right); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "left = 0, right = 0", "0", []() -> std::string {
        Solution solver;
        auto left = 0;
        auto right = 0;
        auto lc_result = lc::timed([&] { return solver.rangeBitwiseAnd(left, right); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "left = 1, right = 2147483647", "0", []() -> std::string {
        Solution solver;
        auto left = 1;
        auto right = 2147483647;
        auto lc_result = lc::timed([&] { return solver.rangeBitwiseAnd(left, right); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
