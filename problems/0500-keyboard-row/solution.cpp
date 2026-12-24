// ============================================================
// LeetCode 500. 键盘行 (Keyboard Row)
// 难度：简单    标签：数组、哈希表、字符串
// 链接：https://leetcode.cn/problems/keyboard-row/
// ============================================================
// 用法：./lc run 500      编译并运行样例
//       ./lc bench 500    分析执行用时与内存消耗
//       ./lc show 500 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> findWords(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("500. 键盘行 (Keyboard Row)");
    suite.add("样例 1", "words = [\"Hello\",\"Alaska\",\"Dad\",\"Peace\"]", "[\"Alaska\",\"Dad\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"Hello", "Alaska", "Dad", "Peace"};
        auto lc_result = lc::timed([&] { return solver.findWords(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "words = [\"omk\"]", "[]", []() -> std::string {
        Solution solver;
        vector<string> words = {"omk"};
        auto lc_result = lc::timed([&] { return solver.findWords(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "words = [\"adsdf\",\"sfd\"]", "[\"adsdf\",\"sfd\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"adsdf", "sfd"};
        auto lc_result = lc::timed([&] { return solver.findWords(words); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
