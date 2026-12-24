// ============================================================
// LeetCode 186. 反转字符串中的单词 II (Reverse Words in a String II)
// 难度：中等    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/reverse-words-in-a-string-ii/
// ============================================================
// 用法：./lc run 186      编译并运行样例
//       ./lc bench 186    分析执行用时与内存消耗
//       ./lc show 186 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    void reverseWords(vector<char>& s) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("186. 反转字符串中的单词 II (Reverse Words in a String II)");
    suite.add_manual("样例 1", "[\"t\",\"h\",\"e\",\" \",\"s\",\"k\",\"y\",\" \",\"i\",\"s\",\" \",\"b\",\"l\",\"u\",\"e\"]", []() -> std::string {
        Solution solver;
        vector<char> s = {'t', 'h', 'e', ' ', 's', 'k', 'y', ' ', 'i', 's', ' ', 'b', 'l', 'u', 'e'};
        lc::timed([&] { solver.reverseWords(s); });
        return lc::to_json(s);
    });
    suite.add_manual("样例 2", "[\"a\"]", []() -> std::string {
        Solution solver;
        vector<char> s = {'a'};
        lc::timed([&] { solver.reverseWords(s); });
        return lc::to_json(s);
    });
    return suite.run(argc, argv);
}
