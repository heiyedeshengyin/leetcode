// ============================================================
// LeetCode 434. 字符串中的单词数 (Number of Segments in a String)
// 难度：简单    标签：字符串
// 链接：https://leetcode.cn/problems/number-of-segments-in-a-string/
// ============================================================
// 用法：./lc run 434      编译并运行样例
//       ./lc bench 434    分析执行用时与内存消耗
//       ./lc show 434 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int countSegments(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("434. 字符串中的单词数 (Number of Segments in a String)");
    suite.add("样例 1", "s = \"Hello, my name is John\"", "5", []() -> std::string {
        Solution solver;
        auto s = "Hello, my name is John";
        auto lc_result = lc::timed([&] { return solver.countSegments(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"Hello\"", "1", []() -> std::string {
        Solution solver;
        auto s = "Hello";
        auto lc_result = lc::timed([&] { return solver.countSegments(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
