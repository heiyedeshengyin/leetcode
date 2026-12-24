// ============================================================
// LeetCode 386. 字典序排数 (Lexicographical Numbers)
// 难度：中等    标签：深度优先搜索、字典树
// 链接：https://leetcode.cn/problems/lexicographical-numbers/
// ============================================================
// 用法：./lc run 386      编译并运行样例
//       ./lc bench 386    分析执行用时与内存消耗
//       ./lc show 386 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> lexicalOrder(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("386. 字典序排数 (Lexicographical Numbers)");
    suite.add("样例 1", "n = 13", "[1,10,11,12,13,2,3,4,5,6,7,8,9]", []() -> std::string {
        Solution solver;
        auto n = 13;
        auto lc_result = lc::timed([&] { return solver.lexicalOrder(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 2", "[1,2]", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.lexicalOrder(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
