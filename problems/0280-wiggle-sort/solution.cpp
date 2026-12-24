// ============================================================
// LeetCode 280. 摆动排序 (Wiggle Sort)
// 难度：中等    标签：贪心、数组、排序
// 链接：https://leetcode.cn/problems/wiggle-sort/
// ============================================================
// 用法：./lc run 280      编译并运行样例
//       ./lc bench 280    分析执行用时与内存消耗
//       ./lc show 280 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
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
    lc::TestSuite suite("280. 摆动排序 (Wiggle Sort)");
    suite.add_manual("样例 1", "[3,5,2,1,6,4]", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 5, 2, 1, 6, 4};
        lc::timed([&] { solver.wiggleSort(nums); });
        return lc::to_json(nums);
    });
    suite.add_manual("样例 2", "[6,6,5,6,3,8]", []() -> std::string {
        Solution solver;
        vector<int> nums = {6, 6, 5, 6, 3, 8};
        lc::timed([&] { solver.wiggleSort(nums); });
        return lc::to_json(nums);
    });
    return suite.run(argc, argv);
}
