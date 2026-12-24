// ============================================================
// LeetCode 348. 设计井字棋 (Design Tic-Tac-Toe)
// 难度：中等    标签：设计、数组、哈希表、矩阵、模拟
// 链接：https://leetcode.cn/problems/design-tic-tac-toe/
// ============================================================
// 用法：./lc run 348      编译并运行样例
//       ./lc bench 348    分析执行用时与内存消耗
//       ./lc show 348 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class TicTacToe {
public:
    TicTacToe(int n) {
        // TODO(leetcode): 在这里写你的解法
    }

    int move(int row, int col, int player) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("348. 设计井字棋 (Design Tic-Tac-Toe)");
    suite.add_manual("样例 1", "[\"TicTacToe\",\"move\",\"move\",\"move\",\"move\",\"move\",\"move\",\"move\"]\n[[3],[0,0,1],[0,2,2],[2,2,1],[1,1,2],[2,0,1],[1,0,2],[2,1,1]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 3;
            TicTacToe solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 0;
                auto lc_arg_1 = 0;
                auto lc_arg_2 = 1;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 0;
                auto lc_arg_1 = 2;
                auto lc_arg_2 = 2;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 2;
                auto lc_arg_2 = 1;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 1;
                auto lc_arg_2 = 2;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 0;
                auto lc_arg_2 = 1;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 0;
                auto lc_arg_2 = 2;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 1;
                auto lc_arg_2 = 1;
                auto lc_value = solver.move(lc_arg_0, lc_arg_1, lc_arg_2);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
