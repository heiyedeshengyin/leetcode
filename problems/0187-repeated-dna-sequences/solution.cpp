// ============================================================
// LeetCode 187. 重复的DNA序列 (Repeated DNA Sequences)
// 难度：中等    标签：位运算、哈希表、字符串、滑动窗口、哈希函数、滚动哈希、Boyer–Moore 算法、扩展 KMP
// 链接：https://leetcode.cn/problems/repeated-dna-sequences/
// ============================================================
// 用法：./lc run 187      编译并运行样例
//       ./lc bench 187    分析执行用时与内存消耗
//       ./lc show 187 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("187. 重复的DNA序列 (Repeated DNA Sequences)");
    suite.add("样例 1", "s = \"AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT\"", "[\"AAAAACCCCC\",\"CCCCCAAAAA\"]", []() -> std::string {
        Solution solver;
        auto s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT";
        auto lc_result = lc::timed([&] { return solver.findRepeatedDnaSequences(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "s = \"AAAAAAAAAAAAA\"", "[\"AAAAAAAAAA\"]", []() -> std::string {
        Solution solver;
        auto s = "AAAAAAAAAAAAA";
        auto lc_result = lc::timed([&] { return solver.findRepeatedDnaSequences(s); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
