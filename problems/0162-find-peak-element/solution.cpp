// ============================================================
// LeetCode 162. 寻找峰值 (Find Peak Element)
// 难度：中等    标签：数组、二分查找
// 链接：https://leetcode.cn/problems/find-peak-element/
// ============================================================
// 用法：./lc run 162      编译并运行样例
//       ./lc bench 162    分析执行用时与内存消耗
//       ./lc show 162 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("162. 寻找峰值 (Find Peak Element)");
    suite.add_manual("样例 1", "nums = [1,2,3,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 1};
        auto lc_result = lc::timed([&] { return solver.findPeakElement(nums); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "nums = [1,2,1,3,5,6,4]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 1, 3, 5, 6, 4};
        auto lc_result = lc::timed([&] { return solver.findPeakElement(nums); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
