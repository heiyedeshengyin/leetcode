// ============================================================
// LeetCode 283. 移动零 (Move Zeroes)
// 难度：简单    标签：数组、双指针
// 链接：https://leetcode.cn/problems/move-zeroes/
// ============================================================
// 用法：./lc run 283      编译并运行样例
//       ./lc bench 283    分析执行用时与内存消耗
//       ./lc show 283 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("283. 移动零 (Move Zeroes)");
    suite.add("样例 1", "nums = [0,1,0,3,12]", "[1,3,12,0,0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {0, 1, 0, 3, 12};
        lc::timed([&] { solver.moveZeroes(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0]", "[0]", []() -> std::string {
        Solution solver;
        vector<int> nums = {0};
        lc::timed([&] { solver.moveZeroes(nums); });
        return lc::to_json(nums);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
