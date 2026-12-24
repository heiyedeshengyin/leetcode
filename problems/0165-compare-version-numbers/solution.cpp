// ============================================================
// LeetCode 165. 比较版本号 (Compare Version Numbers)
// 难度：中等    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/compare-version-numbers/
// ============================================================
// 用法：./lc run 165      编译并运行样例
//       ./lc bench 165    分析执行用时与内存消耗
//       ./lc show 165 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int compareVersion(string version1, string version2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("165. 比较版本号 (Compare Version Numbers)");
    suite.add("样例 1", "version1 = \"1.2\", version2 = \"1.10\"", "-1", []() -> std::string {
        Solution solver;
        auto version1 = "1.2";
        auto version2 = "1.10";
        auto lc_result = lc::timed([&] { return solver.compareVersion(version1, version2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "version1 = \"1.01\", version2 = \"1.001\"", "0", []() -> std::string {
        Solution solver;
        auto version1 = "1.01";
        auto version2 = "1.001";
        auto lc_result = lc::timed([&] { return solver.compareVersion(version1, version2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "version1 = \"1.0\", version2 = \"1.0.0.0\"", "0", []() -> std::string {
        Solution solver;
        auto version1 = "1.0";
        auto version2 = "1.0.0.0";
        auto lc_result = lc::timed([&] { return solver.compareVersion(version1, version2); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
