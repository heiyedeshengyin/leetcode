// ============================================================
// LeetCode 382. 链表随机节点 (Linked List Random Node)
// 难度：中等    标签：水塘抽样、链表、数学、随机化
// 链接：https://leetcode.cn/problems/linked-list-random-node/
// ============================================================
// 用法：./lc run 382      编译并运行样例
//       ./lc bench 382    分析执行用时与内存消耗
//       ./lc show 382 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题包含随机输出，本地样例只运行并打印结果，请手动核对或结合题意判断。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    Solution(ListNode* head) {
        // TODO(leetcode): 在这里写你的解法
    }

    int getRandom() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("382. 链表随机节点 (Linked List Random Node)");
    suite.add_manual("样例 1", "[\"Solution\", \"getRandom\", \"getRandom\", \"getRandom\", \"getRandom\", \"getRandom\"]\n[[[1, 2, 3]], [], [], [], [], []]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = lc::make_list({1, 2, 3});
            Solution solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
