// ============================================================
// LeetCode 71. 简化路径 (Simplify Path)
// 难度：中等    标签：栈、字符串
// 链接：https://leetcode.cn/problems/simplify-path/
// ============================================================
// 用法：./lc run 71      编译并运行样例
//       ./lc bench 71    分析执行用时与内存消耗
//       ./lc show 71 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string simplifyPath(string path) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("71. 简化路径 (Simplify Path)");
    suite.add("样例 1", "path = \"/home/\"", "\"/home\"", []() -> std::string {
        Solution solver;
        auto path = "/home/";
        auto lc_result = lc::timed([&] { return solver.simplifyPath(path); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "path = \"/home//foo/\"", "\"/home/foo\"", []() -> std::string {
        Solution solver;
        auto path = "/home//foo/";
        auto lc_result = lc::timed([&] { return solver.simplifyPath(path); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "path = \"/home/user/Documents/../Pictures\"", "\"/home/user/Pictures\"", []() -> std::string {
        Solution solver;
        auto path = "/home/user/Documents/../Pictures";
        auto lc_result = lc::timed([&] { return solver.simplifyPath(path); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 4", "path = \"/../\"", "\"/\"", []() -> std::string {
        Solution solver;
        auto path = "/../";
        auto lc_result = lc::timed([&] { return solver.simplifyPath(path); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 5", "path = \"/.../a/../b/c/../d/./\"", "\"/.../b/d\"", []() -> std::string {
        Solution solver;
        auto path = "/.../a/../b/c/../d/./";
        auto lc_result = lc::timed([&] { return solver.simplifyPath(path); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
