// ============================================================
// LeetCode 347. 前 K 个高频元素 (Top K Frequent Elements)
// 难度：中等    标签：数组、哈希表、分治、桶排序、计数、快速选择、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/top-k-frequent-elements/
// ============================================================
// 用法：./lc run 347      编译并运行样例
//       ./lc bench 347    分析执行用时与内存消耗
//       ./lc show 347 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("347. 前 K 个高频元素 (Top K Frequent Elements)");
    suite.add("样例 1", "nums = [1,1,1,2,2,3], k = 2", "[1,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 1, 1, 2, 2, 3};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.topKFrequent(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "nums = [1], k = 1", "[1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1};
        auto k = 1;
        auto lc_result = lc::timed([&] { return solver.topKFrequent(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "nums = [1,2,1,2,1,2,3,1,3,2], k = 2", "[1,2]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 1, 2, 1, 2, 3, 1, 3, 2};
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.topKFrequent(nums, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
