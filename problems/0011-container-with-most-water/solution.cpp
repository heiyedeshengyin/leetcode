// ============================================================
// LeetCode 11. 盛最多水的容器 (Container With Most Water)
// 难度：中等    标签：贪心、数组、双指针
// 链接：https://leetcode.cn/problems/container-with-most-water/
// ============================================================
// 用法：./lc run 11      编译并运行样例
//       ./lc bench 11    分析执行用时与内存消耗
//       ./lc show 11 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxArea(vector<int>& height) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("11. 盛最多水的容器 (Container With Most Water)");
    suite.add("样例 1", "[1,8,6,2,5,4,8,3,7]", "49", []() -> std::string {
        Solution solver;
        vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
        auto lc_result = lc::timed([&] { return solver.maxArea(height); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "height = [1,1]", "1", []() -> std::string {
        Solution solver;
        vector<int> height = {1, 1};
        auto lc_result = lc::timed([&] { return solver.maxArea(height); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
