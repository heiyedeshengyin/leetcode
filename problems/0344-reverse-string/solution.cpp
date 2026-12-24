// ============================================================
// LeetCode 344. 反转字符串 (Reverse String)
// 难度：简单    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/reverse-string/
// ============================================================
// 用法：./lc run 344      编译并运行样例
//       ./lc bench 344    分析执行用时与内存消耗
//       ./lc show 344 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void reverseString(vector<char>& s) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("344. 反转字符串 (Reverse String)");
    suite.add("样例 1", "s = [\"h\",\"e\",\"l\",\"l\",\"o\"]", "[\"o\",\"l\",\"l\",\"e\",\"h\"]", []() -> std::string {
        Solution solver;
        vector<char> s = {'h', 'e', 'l', 'l', 'o'};
        lc::timed([&] { solver.reverseString(s); });
        return lc::to_json(s);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = [\"H\",\"a\",\"n\",\"n\",\"a\",\"h\"]", "[\"h\",\"a\",\"n\",\"n\",\"a\",\"H\"]", []() -> std::string {
        Solution solver;
        vector<char> s = {'H', 'a', 'n', 'n', 'a', 'h'};
        lc::timed([&] { solver.reverseString(s); });
        return lc::to_json(s);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
