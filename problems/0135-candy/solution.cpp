// ============================================================
// LeetCode 135. 分发糖果 (Candy)
// 难度：困难    标签：贪心、数组
// 链接：https://leetcode.cn/problems/candy/
// ============================================================
// 用法：./lc run 135      编译并运行样例
//       ./lc bench 135    分析执行用时与内存消耗
//       ./lc show 135 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int candy(vector<int>& ratings) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("135. 分发糖果 (Candy)");
    suite.add("样例 1", "ratings = [1,0,2]", "5", []() -> std::string {
        Solution solver;
        vector<int> ratings = {1, 0, 2};
        auto lc_result = lc::timed([&] { return solver.candy(ratings); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "ratings = [1,2,2]", "4", []() -> std::string {
        Solution solver;
        vector<int> ratings = {1, 2, 2};
        auto lc_result = lc::timed([&] { return solver.candy(ratings); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
