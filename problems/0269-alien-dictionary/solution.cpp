// ============================================================
// LeetCode 269. 火星词典 (Alien Dictionary)
// 难度：困难    标签：深度优先搜索、广度优先搜索、图、拓扑排序、数组、字符串、有向无环图
// 链接：https://leetcode.cn/problems/alien-dictionary/
// ============================================================
// 用法：./lc run 269      编译并运行样例
//       ./lc bench 269    分析执行用时与内存消耗
//       ./lc show 269 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地题面/官方输出，样例输出为手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string alienOrder(vector<string>& words) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("269. 火星词典 (Alien Dictionary)");
    suite.add_manual("样例 1", "[\"wrt\",\"wrf\",\"er\",\"ett\",\"rftt\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"wrt", "wrf", "er", "ett", "rftt"};
        auto lc_result = lc::timed([&] { return solver.alienOrder(words); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "[\"z\",\"x\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"z", "x"};
        auto lc_result = lc::timed([&] { return solver.alienOrder(words); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 3", "[\"z\",\"x\",\"z\"]", []() -> std::string {
        Solution solver;
        vector<string> words = {"z", "x", "z"};
        auto lc_result = lc::timed([&] { return solver.alienOrder(words); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
