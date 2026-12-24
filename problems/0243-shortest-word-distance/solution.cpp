// ============================================================
// LeetCode 243. 最短单词距离 (Shortest Word Distance)
// 难度：简单    标签：数组、字符串
// 链接：https://leetcode.cn/problems/shortest-word-distance/
// ============================================================
// 用法：./lc run 243      编译并运行样例
//       ./lc bench 243    分析执行用时与内存消耗
//       ./lc show 243 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int shortestDistance(vector<string>& wordsDict, string word1, string word2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("243. 最短单词距离 (Shortest Word Distance)");
    suite.add_manual("样例 1", "[\"practice\", \"makes\", \"perfect\", \"coding\", \"makes\"]\n\"coding\"\n\"practice\"", []() -> std::string {
        Solution solver;
        vector<string> wordsDict = {"practice", "makes", "perfect", "coding", "makes"};
        auto word1 = "coding";
        auto word2 = "practice";
        auto lc_result = lc::timed([&] { return solver.shortestDistance(wordsDict, word1, word2); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"practice\", \"makes\", \"perfect\", \"coding\", \"makes\"]\n\"makes\"\n\"coding\"", []() -> std::string {
        Solution solver;
        vector<string> wordsDict = {"practice", "makes", "perfect", "coding", "makes"};
        auto word1 = "makes";
        auto word2 = "coding";
        auto lc_result = lc::timed([&] { return solver.shortestDistance(wordsDict, word1, word2); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
