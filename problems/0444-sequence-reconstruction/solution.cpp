// ============================================================
// LeetCode 444. 序列重建 (Sequence Reconstruction)
// 难度：中等    标签：图、拓扑排序、数组、有向无环图
// 链接：https://leetcode.cn/problems/sequence-reconstruction/
// ============================================================
// 用法：./lc run 444      编译并运行样例
//       ./lc bench 444    分析执行用时与内存消耗
//       ./lc show 444 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("444. 序列重建 (Sequence Reconstruction)");
    suite.add_manual("样例 1", "[1,2,3]\n[[1,2],[1,3]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        vector<vector<int>> sequences = {{1, 2}, {1, 3}};
        auto lc_result = lc::timed([&] { return solver.sequenceReconstruction(nums, sequences); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[1,2,3]\n[[1,2]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        vector<vector<int>> sequences = {{1, 2}};
        auto lc_result = lc::timed([&] { return solver.sequenceReconstruction(nums, sequences); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[1,2,3]\n[[1,2],[1,3],[2,3]]", []() -> std::string {
        Solution solver;
        vector<int> nums = {1, 2, 3};
        vector<vector<int>> sequences = {{1, 2}, {1, 3}, {2, 3}};
        auto lc_result = lc::timed([&] { return solver.sequenceReconstruction(nums, sequences); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
