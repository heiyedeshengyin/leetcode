// ============================================================
// LeetCode 217. 存在重复元素 (Contains Duplicate)
// 难度：简单    标签：数组、哈希表、排序
// 链接：https://leetcode.cn/problems/contains-duplicate/
// ============================================================
// 用法：./lc run 217      编译并运行样例
//       ./lc bench 217    分析执行用时与内存消耗
//       ./lc show 217 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("217. 存在重复元素 (Contains Duplicate)");
    suite.add("样例 1", "nums = [1,2,3,1]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 1};
        auto lc_result = lc::timed([&] { return solver.containsDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,2,3,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 4};
        auto lc_result = lc::timed([&] { return solver.containsDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,1,1,3,3,4,3,2,4,2]", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2};
        auto lc_result = lc::timed([&] { return solver.containsDuplicate(nums); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
