// ============================================================
// LeetCode 403. 青蛙过河 (Frog Jump)
// 难度：困难    标签：数组、动态规划
// 链接：https://leetcode.cn/problems/frog-jump/
// ============================================================
// 用法：./lc run 403      编译并运行样例
//       ./lc bench 403    分析执行用时与内存消耗
//       ./lc show 403 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canCross(vector<int>& stones) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("403. 青蛙过河 (Frog Jump)");
    suite.add("样例 1", "stones = [0,1,3,5,6,8,12,17]", "true", []() -> std::string {
        Solution solver;
        vector<int> stones = {0, 1, 3, 5, 6, 8, 12, 17};
        auto lc_result = lc::timed([&] { return solver.canCross(stones); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "stones = [0,1,2,3,4,8,9,11]", "false", []() -> std::string {
        Solution solver;
        vector<int> stones = {0, 1, 2, 3, 4, 8, 9, 11};
        auto lc_result = lc::timed([&] { return solver.canCross(stones); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
