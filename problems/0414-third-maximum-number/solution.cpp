// ============================================================
// LeetCode 414. 第三大的数 (Third Maximum Number)
// 难度：简单    标签：数组、排序
// 链接：https://leetcode.cn/problems/third-maximum-number/
// ============================================================
// 用法：./lc run 414      编译并运行样例
//       ./lc bench 414    分析执行用时与内存消耗
//       ./lc show 414 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int thirdMax(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("414. 第三大的数 (Third Maximum Number)");
    suite.add("样例 1", "[3, 2, 1]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 1};
        auto lc_result = lc::timed([&] { return solver.thirdMax(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "[1, 2]", "2", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2};
        auto lc_result = lc::timed([&] { return solver.thirdMax(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "[2, 2, 3, 1]", "1", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 2, 3, 1};
        auto lc_result = lc::timed([&] { return solver.thirdMax(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
