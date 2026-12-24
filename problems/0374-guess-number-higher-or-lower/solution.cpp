// ============================================================
// LeetCode 374. 猜数字大小 (Guess Number Higher or Lower)
// 难度：简单    标签：二分查找、交互
// 链接：https://leetcode.cn/problems/guess-number-higher-or-lower/
// ============================================================
// 用法：./lc run 374      编译并运行样例
//       ./lc bench 374    分析执行用时与内存消耗
//       ./lc show 374 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 guess API；每个样例会设置对应的 pick 值。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

namespace lc_api {
inline int picked = 1;
}
inline int guess(int num) {
    if (num > lc_api::picked) return -1;
    if (num < lc_api::picked) return 1;
    return 0;
}


class Solution {
public:
    int guessNumber(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("374. 猜数字大小 (Guess Number Higher or Lower)");
    suite.add("样例 1", "n = 10, pick = 6", "6", []() -> std::string {
        int lc_n = 10;
        lc_api::picked = 6;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.guessNumber(lc_n); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "n = 1, pick = 1", "1", []() -> std::string {
        int lc_n = 1;
        lc_api::picked = 1;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.guessNumber(lc_n); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 3", "n = 2, pick = 1", "1", []() -> std::string {
        int lc_n = 2;
        lc_api::picked = 1;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.guessNumber(lc_n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
