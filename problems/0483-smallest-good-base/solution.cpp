// ============================================================
// LeetCode 483. 最小好进制 (Smallest Good Base)
// 难度：困难    标签：数学、二分查找
// 链接：https://leetcode.cn/problems/smallest-good-base/
// ============================================================
// 用法：./lc run 483      编译并运行样例
//       ./lc bench 483    分析执行用时与内存消耗
//       ./lc show 483 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string smallestGoodBase(string n) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("483. 最小好进制 (Smallest Good Base)");
    suite.add("样例 1", "n = \"13\"", "\"3\"", []() -> std::string {
        Solution solver;
        auto n = "13";
        auto lc_result = lc::timed([&] { return solver.smallestGoodBase(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = \"4681\"", "\"8\"", []() -> std::string {
        Solution solver;
        auto n = "4681";
        auto lc_result = lc::timed([&] { return solver.smallestGoodBase(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = \"1000000000000000000\"", "\"999999999999999999\"", []() -> std::string {
        Solution solver;
        auto n = "1000000000000000000";
        auto lc_result = lc::timed([&] { return solver.smallestGoodBase(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
