// ============================================================
// LeetCode 383. 赎金信 (Ransom Note)
// 难度：简单    标签：哈希表、字符串、计数
// 链接：https://leetcode.cn/problems/ransom-note/
// ============================================================
// 用法：./lc run 383      编译并运行样例
//       ./lc bench 383    分析执行用时与内存消耗
//       ./lc show 383 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("383. 赎金信 (Ransom Note)");
    suite.add("样例 1", "ransomNote = \"a\", magazine = \"b\"", "false", []() -> std::string {
        Solution solver;
        auto ransomNote = "a";
        auto magazine = "b";
        auto lc_result = lc::timed([&] { return solver.canConstruct(ransomNote, magazine); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "ransomNote = \"aa\", magazine = \"ab\"", "false", []() -> std::string {
        Solution solver;
        auto ransomNote = "aa";
        auto magazine = "ab";
        auto lc_result = lc::timed([&] { return solver.canConstruct(ransomNote, magazine); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "ransomNote = \"aa\", magazine = \"aab\"", "true", []() -> std::string {
        Solution solver;
        auto ransomNote = "aa";
        auto magazine = "aab";
        auto lc_result = lc::timed([&] { return solver.canConstruct(ransomNote, magazine); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
