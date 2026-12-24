// ============================================================
// LeetCode 155. 最小栈 (Min Stack)
// 难度：中等    标签：栈、设计
// 链接：https://leetcode.cn/problems/min-stack/
// ============================================================
// 用法：./lc run 155      编译并运行样例
//       ./lc bench 155    分析执行用时与内存消耗
//       ./lc show 155 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class MinStack {
public:
    MinStack() {
        // TODO(leetcode): 在这里写你的解法
    }

    void push(int value) {
        // TODO(leetcode): 在这里写你的解法
    }

    void pop() {
        // TODO(leetcode): 在这里写你的解法
    }

    int top() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    int getMin() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("155. 最小栈 (Min Stack)");
    suite.add("样例 1", "[\"MinStack\",\"push\",\"push\",\"push\",\"getMin\",\"pop\",\"top\",\"getMin\"]\n[[],[-2],[0],[-3],[],[],[],[]]", "[null,null,null,null,-3,null,0,-2]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            MinStack solver;
            lc_append("null");
            {
                auto lc_arg_0 = -2;
                solver.push(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 0;
                solver.push(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = -3;
                solver.push(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getMin();
                lc_append(lc::to_json(lc_value));
            }
            {
                solver.pop();
                lc_append("null");
            }
            {
                auto lc_value = solver.top();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getMin();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
