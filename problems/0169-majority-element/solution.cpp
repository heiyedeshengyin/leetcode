// ============================================================
// LeetCode 169. 多数元素 (Majority Element)
// 难度：简单    标签：数组、哈希表、分治、计数、排序、摩尔投票算法
// 链接：https://leetcode.cn/problems/majority-element/
// ============================================================
// 用法：./lc run 169      编译并运行样例
//       ./lc bench 169    分析执行用时与内存消耗
//       ./lc show 169 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("169. 多数元素 (Majority Element)");
    suite.add("样例 1", "nums = [3,2,3]", "3", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 3};
        auto lc_result = lc::timed([&] { return solver.majorityElement(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [2,2,1,1,1,2,2]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 2, 1, 1, 1, 2, 2};
        auto lc_result = lc::timed([&] { return solver.majorityElement(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
