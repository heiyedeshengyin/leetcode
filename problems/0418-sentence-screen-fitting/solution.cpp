// ============================================================
// LeetCode 418. 屏幕可显示句子的数量 (Sentence Screen Fitting)
// 难度：中等    标签：数组、字符串、动态规划
// 链接：https://leetcode.cn/problems/sentence-screen-fitting/
// ============================================================
// 用法：./lc run 418      编译并运行样例
//       ./lc bench 418    分析执行用时与内存消耗
//       ./lc show 418 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int wordsTyping(vector<string>& sentence, int rows, int cols) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("418. 屏幕可显示句子的数量 (Sentence Screen Fitting)");
    suite.add_manual("样例 1", "[\"hello\",\"world\"]\n2\n8", []() -> std::string {
        Solution solver;
        vector<string> sentence = {"hello", "world"};
        auto rows = 2;
        auto cols = 8;
        auto lc_result = lc::timed([&] { return solver.wordsTyping(sentence, rows, cols); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"a\", \"bcd\", \"e\"]\n3\n6", []() -> std::string {
        Solution solver;
        vector<string> sentence = {"a", "bcd", "e"};
        auto rows = 3;
        auto cols = 6;
        auto lc_result = lc::timed([&] { return solver.wordsTyping(sentence, rows, cols); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[\"i\",\"had\",\"apple\",\"pie\"]\n4\n5", []() -> std::string {
        Solution solver;
        vector<string> sentence = {"i", "had", "apple", "pie"};
        auto rows = 4;
        auto cols = 5;
        auto lc_result = lc::timed([&] { return solver.wordsTyping(sentence, rows, cols); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
