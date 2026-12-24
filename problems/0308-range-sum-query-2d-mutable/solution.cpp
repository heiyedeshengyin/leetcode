// ============================================================
// LeetCode 308. 二维区域和检索 - 矩阵可修改 (Range Sum Query 2D - Mutable)
// 难度：中等    标签：设计、树状数组、线段树、数组、矩阵、Sqrt Decomposition
// 链接：https://leetcode.cn/problems/range-sum-query-2d-mutable/
// ============================================================
// 用法：./lc run 308      编译并运行样例
//       ./lc bench 308    分析执行用时与内存消耗
//       ./lc show 308 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class NumMatrix {
public:
    NumMatrix(vector<vector<int>>& matrix) {
        // TODO(leetcode): 在这里写你的解法
    }

    void update(int row, int col, int val) {
        // TODO(leetcode): 在这里写你的解法
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("308. 二维区域和检索 - 矩阵可修改 (Range Sum Query 2D - Mutable)");
    suite.add_manual("样例 1", "[\"NumMatrix\",\"sumRegion\",\"update\",\"sumRegion\"]\n[[[[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]],[2,1,4,3],[3,2,2],[2,1,4,3]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<vector<int>> lc_ctor_0 = vector<vector<int>>{{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
            NumMatrix solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 1;
                auto lc_arg_2 = 4;
                auto lc_arg_3 = 3;
                auto lc_value = solver.sumRegion(lc_arg_0, lc_arg_1, lc_arg_2, lc_arg_3);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_arg_1 = 2;
                auto lc_arg_2 = 2;
                solver.update(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 1;
                auto lc_arg_2 = 4;
                auto lc_arg_3 = 3;
                auto lc_value = solver.sumRegion(lc_arg_0, lc_arg_1, lc_arg_2, lc_arg_3);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
