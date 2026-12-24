// ============================================================
// LeetCode 372. 超级次方 (Super Pow)
// 难度：中等    标签：数学、分治、欧拉函数、欧拉定理
// 链接：https://leetcode.cn/problems/super-pow/
// ============================================================
// 用法：./lc run 372      编译并运行样例
//       ./lc bench 372    分析执行用时与内存消耗
//       ./lc show 372 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int superPow(int a, vector<int>& b) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("372. 超级次方 (Super Pow)");
    suite.add("样例 1", "a = 2, b = [3]", "8", []() -> std::string {
        Solution solver;
        auto a = 2;
        vector<int> b = {3};
        auto lc_result = lc::timed([&] { return solver.superPow(a, b); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "a = 2, b = [1,0]", "1024", []() -> std::string {
        Solution solver;
        auto a = 2;
        vector<int> b = {1, 0};
        auto lc_result = lc::timed([&] { return solver.superPow(a, b); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "a = 1, b = [4,3,3,8,5,2]", "1", []() -> std::string {
        Solution solver;
        auto a = 1;
        vector<int> b = {4, 3, 3, 8, 5, 2};
        auto lc_result = lc::timed([&] { return solver.superPow(a, b); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
