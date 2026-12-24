// ============================================================
// LeetCode 496. 下一个更大元素 I (Next Greater Element I)
// 难度：简单    标签：栈、数组、哈希表、单调栈
// 链接：https://leetcode.cn/problems/next-greater-element-i/
// ============================================================
// 用法：./lc run 496      编译并运行样例
//       ./lc bench 496    分析执行用时与内存消耗
//       ./lc show 496 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("496. 下一个更大元素 I (Next Greater Element I)");
    suite.add("样例 1", "nums1 = [4,1,2], nums2 = [1,3,4,2]", "[-1,3,-1]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {4, 1, 2};
        vector<int> nums2 = {1, 3, 4, 2};
        auto lc_result = lc::timed([&] { return solver.nextGreaterElement(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums1 = [2,4], nums2 = [1,2,3,4]", "[3,-1]", []() -> std::string {
        Solution solver;
        vector<int> nums1 = {2, 4};
        vector<int> nums2 = {1, 2, 3, 4};
        auto lc_result = lc::timed([&] { return solver.nextGreaterElement(nums1, nums2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
