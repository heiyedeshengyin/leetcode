// ============================================================
// LeetCode 205. 同构字符串 (Isomorphic Strings)
// 难度：简单    标签：哈希表、字符串
// 链接：https://leetcode.cn/problems/isomorphic-strings/
// ============================================================
// 用法：./lc run 205      编译并运行样例
//       ./lc bench 205    分析执行用时与内存消耗
//       ./lc show 205 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isIsomorphic(string s, string t) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("205. 同构字符串 (Isomorphic Strings)");
    suite.add("样例 1", "s = \"egg\", t = \"add\"", "true", []() -> std::string {
        Solution solver;
        auto s = "egg";
        auto t = "add";
        auto lc_result = lc::timed([&] { return solver.isIsomorphic(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"f11\", t = \"b23\"", "false", []() -> std::string {
        Solution solver;
        auto s = "f11";
        auto t = "b23";
        auto lc_result = lc::timed([&] { return solver.isIsomorphic(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"paper\", t = \"title\"", "true", []() -> std::string {
        Solution solver;
        auto s = "paper";
        auto t = "title";
        auto lc_result = lc::timed([&] { return solver.isIsomorphic(s, t); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
