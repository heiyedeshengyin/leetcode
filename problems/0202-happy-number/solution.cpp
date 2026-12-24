// ============================================================
// LeetCode 202. 快乐数 (Happy Number)
// 难度：简单    标签：哈希表、数学、双指针、Floyd 判圈算法
// 链接：https://leetcode.cn/problems/happy-number/
// ============================================================
// 用法：./lc run 202      编译并运行样例
//       ./lc bench 202    分析执行用时与内存消耗
//       ./lc show 202 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool isHappy(int n) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("202. 快乐数 (Happy Number)");
    suite.add("样例 1", "n = 19", "true", []() -> std::string {
        Solution solver;
        auto n = 19;
        auto lc_result = lc::timed([&] { return solver.isHappy(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 2", "false", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.isHappy(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
