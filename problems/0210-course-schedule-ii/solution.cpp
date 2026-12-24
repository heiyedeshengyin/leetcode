// ============================================================
// LeetCode 210. 课程表 II (Course Schedule II)
// 难度：中等    标签：深度优先搜索、广度优先搜索、图、拓扑排序
// 链接：https://leetcode.cn/problems/course-schedule-ii/
// ============================================================
// 用法：./lc run 210      编译并运行样例
//       ./lc bench 210    分析执行用时与内存消耗
//       ./lc show 210 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("210. 课程表 II (Course Schedule II)");
    suite.add_manual("样例 1", "numCourses = 2, prerequisites = [[1,0]]", []() -> std::string {
        Solution solver;
        auto numCourses = 2;
        vector<vector<int>> prerequisites = {{1, 0}};
        auto lc_result = lc::timed([&] { return solver.findOrder(numCourses, prerequisites); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]", []() -> std::string {
        Solution solver;
        auto numCourses = 4;
        vector<vector<int>> prerequisites = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
        auto lc_result = lc::timed([&] { return solver.findOrder(numCourses, prerequisites); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "numCourses = 1, prerequisites = []", []() -> std::string {
        Solution solver;
        auto numCourses = 1;
        vector<vector<int>> prerequisites = {};
        auto lc_result = lc::timed([&] { return solver.findOrder(numCourses, prerequisites); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
