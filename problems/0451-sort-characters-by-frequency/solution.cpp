// ============================================================
// LeetCode 451. 根据字符出现频率排序 (Sort Characters By Frequency)
// 难度：中等    标签：哈希表、字符串、桶排序、计数、排序、堆（优先队列）
// 链接：https://leetcode.cn/problems/sort-characters-by-frequency/
// ============================================================
// 用法：./lc run 451      编译并运行样例
//       ./lc bench 451    分析执行用时与内存消耗
//       ./lc show 451 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string frequencySort(string s) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("451. 根据字符出现频率排序 (Sort Characters By Frequency)");
    suite.add_manual("样例 1", "s = \"tree\"", []() -> std::string {
        Solution solver;
        auto s = "tree";
        auto lc_result = lc::timed([&] { return solver.frequencySort(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "s = \"cccaaa\"", []() -> std::string {
        Solution solver;
        auto s = "cccaaa";
        auto lc_result = lc::timed([&] { return solver.frequencySort(s); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "s = \"Aabb\"", []() -> std::string {
        Solution solver;
        auto s = "Aabb";
        auto lc_result = lc::timed([&] { return solver.frequencySort(s); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
