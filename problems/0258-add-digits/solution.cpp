// ============================================================
// LeetCode 258. 各位相加 (Add Digits)
// 难度：简单    标签：数学、数论、模拟
// 链接：https://leetcode.cn/problems/add-digits/
// ============================================================
// 用法：./lc run 258      编译并运行样例
//       ./lc bench 258    分析执行用时与内存消耗
//       ./lc show 258 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int addDigits(int num) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("258. 各位相加 (Add Digits)");
    suite.add("样例 1", "num = 38", "2", []() -> std::string {
        Solution solver;
        auto num = 38;
        auto lc_result = lc::timed([&] { return solver.addDigits(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "num = 0", "0", []() -> std::string {
        Solution solver;
        auto num = 0;
        auto lc_result = lc::timed([&] { return solver.addDigits(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
