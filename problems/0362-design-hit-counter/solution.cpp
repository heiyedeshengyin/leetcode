// ============================================================
// LeetCode 362. 敲击计数器 (Design Hit Counter)
// 难度：中等    标签：设计、队列、数组、二分查找、数据流
// 链接：https://leetcode.cn/problems/design-hit-counter/
// ============================================================
// 用法：./lc run 362      编译并运行样例
//       ./lc bench 362    分析执行用时与内存消耗
//       ./lc show 362 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class HitCounter {
public:
    HitCounter() {
        // TODO(leetcode): 在这里写你的解法
    }

    void hit(int timestamp) {
        // TODO(leetcode): 在这里写你的解法
    }

    int getHits(int timestamp) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("362. 敲击计数器 (Design Hit Counter)");
    suite.add_manual("样例 1", "[\"HitCounter\",\"hit\",\"hit\",\"hit\",\"getHits\",\"hit\",\"getHits\",\"getHits\"]\n[[],[1],[2],[3],[4],[300],[300],[301]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            HitCounter solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                solver.hit(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                solver.hit(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 3;
                solver.hit(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 4;
                auto lc_value = solver.getHits(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 300;
                solver.hit(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 300;
                auto lc_value = solver.getHits(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 301;
                auto lc_value = solver.getHits(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
