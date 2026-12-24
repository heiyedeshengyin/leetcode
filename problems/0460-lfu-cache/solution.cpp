// ============================================================
// LeetCode 460. LFU 缓存 (LFU Cache)
// 难度：困难    标签：设计、哈希表、链表、双向链表
// 链接：https://leetcode.cn/problems/lfu-cache/
// ============================================================
// 用法：./lc run 460      编译并运行样例
//       ./lc bench 460    分析执行用时与内存消耗
//       ./lc show 460 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class LFUCache {
public:
    LFUCache(int capacity) {
        // TODO(leetcode): 在这里写你的解法
    }

    int get(int key) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    void put(int key, int value) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("460. LFU 缓存 (LFU Cache)");
    suite.add("样例 1", "[\"LFUCache\", \"put\", \"put\", \"get\", \"put\", \"get\", \"get\", \"put\", \"get\", \"get\", \"get\"]\n[[2], [1, 1], [2, 2], [1], [3, 3], [2], [3], [4, 4], [1], [3], [4]]", "[null,null,null,1,null,-1,3,null,-1,3,4]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 2;
            LFUCache solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 1;
                solver.put(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 2;
                solver.put(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_arg_1 = 3;
                solver.put(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 4;
                auto lc_arg_1 = 4;
                solver.put(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 4;
                auto lc_value = solver.get(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
