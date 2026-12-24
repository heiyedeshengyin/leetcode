// ============================================================
// LeetCode 358. K 距离间隔重排字符串 (Rearrange String k Distance Apart)
// 难度：困难    标签：贪心、哈希表、字符串、计数、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/rearrange-string-k-distance-apart/
// ============================================================
// 用法：./lc run 358      编译并运行样例
//       ./lc bench 358    分析执行用时与内存消耗
//       ./lc show 358 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string rearrangeString(string s, int k) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("358. K 距离间隔重排字符串 (Rearrange String k Distance Apart)");
    suite.add_manual("样例 1", "\"aabbcc\"\n3", []() -> std::string {
        Solution solver;
        auto s = "aabbcc";
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.rearrangeString(s, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "\"aaabc\"\n3", []() -> std::string {
        Solution solver;
        auto s = "aaabc";
        auto k = 3;
        auto lc_result = lc::timed([&] { return solver.rearrangeString(s, k); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "\"aaadbbcc\"\n2", []() -> std::string {
        Solution solver;
        auto s = "aaadbbcc";
        auto k = 2;
        auto lc_result = lc::timed([&] { return solver.rearrangeString(s, k); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
