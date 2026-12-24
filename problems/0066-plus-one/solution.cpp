// ============================================================
// LeetCode 66. 加一 (Plus One)
// 难度：简单    标签：数组、数学
// 链接：https://leetcode.cn/problems/plus-one/
// ============================================================
// 用法：./lc run 66      编译并运行样例
//       ./lc bench 66    分析执行用时与内存消耗
//       ./lc show 66 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("66. 加一 (Plus One)");
    suite.add("样例 1", "digits = [1,2,3]", "[1,2,4]", []() -> std::string {
        Solution solver;
        vector<int> digits = {1, 2, 3};
        auto lc_result = lc::timed([&] { return solver.plusOne(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "digits = [4,3,2,1]", "[4,3,2,2]", []() -> std::string {
        Solution solver;
        vector<int> digits = {4, 3, 2, 1};
        auto lc_result = lc::timed([&] { return solver.plusOne(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "digits = [9,9,9,9]", "[1,0,0,0,0]", []() -> std::string {
        Solution solver;
        vector<int> digits = {9, 9, 9, 9};
        auto lc_result = lc::timed([&] { return solver.plusOne(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "digits = [9]", "[1,0]", []() -> std::string {
        Solution solver;
        vector<int> digits = {9};
        auto lc_result = lc::timed([&] { return solver.plusOne(digits); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
