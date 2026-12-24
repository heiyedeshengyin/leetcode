// ============================================================
// LeetCode 380. O(1) 时间插入、删除和获取随机元素 (Insert Delete GetRandom O(1))
// 难度：中等    标签：设计、数组、哈希表、数学、随机化
// 链接：https://leetcode.cn/problems/insert-delete-getrandom-o1/
// ============================================================
// 用法：./lc run 380      编译并运行样例
//       ./lc bench 380    分析执行用时与内存消耗
//       ./lc show 380 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题包含随机输出，本地样例只运行并打印结果，请手动核对或结合题意判断。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class RandomizedSet {
public:
    RandomizedSet() {
        // TODO(leetcode): 在这里写你的解法
    }

    bool insert(int val) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }

    bool remove(int val) {
        // TODO(leetcode): 在这里写你的解法
        return false;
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
    lc::TestSuite suite("380. O(1) 时间插入、删除和获取随机元素 (Insert Delete GetRandom O(1))");
    suite.add_manual("样例 1", "[\"RandomizedSet\", \"insert\", \"remove\", \"insert\", \"getRandom\", \"remove\", \"insert\", \"getRandom\"]\n[[], [1], [2], [2], [], [1], [2], []]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            RandomizedSet solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.insert(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.remove(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.insert(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.getRandom();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.remove(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.insert(lc_arg_0);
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
