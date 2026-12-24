// ============================================================
// LeetCode 274. H 指数 (H-Index)
// 难度：中等    标签：数组、计数排序、排序
// 链接：https://leetcode.cn/problems/h-index/
// ============================================================
// 用法：./lc run 274      编译并运行样例
//       ./lc bench 274    分析执行用时与内存消耗
//       ./lc show 274 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int hIndex(vector<int>& citations) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("274. H 指数 (H-Index)");
    suite.add("样例 1", "citations = [3,0,6,1,5]", "3", []() -> std::string {
        Solution solver;
        vector<int> citations = {3, 0, 6, 1, 5};
        auto lc_result = lc::timed([&] { return solver.hIndex(citations); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "citations = [1,3,1]", "1", []() -> std::string {
        Solution solver;
        vector<int> citations = {1, 3, 1};
        auto lc_result = lc::timed([&] { return solver.hIndex(citations); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
