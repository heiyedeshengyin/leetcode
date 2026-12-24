// ============================================================
// LeetCode 291. 单词规律 II (Word Pattern II)
// 难度：中等    标签：哈希表、字符串、回溯
// 链接：https://leetcode.cn/problems/word-pattern-ii/
// ============================================================
// 用法：./lc run 291      编译并运行样例
//       ./lc bench 291    分析执行用时与内存消耗
//       ./lc show 291 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool wordPatternMatch(string pattern, string s) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("291. 单词规律 II (Word Pattern II)");
    suite.add_manual("样例 1", "\"abab\"\n\"redblueredblue\"", []() -> std::string {
        Solution solver;
        auto pattern = "abab";
        auto s = "redblueredblue";
        auto lc_result = lc::timed([&] { return solver.wordPatternMatch(pattern, s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"aaaa\"\n\"asdasdasdasd\"", []() -> std::string {
        Solution solver;
        auto pattern = "aaaa";
        auto s = "asdasdasdasd";
        auto lc_result = lc::timed([&] { return solver.wordPatternMatch(pattern, s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "\"aabb\"\n\"xyzabcxzyabc\"", []() -> std::string {
        Solution solver;
        auto pattern = "aabb";
        auto s = "xyzabcxzyabc";
        auto lc_result = lc::timed([&] { return solver.wordPatternMatch(pattern, s); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
