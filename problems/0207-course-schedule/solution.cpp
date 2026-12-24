// ============================================================
// LeetCode 207. 课程表 (Course Schedule)
// 难度：中等    标签：深度优先搜索、广度优先搜索、图、拓扑排序、有向无环图
// 链接：https://leetcode.cn/problems/course-schedule/
// ============================================================
// 用法：./lc run 207      编译并运行样例
//       ./lc bench 207    分析执行用时与内存消耗
//       ./lc show 207 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("207. 课程表 (Course Schedule)");
    suite.add("样例 1", "numCourses = 2, prerequisites = [[1,0]]", "true", []() -> std::string {
        Solution solver;
        auto numCourses = 2;
        vector<vector<int>> prerequisites = {{1, 0}};
        auto lc_result = lc::timed([&] { return solver.canFinish(numCourses, prerequisites); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "numCourses = 2, prerequisites = [[1,0],[0,1]]", "false", []() -> std::string {
        Solution solver;
        auto numCourses = 2;
        vector<vector<int>> prerequisites = {{1, 0}, {0, 1}};
        auto lc_result = lc::timed([&] { return solver.canFinish(numCourses, prerequisites); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
