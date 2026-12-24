// ============================================================
// LeetCode 432. 全 O(1) 的数据结构 (All O`one Data Structure)
// 难度：困难    标签：设计、哈希表、链表、双向链表
// 链接：https://leetcode.cn/problems/all-oone-data-structure/
// ============================================================
// 用法：./lc run 432      编译并运行样例
//       ./lc bench 432    分析执行用时与内存消耗
//       ./lc show 432 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题允许返回任意最大/最小 key，本地样例只运行并打印结果，请手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class AllOne {
public:
    AllOne() {
        // TODO(leetcode): 在这里写你的解法
    }

    void inc(string key) {
        // TODO(leetcode): 在这里写你的解法
    }

    void dec(string key) {
        // TODO(leetcode): 在这里写你的解法
    }

    string getMaxKey() {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    string getMinKey() {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("432. 全 O(1) 的数据结构 (All O`one Data Structure)");
    suite.add_manual("样例 1", "[\"AllOne\", \"inc\", \"inc\", \"getMaxKey\", \"getMinKey\", \"inc\", \"getMaxKey\", \"getMinKey\"]\n[[], [\"hello\"], [\"hello\"], [], [], [\"leet\"], [], []]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            AllOne solver;
            lc_append("null");
            {
                auto lc_arg_0 = "hello";
                solver.inc(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "hello";
                solver.inc(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getMaxKey();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getMinKey();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "leet";
                solver.inc(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getMaxKey();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getMinKey();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
