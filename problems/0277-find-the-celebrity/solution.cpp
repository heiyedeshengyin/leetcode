// ============================================================
// LeetCode 277. 搜寻名人 (Find the Celebrity)
// 难度：中等    标签：图、双指针、交互
// 链接：https://leetcode.cn/problems/find-the-celebrity/
// ============================================================
// 用法：./lc run 277      编译并运行样例
//       ./lc bench 277    分析执行用时与内存消耗
//       ./lc show 277 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地补全了 knows API，并从输入关系矩阵计算期望的名人编号（无名人时为 -1）。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

namespace lc_api {
inline vector<vector<int>> relation;
}
inline bool knows(int a, int b) { return lc_api::relation[a][b] != 0; }


class Solution {
public:
    int findCelebrity(int n) {
        // TODO(leetcode): 在这里写你的解法
        return -1;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("277. 搜寻名人 (Find the Celebrity)");
    suite.add("样例 1", "[[1,1,0],[0,1,0],[1,1,1]]", "1", []() -> std::string {
        lc_api::relation = {{1, 1, 0}, {0, 1, 0}, {1, 1, 1}};
        int lc_n = 3;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.findCelebrity(lc_n); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "[[1,0,1],[1,1,0],[0,1,1]]", "-1", []() -> std::string {
        lc_api::relation = {{1, 0, 1}, {1, 1, 0}, {0, 1, 1}};
        int lc_n = 3;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.findCelebrity(lc_n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
