// ============================================================
// LeetCode 422. 有效的单词方块 (Valid Word Square)
// 难度：简单    标签：数组、矩阵
// 链接：https://leetcode.cn/problems/valid-word-square/
// ============================================================
// 用法：./lc run 422      编译并运行样例
//       ./lc bench 422    分析执行用时与内存消耗
//       ./lc show 422 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool validWordSquare(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("422. 有效的单词方块 (Valid Word Square)");
    suite.add_manual("样例 1", "[\"abcd\",\"bnrt\",\"crmy\",\"dtye\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"abcd", "bnrt", "crmy", "dtye"};
        auto lc_result = lc::timed([&] { return solver.validWordSquare(words); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"abcd\",\"bnrt\",\"crm\",\"dt\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"abcd", "bnrt", "crm", "dt"};
        auto lc_result = lc::timed([&] { return solver.validWordSquare(words); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[\"ball\",\"area\",\"read\",\"lady\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"ball", "area", "read", "lady"};
        auto lc_result = lc::timed([&] { return solver.validWordSquare(words); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
