// ============================================================
// LeetCode 14. 最长公共前缀 (Longest Common Prefix)
// 难度：简单    标签：字典树、数组、字符串
// 链接：https://leetcode.cn/problems/longest-common-prefix/
// ============================================================
// 用法：./lc run 14      编译并运行样例
//       ./lc bench 14    分析执行用时与内存消耗
//       ./lc show 14 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("14. 最长公共前缀 (Longest Common Prefix)");
    suite.add("样例 1", "strs = [\"flower\",\"flow\",\"flight\"]", "\"fl\"", []() -> std::string {
        Solution solver;
        vector<string> strs = {"flower", "flow", "flight"};
        auto lc_result = lc::timed([&] { return solver.longestCommonPrefix(strs); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "strs = [\"dog\",\"racecar\",\"car\"]", "\"\"", []() -> std::string {
        Solution solver;
        vector<string> strs = {"dog", "racecar", "car"};
        auto lc_result = lc::timed([&] { return solver.longestCommonPrefix(strs); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
