// ============================================================
// LeetCode 406. 根据身高重建队列 (Queue Reconstruction by Height)
// 难度：中等    标签：树状数组、线段树、数组、排序
// 链接：https://leetcode.cn/problems/queue-reconstruction-by-height/
// ============================================================
// 用法：./lc run 406      编译并运行样例
//       ./lc bench 406    分析执行用时与内存消耗
//       ./lc show 406 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("406. 根据身高重建队列 (Queue Reconstruction by Height)");
    suite.add("样例 1", "people = [[7,0],[4,4],[7,1],[5,0],[6,1],[5,2]]", "[[5,0],[7,0],[5,2],[6,1],[4,4],[7,1]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> people = {{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}};
        auto lc_result = lc::timed([&] { return solver.reconstructQueue(people); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "people = [[6,0],[5,0],[4,0],[3,2],[2,2],[1,4]]", "[[4,0],[5,0],[2,2],[3,2],[1,4],[6,0]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> people = {{6, 0}, {5, 0}, {4, 0}, {3, 2}, {2, 2}, {1, 4}};
        auto lc_result = lc::timed([&] { return solver.reconstructQueue(people); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
