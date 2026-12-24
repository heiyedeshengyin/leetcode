// ============================================================
// LeetCode 353. 贪吃蛇 (Design Snake Game)
// 难度：中等    标签：设计、队列、数组、哈希表、模拟
// 链接：https://leetcode.cn/problems/design-snake-game/
// ============================================================
// 用法：./lc run 353      编译并运行样例
//       ./lc bench 353    分析执行用时与内存消耗
//       ./lc show 353 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class SnakeGame {
public:
    SnakeGame(int width, int height, vector<vector<int>>& food) {
        // TODO(leetcode): 在这里写你的解法
    }

    int move(string direction) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("353. 贪吃蛇 (Design Snake Game)");
    suite.add_manual("样例 1", "[\"SnakeGame\",\"move\",\"move\",\"move\",\"move\",\"move\",\"move\"]\n[[3,2,[[1,2],[0,1]]],[\"R\"],[\"D\"],[\"R\"],[\"U\"],[\"L\"],[\"U\"]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 3;
            auto lc_ctor_1 = 2;
            vector<vector<int>> lc_ctor_2 = vector<vector<int>>{{1, 2}, {0, 1}};
            SnakeGame solver(lc_ctor_0, lc_ctor_1, lc_ctor_2);
            lc_append("null");
            {
                auto lc_arg_0 = "R";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "D";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "R";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "U";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "L";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "U";
                auto lc_value = solver.move(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
