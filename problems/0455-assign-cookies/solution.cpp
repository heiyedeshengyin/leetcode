// ============================================================
// LeetCode 455. 分发饼干 (Assign Cookies)
// 难度：简单    标签：贪心、数组、双指针、排序、快速排序
// 链接：https://leetcode.cn/problems/assign-cookies/
// ============================================================
// 用法：./lc run 455      编译并运行样例
//       ./lc bench 455    分析执行用时与内存消耗
//       ./lc show 455 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("455. 分发饼干 (Assign Cookies)");
    suite.add("样例 1", "g = [1,2,3], s = [1,1]", "1", []() -> std::string {
        Solution solver;
        vector<int> g = {1, 2, 3};
        vector<int> s = {1, 1};
        auto lc_result = lc::timed([&] { return solver.findContentChildren(g, s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "g = [1,2], s = [1,2,3]", "2", []() -> std::string {
        Solution solver;
        vector<int> g = {1, 2};
        vector<int> s = {1, 2, 3};
        auto lc_result = lc::timed([&] { return solver.findContentChildren(g, s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
