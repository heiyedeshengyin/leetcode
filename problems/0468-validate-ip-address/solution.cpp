// ============================================================
// LeetCode 468. 验证IP地址 (Validate IP Address)
// 难度：中等    标签：字符串
// 链接：https://leetcode.cn/problems/validate-ip-address/
// ============================================================
// 用法：./lc run 468      编译并运行样例
//       ./lc bench 468    分析执行用时与内存消耗
//       ./lc show 468 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string validIPAddress(string queryIP) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("468. 验证IP地址 (Validate IP Address)");
    suite.add("样例 1", "queryIP = \"172.16.254.1\"", "\"IPv4\"", []() -> std::string {
        Solution solver;
        auto queryIP = "172.16.254.1";
        auto lc_result = lc::timed([&] { return solver.validIPAddress(queryIP); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "queryIP = \"2001:0db8:85a3:0:0:8A2E:0370:7334\"", "\"IPv6\"", []() -> std::string {
        Solution solver;
        auto queryIP = "2001:0db8:85a3:0:0:8A2E:0370:7334";
        auto lc_result = lc::timed([&] { return solver.validIPAddress(queryIP); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "queryIP = \"256.256.256.256\"", "\"Neither\"", []() -> std::string {
        Solution solver;
        auto queryIP = "256.256.256.256";
        auto lc_result = lc::timed([&] { return solver.validIPAddress(queryIP); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
