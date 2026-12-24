// ============================================================
// LeetCode 411. 最短独占单词缩写 (Minimum Unique Word Abbreviation)
// 难度：困难    标签：位运算、数组、字符串、回溯
// 链接：https://leetcode.cn/problems/minimum-unique-word-abbreviation/
// ============================================================
// 用法：./lc run 411      编译并运行样例
//       ./lc bench 411    分析执行用时与内存消耗
//       ./lc show 411 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string minAbbreviation(string target, vector<string>& dictionary) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("411. 最短独占单词缩写 (Minimum Unique Word Abbreviation)");
    suite.add_manual("样例 1", "\"apple\"\n[\"blade\"]", []() -> std::string {
        Solution solver;
        auto target = "apple";
        vector<string> dictionary = {"blade"};
        auto lc_result = lc::timed([&] { return solver.minAbbreviation(target, dictionary); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"apple\"\n[\"blade\",\"plain\",\"amber\"]", []() -> std::string {
        Solution solver;
        auto target = "apple";
        vector<string> dictionary = {"blade", "plain", "amber"};
        auto lc_result = lc::timed([&] { return solver.minAbbreviation(target, dictionary); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
