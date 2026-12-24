// ============================================================
// LeetCode 305. 岛屿数量 II (Number of Islands II)
// 难度：困难    标签：并查集、数组、哈希表
// 链接：https://leetcode.cn/problems/number-of-islands-ii/
// ============================================================
// 用法：./lc run 305      编译并运行样例
//       ./lc bench 305    分析执行用时与内存消耗
//       ./lc show 305 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("305. 岛屿数量 II (Number of Islands II)");
    suite.add_manual("样例 1", "3\n3\n[[0,0],[0,1],[1,2],[2,1]]", []() -> std::string {
        Solution solver;
        auto m = 3;
        auto n = 3;
        vector<vector<int>> positions = {{0, 0}, {0, 1}, {1, 2}, {2, 1}};
        auto lc_result = lc::timed([&] { return solver.numIslands2(m, n, positions); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "1\n1\n[[0,0]]", []() -> std::string {
        Solution solver;
        auto m = 1;
        auto n = 1;
        vector<vector<int>> positions = {{0, 0}};
        auto lc_result = lc::timed([&] { return solver.numIslands2(m, n, positions); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
