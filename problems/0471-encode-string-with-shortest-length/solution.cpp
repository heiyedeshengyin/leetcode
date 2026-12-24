// ============================================================
// LeetCode 471. 编码最短长度的字符串 (Encode String with Shortest Length)
// 难度：困难    标签：字符串、动态规划
// 链接：https://leetcode.cn/problems/encode-string-with-shortest-length/
// ============================================================
// 用法：./lc run 471      编译并运行样例
//       ./lc bench 471    分析执行用时与内存消耗
//       ./lc show 471 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string encode(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("471. 编码最短长度的字符串 (Encode String with Shortest Length)");
    suite.add_manual("样例 1", "\"aaa\"", []() -> std::string {
        Solution solver;
        auto s = "aaa";
        auto lc_result = lc::timed([&] { return solver.encode(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"aaaaa\"", []() -> std::string {
        Solution solver;
        auto s = "aaaaa";
        auto lc_result = lc::timed([&] { return solver.encode(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "\"aaaaaaaaaa\"", []() -> std::string {
        Solution solver;
        auto s = "aaaaaaaaaa";
        auto lc_result = lc::timed([&] { return solver.encode(s); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
