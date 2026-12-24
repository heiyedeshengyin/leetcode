// ============================================================
// LeetCode 433. 最小基因变化 (Minimum Genetic Mutation)
// 难度：中等    标签：广度优先搜索、哈希表、字符串、双向搜索
// 链接：https://leetcode.cn/problems/minimum-genetic-mutation/
// ============================================================
// 用法：./lc run 433      编译并运行样例
//       ./lc bench 433    分析执行用时与内存消耗
//       ./lc show 433 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("433. 最小基因变化 (Minimum Genetic Mutation)");
    suite.add("样例 1", "startGene = \"AACCGGTT\", endGene = \"AACCGGTA\", bank = [\"AACCGGTA\"]", "1", []() -> std::string {
        Solution solver;
        auto startGene = "AACCGGTT";
        auto endGene = "AACCGGTA";
        vector<string> bank = {"AACCGGTA"};
        auto lc_result = lc::timed([&] { return solver.minMutation(startGene, endGene, bank); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "startGene = \"AACCGGTT\", endGene = \"AAACGGTA\", bank = [\"AACCGGTA\",\"AACCGCTA\",\"AAACGGTA\"]", "2", []() -> std::string {
        Solution solver;
        auto startGene = "AACCGGTT";
        auto endGene = "AAACGGTA";
        vector<string> bank = {"AACCGGTA", "AACCGCTA", "AAACGGTA"};
        auto lc_result = lc::timed([&] { return solver.minMutation(startGene, endGene, bank); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
