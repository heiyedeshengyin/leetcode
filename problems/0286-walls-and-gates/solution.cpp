// ============================================================
// LeetCode 286. 墙与门 (Walls and Gates)
// 难度：中等    标签：广度优先搜索、数组、矩阵
// 链接：https://leetcode.cn/problems/walls-and-gates/
// ============================================================
// 用法：./lc run 286      编译并运行样例
//       ./lc bench 286    分析执行用时与内存消耗
//       ./lc show 286 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void wallsAndGates(vector<vector<int>>& rooms) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("286. 墙与门 (Walls and Gates)");
    suite.add_manual("样例 1", "[[2147483647,-1,0,2147483647],[2147483647,2147483647,2147483647,-1],[2147483647,-1,2147483647,-1],[0,-1,2147483647,2147483647]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> rooms = {{2147483647, -1, 0, 2147483647}, {2147483647, 2147483647, 2147483647, -1}, {2147483647, -1, 2147483647, -1}, {0, -1, 2147483647, 2147483647}};
        lc::timed([&] { solver.wallsAndGates(rooms); });
        return lc::to_json(rooms);
    });
    suite.add_manual("样例 2", "[[-1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> rooms = {{-1}};
        lc::timed([&] { solver.wallsAndGates(rooms); });
        return lc::to_json(rooms);
    });
    return suite.run(argc, argv);
}
