// ============================================================
// LeetCode 136. 只出现一次的数字 (Single Number)
// 难度：简单    标签：位运算、数组
// 链接：https://leetcode.cn/problems/single-number/
// ============================================================
// 用法：./lc run 136      编译并运行样例
//       ./lc bench 136    分析执行用时与内存消耗
//       ./lc show 136 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("136. 只出现一次的数字 (Single Number)");
    suite.add("样例 1", "nums = [2,2,1]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 2, 1};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [4,1,2,1,2]", "4", []() -> std::string {
        Solution solver;
        vector<int> nums = {4, 1, 2, 1, 2};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto lc_result = lc::timed([&] { return solver.singleNumber(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
