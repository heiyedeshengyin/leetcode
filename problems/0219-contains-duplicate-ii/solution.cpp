// ============================================================
// LeetCode 219. 存在重复元素 II (Contains Duplicate II)
// 难度：简单    标签：数组、哈希表、滑动窗口
// 链接：https://leetcode.cn/problems/contains-duplicate-ii/
// ============================================================
// 用法：./lc run 219      编译并运行样例
//       ./lc bench 219    分析执行用时与内存消耗
//       ./lc show 219 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("219. 存在重复元素 II (Contains Duplicate II)");
    suite.add("样例 1", "nums = [1,2,3,1], k = 3", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 1};
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.containsNearbyDuplicate(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [1,0,1,1], k = 1", "true", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 0, 1, 1};
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.containsNearbyDuplicate(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "nums = [1,2,3,1,2,3], k = 2", "false", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3, 1, 2, 3};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.containsNearbyDuplicate(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
