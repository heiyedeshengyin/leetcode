// ============================================================
// LeetCode 359. 日志速率限制器 (Logger Rate Limiter)
// 难度：简单    标签：设计、哈希表、数据流
// 链接：https://leetcode.cn/problems/logger-rate-limiter/
// ============================================================
// 用法：./lc run 359      编译并运行样例
//       ./lc bench 359    分析执行用时与内存消耗
//       ./lc show 359 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Logger {
public:
    Logger() {
        // TODO(leetcode): 在这里写你的解法
    }

    bool shouldPrintMessage(int timestamp, string message) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("359. 日志速率限制器 (Logger Rate Limiter)");
    suite.add_manual("样例 1", "[\"Logger\",\"shouldPrintMessage\",\"shouldPrintMessage\",\"shouldPrintMessage\",\"shouldPrintMessage\",\"shouldPrintMessage\",\"shouldPrintMessage\"]\n[[],[1,\"foo\"],[2,\"bar\"],[3,\"foo\"],[8,\"bar\"],[10,\"foo\"],[11,\"foo\"]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            Logger solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = "foo";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = "bar";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_arg_1 = "foo";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 8;
                auto lc_arg_1 = "bar";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 10;
                auto lc_arg_1 = "foo";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 11;
                auto lc_arg_1 = "foo";
                auto lc_value = solver.shouldPrintMessage(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
