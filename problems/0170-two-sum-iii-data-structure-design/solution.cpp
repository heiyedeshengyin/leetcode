// ============================================================
// LeetCode 170. 两数之和 III - 数据结构设计 (Two Sum III - Data structure design)
// 难度：简单    标签：设计、数组、哈希表、双指针、数据流
// 链接：https://leetcode.cn/problems/two-sum-iii-data-structure-design/
// ============================================================
// 用法：./lc run 170      编译并运行样例
//       ./lc bench 170    分析执行用时与内存消耗
//       ./lc show 170 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class TwoSum {
public:
    TwoSum() {
        // TODO(leetcode): 在这里写你的解法
    }

    void add(int number) {
        // TODO(leetcode): 在这里写你的解法
    }

    bool find(int value) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("170. 两数之和 III - 数据结构设计 (Two Sum III - Data structure design)");
    suite.add_manual("样例 1", "[\"TwoSum\",\"add\",\"add\",\"add\",\"find\",\"find\"]\n[[],[1],[3],[5],[4],[7]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            TwoSum solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                solver.add(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 3;
                solver.add(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 5;
                solver.add(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 4;
                auto lc_value = solver.find(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 7;
                auto lc_value = solver.find(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
