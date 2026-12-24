// ============================================================
// LeetCode 278. 第一个错误的版本 (First Bad Version)
// 难度：简单    标签：二分查找、交互
// 链接：https://leetcode.cn/problems/first-bad-version/
// ============================================================
// 用法：./lc run 278      编译并运行样例
//       ./lc bench 278    分析执行用时与内存消耗
//       ./lc show 278 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 isBadVersion API；每个样例会设置对应的 bad 值。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

namespace lc_api {
inline int bad_version = 1;
}
inline bool isBadVersion(int version) { return version >= lc_api::bad_version; }


class Solution {
public:
    int firstBadVersion(int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("278. 第一个错误的版本 (First Bad Version)");
    suite.add("样例 1", "n = 5, bad = 4", "4", []() -> std::string {
        int lc_n = 5;
        lc_api::bad_version = 4;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.firstBadVersion(lc_n); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "n = 1, bad = 1", "1", []() -> std::string {
        int lc_n = 1;
        lc_api::bad_version = 1;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.firstBadVersion(lc_n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
