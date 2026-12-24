// ============================================================
// LeetCode 361. 轰炸敌人 (Bomb Enemy)
// 难度：中等    标签：数组、动态规划、矩阵
// 链接：https://leetcode.cn/problems/bomb-enemy/
// ============================================================
// 用法：./lc run 361      编译并运行样例
//       ./lc bench 361    分析执行用时与内存消耗
//       ./lc show 361 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int maxKilledEnemies(vector<vector<char>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("361. 轰炸敌人 (Bomb Enemy)");
    suite.add_manual("样例 1", "[[\"0\",\"E\",\"0\",\"0\"],[\"E\",\"0\",\"W\",\"E\"],[\"0\",\"E\",\"0\",\"0\"]]", []() -> std::string {
        Solution solver;
        vector<vector<char>> grid = {{'0', 'E', '0', '0'}, {'E', '0', 'W', 'E'}, {'0', 'E', '0', '0'}};
        auto lc_result = lc::timed([&] { return solver.maxKilledEnemies(grid); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[\"W\",\"W\",\"W\"],[\"0\",\"0\",\"0\"],[\"E\",\"E\",\"E\"]]", []() -> std::string {
        Solution solver;
        vector<vector<char>> grid = {{'W', 'W', 'W'}, {'0', '0', '0'}, {'E', 'E', 'E'}};
        auto lc_result = lc::timed([&] { return solver.maxKilledEnemies(grid); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
