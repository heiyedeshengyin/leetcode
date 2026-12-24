// ============================================================
// LeetCode 249. 移位字符串分组 (Group Shifted Strings)
// 难度：中等    标签：数组、哈希表、字符串
// 链接：https://leetcode.cn/problems/group-shifted-strings/
// ============================================================
// 用法：./lc run 249      编译并运行样例
//       ./lc bench 249    分析执行用时与内存消耗
//       ./lc show 249 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<string>> groupStrings(vector<string>& strings) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("249. 移位字符串分组 (Group Shifted Strings)");
    suite.add_manual("样例 1", "[\"abc\",\"bcd\",\"acef\",\"xyz\",\"az\",\"ba\",\"a\",\"z\"]", []() -> std::string {
        Solution solver;
        vector<string> strings = {"abc", "bcd", "acef", "xyz", "az", "ba", "a", "z"};
        auto lc_result = lc::timed([&] { return solver.groupStrings(strings); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"a\"]", []() -> std::string {
        Solution solver;
        vector<string> strings = {"a"};
        auto lc_result = lc::timed([&] { return solver.groupStrings(strings); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
