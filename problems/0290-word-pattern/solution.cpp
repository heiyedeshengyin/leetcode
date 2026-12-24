// ============================================================
// LeetCode 290. 单词规律 (Word Pattern)
// 难度：简单    标签：哈希表、字符串
// 链接：https://leetcode.cn/problems/word-pattern/
// ============================================================
// 用法：./lc run 290      编译并运行样例
//       ./lc bench 290    分析执行用时与内存消耗
//       ./lc show 290 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("290. 单词规律 (Word Pattern)");
    suite.add("样例 1", "pattern = \"abba\", s = \"dog cat cat dog\"", "true", []() -> std::string {
        Solution solver;
        auto pattern = "abba";
        auto s = "dog cat cat dog";
        auto lc_result = lc::timed([&] { return solver.wordPattern(pattern, s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "pattern = \"abba\", s = \"dog cat cat fish\"", "false", []() -> std::string {
        Solution solver;
        auto pattern = "abba";
        auto s = "dog cat cat fish";
        auto lc_result = lc::timed([&] { return solver.wordPattern(pattern, s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "pattern = \"aaaa\", s = \"dog cat cat dog\"", "false", []() -> std::string {
        Solution solver;
        auto pattern = "aaaa";
        auto s = "dog cat cat dog";
        auto lc_result = lc::timed([&] { return solver.wordPattern(pattern, s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
