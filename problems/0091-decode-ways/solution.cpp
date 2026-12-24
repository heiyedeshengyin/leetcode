// ============================================================
// LeetCode 91. 解码方法 (Decode Ways)
// 难度：中等    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/decode-ways/
// ============================================================
// 用法：./lc run 91      编译并运行样例
//       ./lc bench 91    分析执行用时与内存消耗
//       ./lc show 91 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int numDecodings(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("91. 解码方法 (Decode Ways)");
    suite.add("样例 1", "s = \"12\"", "2", []() -> std::string {
        Solution solver;
        auto s = "12";
        auto lc_result = lc::timed([&] { return solver.numDecodings(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"226\"", "3", []() -> std::string {
        Solution solver;
        auto s = "226";
        auto lc_result = lc::timed([&] { return solver.numDecodings(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"06\"", "0", []() -> std::string {
        Solution solver;
        auto s = "06";
        auto lc_result = lc::timed([&] { return solver.numDecodings(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
