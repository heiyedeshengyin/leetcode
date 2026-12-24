// ============================================================
// LeetCode 306. 累加数 (Additive Number)
// 难度：中等    标签：字符串、回溯
// 链接：https://leetcode.cn/problems/additive-number/
// ============================================================
// 用法：./lc run 306      编译并运行样例
//       ./lc bench 306    分析执行用时与内存消耗
//       ./lc show 306 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isAdditiveNumber(string num) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("306. 累加数 (Additive Number)");
    suite.add("样例 1", "\"112358\"", "true", []() -> std::string {
        Solution solver;
        auto num = "112358";
        auto lc_result = lc::timed([&] { return solver.isAdditiveNumber(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "\"199100199\"", "true", []() -> std::string {
        Solution solver;
        auto num = "199100199";
        auto lc_result = lc::timed([&] { return solver.isAdditiveNumber(num); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
