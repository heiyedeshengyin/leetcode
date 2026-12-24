// ============================================================
// LeetCode 346. 数据流中的移动平均值 (Moving Average from Data Stream)
// 难度：简单    标签：设计、队列、数组、数据流
// 链接：https://leetcode.cn/problems/moving-average-from-data-stream/
// ============================================================
// 用法：./lc run 346      编译并运行样例
//       ./lc bench 346    分析执行用时与内存消耗
//       ./lc show 346 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class MovingAverage {
public:
    MovingAverage(int size) {
        // TODO(leetcode): 在这里写你的解法
    }

    double next(int val) {
        // TODO(leetcode): 在这里写你的解法
        return 0.0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("346. 数据流中的移动平均值 (Moving Average from Data Stream)");
    suite.add_manual("样例 1", "[\"MovingAverage\",\"next\",\"next\",\"next\",\"next\"]\n[[3],[1],[10],[3],[5]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 3;
            MovingAverage solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.next(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 10;
                auto lc_value = solver.next(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_value = solver.next(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 5;
                auto lc_value = solver.next(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
