// ============================================================
// LeetCode 49. 字母异位词分组 (Group Anagrams)
// 难度：中等    标签：数组、哈希表、字符串、排序
// 链接：https://leetcode.cn/problems/group-anagrams/
// ============================================================
// 用法：./lc run 49      编译并运行样例
//       ./lc bench 49    分析执行用时与内存消耗
//       ./lc show 49 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果的内外层顺序均不敏感，本地会按深层多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("49. 字母异位词分组 (Group Anagrams)");
    suite.add("样例 1", "strs = [\"eat\", \"tea\", \"tan\", \"ate\", \"nat\", \"bat\"]", "[[\"bat\"],[\"nat\",\"tan\"],[\"ate\",\"eat\",\"tea\"]]", []() -> std::string {
        Solution solver;
        vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
        auto lc_result = lc::timed([&] { return solver.groupAnagrams(strs); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 2", "strs = [\"\"]", "[[\"\"]]", []() -> std::string {
        Solution solver;
        vector<string> strs = {""};
        auto lc_result = lc::timed([&] { return solver.groupAnagrams(strs); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    suite.add("样例 3", "strs = [\"a\"]", "[[\"a\"]]", []() -> std::string {
        Solution solver;
        vector<string> strs = {"a"};
        auto lc_result = lc::timed([&] { return solver.groupAnagrams(strs); });
        return lc::to_json(lc_result);
    }, lc::Compare::UnorderedDeep);
    return suite.run(argc, argv);
}
