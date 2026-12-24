// ============================================================
// LeetCode 370. 区间加法 (Range Addition)
// 难度：中等    标签：数组、前缀和
// 链接：https://leetcode.cn/problems/range-addition/
// ============================================================
// 用法：./lc run 370      编译并运行样例
//       ./lc bench 370    分析执行用时与内存消耗
//       ./lc show 370 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> getModifiedArray(int length, vector<vector<int>>& updates) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("370. 区间加法 (Range Addition)");
    suite.add_manual("样例 1", "5\n[[1,3,2],[2,4,3],[0,2,-2]]", []() -> std::string {
        Solution solver;
        auto length = 5;
        vector<vector<int>> updates = {{1, 3, 2}, {2, 4, 3}, {0, 2, -2}};
        auto lc_result = lc::timed([&] { return solver.getModifiedArray(length, updates); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "10\n[[2,4,6],[5,6,8],[1,9,-4]]", []() -> std::string {
        Solution solver;
        auto length = 10;
        vector<vector<int>> updates = {{2, 4, 6}, {5, 6, 8}, {1, 9, -4}};
        auto lc_result = lc::timed([&] { return solver.getModifiedArray(length, updates); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
