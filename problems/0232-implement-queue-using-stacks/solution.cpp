// ============================================================
// LeetCode 232. 用栈实现队列 (Implement Queue using Stacks)
// 难度：简单    标签：栈、设计、队列
// 链接：https://leetcode.cn/problems/implement-queue-using-stacks/
// ============================================================
// 用法：./lc run 232      编译并运行样例
//       ./lc bench 232    分析执行用时与内存消耗
//       ./lc show 232 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class MyQueue {
public:
    MyQueue() {
        // TODO(leetcode): 在这里写你的解法
    }

    void push(int x) {
        // TODO(leetcode): 在这里写你的解法
    }

    int pop() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    int peek() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool empty() {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("232. 用栈实现队列 (Implement Queue using Stacks)");
    suite.add("样例 1", "[\"MyQueue\", \"push\", \"push\", \"peek\", \"pop\", \"empty\"]\n[[], [1], [2], [], [], []]", "[null,null,null,1,1,false]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            MyQueue solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                solver.push(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                solver.push(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.peek();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.pop();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.empty();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
