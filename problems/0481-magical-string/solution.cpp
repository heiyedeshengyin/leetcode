// ============================================================
// LeetCode 481. 神奇字符串 (Magical String)
// 难度：中等    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/magical-string/
// ============================================================
// 用法：./lc run 481      编译并运行样例
//       ./lc bench 481    分析执行用时与内存消耗
//       ./lc show 481 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int magicalString(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("481. 神奇字符串 (Magical String)");
    suite.add("样例 1", "n = 6", "3", []() -> std::string {
        Solution solver;
        auto n = 6;
        auto lc_result = lc::timed([&] { return solver.magicalString(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 1", "1", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.magicalString(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
