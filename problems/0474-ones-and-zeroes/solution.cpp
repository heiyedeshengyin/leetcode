// ============================================================
// LeetCode 474. 一和零 (Ones and Zeroes)
// 难度：中等    标签：数组、字符串、动态规划、背包问题、0-1 背包
// 链接：https://leetcode.cn/problems/ones-and-zeroes/
// ============================================================
// 用法：./lc run 474      编译并运行样例
//       ./lc bench 474    分析执行用时与内存消耗
//       ./lc show 474 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("474. 一和零 (Ones and Zeroes)");
    suite.add("样例 1", "strs = [\"10\", \"0001\", \"111001\", \"1\", \"0\"], m = 5, n = 3", "4", []() -> std::string {
        Solution solver;
        vector<string> strs = {"10", "0001", "111001", "1", "0"};
        auto m = 5;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.findMaxForm(strs, m, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "strs = [\"10\", \"0\", \"1\"], m = 1, n = 1", "2", []() -> std::string {
        Solution solver;
        vector<string> strs = {"10", "0", "1"};
        auto m = 1;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.findMaxForm(strs, m, n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
