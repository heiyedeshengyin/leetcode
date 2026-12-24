// ============================================================
// LeetCode 260. 只出现一次的数字 III (Single Number III)
// 难度：中等    标签：位运算、数组
// 链接：https://leetcode.cn/problems/single-number-iii/
// ============================================================
// 用法：./lc run 260      编译并运行样例
//       ./lc bench 260    分析执行用时与内存消耗
//       ./lc show 260 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("260. 只出现一次的数字 III (Single Number III)");
    suite.add("样例 1", "nums = [1,2,1,3,2,5]", "[3,5]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 1, 3, 2, 5};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums = [-1,0]", "[-1,0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {-1, 0};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "nums = [0,1]", "[1,0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
