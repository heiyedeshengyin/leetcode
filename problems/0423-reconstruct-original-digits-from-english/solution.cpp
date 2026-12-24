// ============================================================
// LeetCode 423. 从英文中重建数字 (Reconstruct Original Digits from English)
// 难度：中等    标签：哈希表、数学、字符串
// 链接：https://leetcode.cn/problems/reconstruct-original-digits-from-english/
// ============================================================
// 用法：./lc run 423      编译并运行样例
//       ./lc bench 423    分析执行用时与内存消耗
//       ./lc show 423 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string originalDigits(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("423. 从英文中重建数字 (Reconstruct Original Digits from English)");
    suite.add("样例 1", "s = \"owoztneoer\"", "\"012\"", []() -> std::string {
        Solution solver;
        auto s = "owoztneoer";
        auto lc_result = lc::timed([&] { return solver.originalDigits(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"fviefuro\"", "\"45\"", []() -> std::string {
        Solution solver;
        auto s = "fviefuro";
        auto lc_result = lc::timed([&] { return solver.originalDigits(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
