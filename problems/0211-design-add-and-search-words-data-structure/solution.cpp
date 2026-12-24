// ============================================================
// LeetCode 211. 添加与搜索单词 - 数据结构设计 (Design Add and Search Words Data Structure)
// 难度：中等    标签：深度优先搜索、设计、字典树、字符串
// 链接：https://leetcode.cn/problems/design-add-and-search-words-data-structure/
// ============================================================
// 用法：./lc run 211      编译并运行样例
//       ./lc bench 211    分析执行用时与内存消耗
//       ./lc show 211 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class WordDictionary {
public:
    WordDictionary() {
        // TODO(leetcode): 在这里写你的解法
    }

    void addWord(string word) {
        // TODO(leetcode): 在这里写你的解法
    }

    bool search(string word) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("211. 添加与搜索单词 - 数据结构设计 (Design Add and Search Words Data Structure)");
    suite.add("样例 1", "[\"WordDictionary\",\"addWord\",\"addWord\",\"addWord\",\"search\",\"search\",\"search\",\"search\"]\n[[],[\"bad\"],[\"dad\"],[\"mad\"],[\"pad\"],[\"bad\"],[\".ad\"],[\"b..\"]]", "[null,null,null,null,false,true,true,true]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            WordDictionary solver;
            lc_append("null");
            {
                auto lc_arg_0 = "bad";
                solver.addWord(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "dad";
                solver.addWord(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "mad";
                solver.addWord(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = "pad";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "bad";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = ".ad";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "b..";
                auto lc_value = solver.search(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
