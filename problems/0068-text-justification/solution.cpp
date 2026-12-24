// ============================================================
// LeetCode 68. 文本左右对齐 (Text Justification)
// 难度：困难    标签：数组、字符串、模拟
// 链接：https://leetcode.cn/problems/text-justification/
// ============================================================
// 用法：./lc run 68      编译并运行样例
//       ./lc bench 68    分析执行用时与内存消耗
//       ./lc show 68 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：题面中的连续空格在 HTML 抽取时会被压缩，因此本地期望输出由输入按题目规则重新计算。
// 比较结果时会保留每行空格数，能正确验证左右对齐与末行左对齐。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("68. 文本左右对齐 (Text Justification)");
    suite.add("样例 1", "words = [\"This\", \"is\", \"an\", \"example\", \"of\", \"text\", \"justification.\"], maxWidth = 16", "[\"This    is    an\",\"example  of text\",\"justification.  \"]", []() -> std::string {
        vector<string> words = {"This", "is", "an", "example", "of", "text", "justification."};
        int maxWidth = 16;
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.fullJustify(words, maxWidth); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "words = [\"What\",\"must\",\"be\",\"acknowledgment\",\"shall\",\"be\"], maxWidth = 16", "[\"What   must   be\",\"acknowledgment  \",\"shall be        \"]", []() -> std::string {
        vector<string> words = {"What", "must", "be", "acknowledgment", "shall", "be"};
        int maxWidth = 16;
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.fullJustify(words, maxWidth); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 3", "words = [\"Science\",\"is\",\"what\",\"we\",\"understand\",\"well\",\"enough\",\"to\",\"explain\",\"to\",\"a\",\"computer.\",\"Art\",\"is\",\"everything\",\"else\",\"we\",\"do\"]，maxWidth = 20", "[\"Science  is  what we\",\"understand      well\",\"enough to explain to\",\"a  computer.  Art is\",\"everything  else  we\",\"do                  \"]", []() -> std::string {
        vector<string> words = {"Science", "is", "what", "we", "understand", "well", "enough", "to", "explain", "to", "a", "computer.", "Art", "is", "everything", "else", "we", "do"};
        int maxWidth = 20;
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.fullJustify(words, maxWidth); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
