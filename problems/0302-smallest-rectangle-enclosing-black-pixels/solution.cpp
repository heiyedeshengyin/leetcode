// ============================================================
// LeetCode 302. 包含全部黑色像素的最小矩形 (Smallest Rectangle Enclosing Black Pixels)
// 难度：困难    标签：深度优先搜索、广度优先搜索、数组、二分查找、矩阵
// 链接：https://leetcode.cn/problems/smallest-rectangle-enclosing-black-pixels/
// ============================================================
// 用法：./lc run 302      编译并运行样例
//       ./lc bench 302    分析执行用时与内存消耗
//       ./lc show 302 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minArea(vector<vector<char>>& image, int x, int y) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("302. 包含全部黑色像素的最小矩形 (Smallest Rectangle Enclosing Black Pixels)");
    suite.add_manual("样例 1", "[[\"0\",\"0\",\"1\",\"0\"],[\"0\",\"1\",\"1\",\"0\"],[\"0\",\"1\",\"0\",\"0\"]]\n0\n2", []() -> std::string {
        Solution solver;
        vector<vector<char>> image = {{'0', '0', '1', '0'}, {'0', '1', '1', '0'}, {'0', '1', '0', '0'}};
        auto x = 0;
        auto y = 2;
        auto lc_result = lc::timed([&] { return solver.minArea(image, x, y); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[\"1\"]]\n0\n0", []() -> std::string {
        Solution solver;
        vector<vector<char>> image = {{'1'}};
        auto x = 0;
        auto y = 0;
        auto lc_result = lc::timed([&] { return solver.minArea(image, x, y); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
