// ============================================================
// LeetCode 391. 完美矩形 (Perfect Rectangle)
// 难度：困难    标签：几何、数组、哈希表、数学、扫描线
// 链接：https://leetcode.cn/problems/perfect-rectangle/
// ============================================================
// 用法：./lc run 391      编译并运行样例
//       ./lc bench 391    分析执行用时与内存消耗
//       ./lc show 391 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("391. 完美矩形 (Perfect Rectangle)");
    suite.add("样例 1", "rectangles = [[1,1,3,3],[3,1,4,2],[3,2,4,4],[1,3,2,4],[2,3,3,4]]", "true", []() -> std::string {
        Solution solver;
        vector<vector<int>> rectangles = {{1, 1, 3, 3}, {3, 1, 4, 2}, {3, 2, 4, 4}, {1, 3, 2, 4}, {2, 3, 3, 4}};
        auto lc_result = lc::timed([&] { return solver.isRectangleCover(rectangles); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "rectangles = [[1,1,2,3],[1,3,2,4],[3,1,4,2],[3,2,4,4]]", "false", []() -> std::string {
        Solution solver;
        vector<vector<int>> rectangles = {{1, 1, 2, 3}, {1, 3, 2, 4}, {3, 1, 4, 2}, {3, 2, 4, 4}};
        auto lc_result = lc::timed([&] { return solver.isRectangleCover(rectangles); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "rectangles = [[1,1,3,3],[3,1,4,2],[1,3,2,4],[2,2,4,4]]", "false", []() -> std::string {
        Solution solver;
        vector<vector<int>> rectangles = {{1, 1, 3, 3}, {3, 1, 4, 2}, {1, 3, 2, 4}, {2, 2, 4, 4}};
        auto lc_result = lc::timed([&] { return solver.isRectangleCover(rectangles); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
