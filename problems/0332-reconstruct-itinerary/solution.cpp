// ============================================================
// LeetCode 332. 重新安排行程 (Reconstruct Itinerary)
// 难度：困难    标签：深度优先搜索、图、数组、字符串、排序、欧拉路径、欧拉回路、堆（优先队列）、半欧拉图
// 链接：https://leetcode.cn/problems/reconstruct-itinerary/
// ============================================================
// 用法：./lc run 332      编译并运行样例
//       ./lc bench 332    分析执行用时与内存消耗
//       ./lc show 332 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("332. 重新安排行程 (Reconstruct Itinerary)");
    suite.add("样例 1", "tickets = [[\"MUC\",\"LHR\"],[\"JFK\",\"MUC\"],[\"SFO\",\"SJC\"],[\"LHR\",\"SFO\"]]", "[\"JFK\",\"MUC\",\"LHR\",\"SFO\",\"SJC\"]", []() -> std::string {
        Solution solver;
        vector<vector<string>> tickets = {{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}};
        auto lc_result = lc::timed([&] { return solver.findItinerary(tickets); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "tickets = [[\"JFK\",\"SFO\"],[\"JFK\",\"ATL\"],[\"SFO\",\"ATL\"],[\"ATL\",\"JFK\"],[\"ATL\",\"SFO\"]]", "[\"JFK\",\"ATL\",\"JFK\",\"SFO\",\"ATL\",\"SFO\"]", []() -> std::string {
        Solution solver;
        vector<vector<string>> tickets = {{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}};
        auto lc_result = lc::timed([&] { return solver.findItinerary(tickets); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
