// ============================================================
// LeetCode 475. 供暖器 (Heaters)
// 难度：中等    标签：数组、双指针、二分查找、排序
// 链接：https://leetcode.cn/problems/heaters/
// ============================================================
// 用法：./lc run 475      编译并运行样例
//       ./lc bench 475    分析执行用时与内存消耗
//       ./lc show 475 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findRadius(vector<int>& houses, vector<int>& heaters) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("475. 供暖器 (Heaters)");
    suite.add("样例 1", "houses = [1,2,3], heaters = [2]", "1", []() -> std::string {
        Solution solver;
        vector<int> houses = {1, 2, 3};
        vector<int> heaters = {2};
        auto lc_result = lc::timed([&] { return solver.findRadius(houses, heaters); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "houses = [1,2,3,4], heaters = [1,4]", "1", []() -> std::string {
        Solution solver;
        vector<int> houses = {1, 2, 3, 4};
        vector<int> heaters = {1, 4};
        auto lc_result = lc::timed([&] { return solver.findRadius(houses, heaters); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "houses = [1,5], heaters = [2]", "3", []() -> std::string {
        Solution solver;
        vector<int> houses = {1, 5};
        vector<int> heaters = {2};
        auto lc_result = lc::timed([&] { return solver.findRadius(houses, heaters); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
