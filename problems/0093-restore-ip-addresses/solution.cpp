// ============================================================
// LeetCode 93. 复原 IP 地址 (Restore IP Addresses)
// 难度：中等    标签：字符串、回溯
// 链接：https://leetcode.cn/problems/restore-ip-addresses/
// ============================================================
// 用法：./lc run 93      编译并运行样例
//       ./lc bench 93    分析执行用时与内存消耗
//       ./lc show 93 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("93. 复原 IP 地址 (Restore IP Addresses)");
    suite.add("样例 1", "s = \"25525511135\"", "[\"255.255.11.135\",\"255.255.111.35\"]", []() -> std::string {
        Solution solver;
        auto s = "25525511135";
        auto lc_result = lc::timed([&] { return solver.restoreIpAddresses(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "s = \"0000\"", "[\"0.0.0.0\"]", []() -> std::string {
        Solution solver;
        auto s = "0000";
        auto lc_result = lc::timed([&] { return solver.restoreIpAddresses(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 3", "s = \"101023\"", "[\"1.0.10.23\",\"1.0.102.3\",\"10.1.0.23\",\"10.10.2.3\",\"101.0.2.3\"]", []() -> std::string {
        Solution solver;
        auto s = "101023";
        auto lc_result = lc::timed([&] { return solver.restoreIpAddresses(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
