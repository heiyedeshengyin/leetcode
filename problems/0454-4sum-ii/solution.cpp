// ============================================================
// LeetCode 454. 四数相加 II (4Sum II)
// 难度：中等    标签：数组、哈希表
// 链接：https://leetcode.cn/problems/4sum-ii/
// ============================================================
// 用法：./lc run 454      编译并运行样例
//       ./lc bench 454    分析执行用时与内存消耗
//       ./lc show 454 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("454. 四数相加 II (4Sum II)");
    suite.add("样例 1", "nums1 = [1,2], nums2 = [-2,-1], nums3 = [-1,2], nums4 = [0,2]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {1, 2};
        vector<int> nums2 = {-2, -1};
        vector<int> nums3 = {-1, 2};
        vector<int> nums4 = {0, 2};
        auto lc_result = lc::timed([&] { return solver.fourSumCount(nums1, nums2, nums3, nums4); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums1 = [0], nums2 = [0], nums3 = [0], nums4 = [0]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {0};
        vector<int> nums2 = {0};
        vector<int> nums3 = {0};
        vector<int> nums4 = {0};
        auto lc_result = lc::timed([&] { return solver.fourSumCount(nums1, nums2, nums3, nums4); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
