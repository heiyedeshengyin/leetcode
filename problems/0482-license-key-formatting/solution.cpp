// ============================================================
// LeetCode 482. 密钥格式化 (License Key Formatting)
// 难度：简单    标签：字符串
// 链接：https://leetcode.cn/problems/license-key-formatting/
// ============================================================
// 用法：./lc run 482      编译并运行样例
//       ./lc bench 482    分析执行用时与内存消耗
//       ./lc show 482 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string licenseKeyFormatting(string s, int k) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("482. 密钥格式化 (License Key Formatting)");
    suite.add("样例 1", "S = \"5F3Z-2e-9-w\", k = 4", "\"5F3Z-2E9W\"", []() -> std::string {
        Solution solver;
        auto s = "5F3Z-2e-9-w";
        auto k = 4;
        auto lc_result = lc::timed([&] { return solver.licenseKeyFormatting(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "S = \"2-5g-3-J\", k = 2", "\"2-5G-3J\"", []() -> std::string {
        Solution solver;
        auto s = "2-5g-3-J";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.licenseKeyFormatting(s, k); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
