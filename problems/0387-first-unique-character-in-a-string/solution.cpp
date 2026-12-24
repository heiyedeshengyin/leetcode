// ============================================================
// LeetCode 387. 字符串中的第一个唯一字符 (First Unique Character in a String)
// 难度：简单    标签：队列、哈希表、字符串、计数
// 链接：https://leetcode.cn/problems/first-unique-character-in-a-string/
// ============================================================
// 用法：./lc run 387      编译并运行样例
//       ./lc bench 387    分析执行用时与内存消耗
//       ./lc show 387 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int firstUniqChar(string s) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("387. 字符串中的第一个唯一字符 (First Unique Character in a String)");
    suite.add("样例 1", "s = \"leetcode\"", "0", []() -> std::string {
        Solution solver;
        auto s = "leetcode";
        auto lc_result = lc::timed([&] { return solver.firstUniqChar(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "s = \"loveleetcode\"", "2", []() -> std::string {
        Solution solver;
        auto s = "loveleetcode";
        auto lc_result = lc::timed([&] { return solver.firstUniqChar(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "s = \"aabb\"", "-1", []() -> std::string {
        Solution solver;
        auto s = "aabb";
        auto lc_result = lc::timed([&] { return solver.firstUniqChar(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
