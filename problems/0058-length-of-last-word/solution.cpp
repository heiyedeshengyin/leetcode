// ============================================================
// LeetCode 58. 最后一个单词的长度 (Length of Last Word)
// 难度：简单    标签：字符串
// 链接：https://leetcode.cn/problems/length-of-last-word/
// ============================================================
// 用法：./lc run 58      编译并运行样例
//       ./lc bench 58    分析执行用时与内存消耗
//       ./lc show 58 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int lengthOfLastWord(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("58. 最后一个单词的长度 (Length of Last Word)");
    suite.add("样例 1", "s = \"Hello World\"", "5", []() -> std::string {
        Solution solver;
        auto s = "Hello World";
        auto lc_result = lc::timed([&] { return solver.lengthOfLastWord(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \" fly me to the moon \"", "4", []() -> std::string {
        Solution solver;
        auto s = " fly me to the moon ";
        auto lc_result = lc::timed([&] { return solver.lengthOfLastWord(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"luffy is still joyboy\"", "6", []() -> std::string {
        Solution solver;
        auto s = "luffy is still joyboy";
        auto lc_result = lc::timed([&] { return solver.lengthOfLastWord(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
