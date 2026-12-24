// ============================================================
// LeetCode 388. 文件的最长绝对路径 (Longest Absolute File Path)
// 难度：中等    标签：栈、深度优先搜索、字符串
// 链接：https://leetcode.cn/problems/longest-absolute-file-path/
// ============================================================
// 用法：./lc run 388      编译并运行样例
//       ./lc bench 388    分析执行用时与内存消耗
//       ./lc show 388 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int lengthLongestPath(string input) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("388. 文件的最长绝对路径 (Longest Absolute File Path)");
    suite.add("样例 1", "input = \"dir\\n\\tsubdir1\\n\\tsubdir2\\n\\t\\tfile.ext\"", "20", []() -> std::string {
        Solution solver;
        auto input = "dir\n\tsubdir1\n\tsubdir2\n\t\tfile.ext";
        auto lc_result = lc::timed([&] { return solver.lengthLongestPath(input); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "input = \"dir\\n\\tsubdir1\\n\\t\\tfile1.ext\\n\\t\\tsubsubdir1\\n\\tsubdir2\\n\\t\\tsubsubdir2\\n\\t\\t\\tfile2.ext\"", "32", []() -> std::string {
        Solution solver;
        auto input = "dir\n\tsubdir1\n\t\tfile1.ext\n\t\tsubsubdir1\n\tsubdir2\n\t\tsubsubdir2\n\t\t\tfile2.ext";
        auto lc_result = lc::timed([&] { return solver.lengthLongestPath(input); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "input = \"a\"", "0", []() -> std::string {
        Solution solver;
        auto input = "a";
        auto lc_result = lc::timed([&] { return solver.lengthLongestPath(input); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
