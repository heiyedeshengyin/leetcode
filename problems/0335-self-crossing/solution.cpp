// ============================================================
// LeetCode 335. 路径交叉 (Self Crossing)
// 难度：困难    标签：几何、数组、数学
// 链接：https://leetcode.cn/problems/self-crossing/
// ============================================================
// 用法：./lc run 335      编译并运行样例
//       ./lc bench 335    分析执行用时与内存消耗
//       ./lc show 335 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isSelfCrossing(vector<int>& distance) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("335. 路径交叉 (Self Crossing)");
    suite.add("样例 1", "distance = [2,1,1,2]", "true", []() -> std::string {
        Solution solver;
        vector<int> distance = {2, 1, 1, 2};
        auto lc_result = lc::timed([&] { return solver.isSelfCrossing(distance); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "distance = [1,2,3,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> distance = {1, 2, 3, 4};
        auto lc_result = lc::timed([&] { return solver.isSelfCrossing(distance); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "distance = [1,1,1,2,1]", "true", []() -> std::string {
        Solution solver;
        vector<int> distance = {1, 1, 1, 2, 1};
        auto lc_result = lc::timed([&] { return solver.isSelfCrossing(distance); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
