// ============================================================
// LeetCode 253. 会议室 II (Meeting Rooms II)
// 难度：中等    标签：贪心、数组、双指针、前缀和、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/meeting-rooms-ii/
// ============================================================
// 用法：./lc run 253      编译并运行样例
//       ./lc bench 253    分析执行用时与内存消耗
//       ./lc show 253 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("253. 会议室 II (Meeting Rooms II)");
    suite.add_manual("样例 1", "[[0,30],[5,10],[15,20]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{0, 30}, {5, 10}, {15, 20}};
        auto lc_result = lc::timed([&] { return solver.minMeetingRooms(intervals); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[[7,10],[2,4]]", []() -> std::string {
        Solution solver;
        vector<vector<int>> intervals = {{7, 10}, {2, 4}};
        auto lc_result = lc::timed([&] { return solver.minMeetingRooms(intervals); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
