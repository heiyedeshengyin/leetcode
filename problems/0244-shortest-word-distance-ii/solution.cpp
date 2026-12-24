// ============================================================
// LeetCode 244. 最短单词距离 II (Shortest Word Distance II)
// 难度：中等    标签：设计、数组、哈希表、双指针、字符串
// 链接：https://leetcode.cn/problems/shortest-word-distance-ii/
// ============================================================
// 用法：./lc run 244      编译并运行样例
//       ./lc bench 244    分析执行用时与内存消耗
//       ./lc show 244 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class WordDistance {
public:
    WordDistance(vector<string>& wordsDict) {
        // TODO(leetcode): 在这里写你的解法
    }

    int shortest(string word1, string word2) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("244. 最短单词距离 II (Shortest Word Distance II)");
    suite.add_manual("样例 1", "[\"WordDistance\",\"shortest\",\"shortest\"]\n[[[\"practice\",\"makes\",\"perfect\",\"coding\",\"makes\"]],[\"coding\",\"practice\"],[\"makes\",\"coding\"]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<string> lc_ctor_0 = vector<string>{"practice", "makes", "perfect", "coding", "makes"};
            WordDistance solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = "coding";
                auto lc_arg_1 = "practice";
                auto lc_value = solver.shortest(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = "makes";
                auto lc_arg_1 = "coding";
                auto lc_value = solver.shortest(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
