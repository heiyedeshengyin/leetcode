// ============================================================
// LeetCode 425. 单词方块 (Word Squares)
// 难度：困难    标签：字典树、数组、字符串、回溯
// 链接：https://leetcode.cn/problems/word-squares/
// ============================================================
// 用法：./lc run 425      编译并运行样例
//       ./lc bench 425    分析执行用时与内存消耗
//       ./lc show 425 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<string>> wordSquares(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("425. 单词方块 (Word Squares)");
    suite.add_manual("样例 1", "[\"area\",\"lead\",\"wall\",\"lady\",\"ball\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"area", "lead", "wall", "lady", "ball"};
        auto lc_result = lc::timed([&] { return solver.wordSquares(words); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"abat\",\"baba\",\"atan\",\"atal\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"abat", "baba", "atan", "atal"};
        auto lc_result = lc::timed([&] { return solver.wordSquares(words); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
