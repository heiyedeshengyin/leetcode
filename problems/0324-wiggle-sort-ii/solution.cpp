// ============================================================
// LeetCode 324. 摆动排序 II (Wiggle Sort II)
// 难度：中等    标签：贪心、数组、分治、快速选择、排序
// 链接：https://leetcode.cn/problems/wiggle-sort-ii/
// ============================================================
// 用法：./lc run 324      编译并运行样例
//       ./lc bench 324    分析执行用时与内存消耗
//       ./lc show 324 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void wiggleSort(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("324. 摆动排序 II (Wiggle Sort II)");
    suite.add_manual("样例 1", "nums = [1,5,1,1,6,4]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 5, 1, 1, 6, 4};
        lc::timed([&] { solver.wiggleSort(nums); });
        return lc::to_json(nums);
    });
    suite.add_manual("样例 2", "nums = [1,3,2,2,3,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 3, 2, 2, 3, 1};
        lc::timed([&] { solver.wiggleSort(nums); });
        return lc::to_json(nums);
    });
    return suite.run(argc, argv);
}
