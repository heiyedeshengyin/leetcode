// ============================================================
// LeetCode 208. 实现 Trie (前缀树) (Implement Trie (Prefix Tree))
// 难度：中等    标签：设计、字典树、哈希表、字符串
// 链接：https://leetcode.cn/problems/implement-trie-prefix-tree/
// ============================================================
// 用法：./lc run 208      编译并运行样例
//       ./lc bench 208    分析执行用时与内存消耗
//       ./lc show 208 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Trie {
public:
    Trie() {
        // TODO(leetcode): 在这里写你的解法
    }

    void insert(string word) {
        // TODO(leetcode): 在这里写你的解法
    }

    bool search(string word) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }

    bool startsWith(string prefix) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("208. 实现 Trie (前缀树) (Implement Trie (Prefix Tree))");
    suite.add("样例 1", "[\"Trie\", \"insert\", \"search\", \"search\", \"startsWith\", \"insert\", \"search\"]\n[[], [\"apple\"], [\"apple\"], [\"app\"], [\"app\"], [\"app\"], [\"app\"]]", "[null,null,true,false,true,null,true]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            Trie solver;
            lc_append("null");
            {
                auto lc_arg_0 = "apple";
                solver.insert(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "apple";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "app";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "app";
                auto lc_value = solver.startsWith(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "app";
                solver.insert(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "app";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
