// ============================================================
// LeetCode 379. 电话目录管理系统 (Design Phone Directory)
// 难度：中等    标签：设计、队列、数组、哈希表、链表
// 链接：https://leetcode.cn/problems/design-phone-directory/
// ============================================================
// 用法：./lc run 379      编译并运行样例
//       ./lc bench 379    分析执行用时与内存消耗
//       ./lc show 379 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class PhoneDirectory {
public:
    PhoneDirectory(int maxNumbers) {
        // TODO(leetcode): 在这里写你的解法
    }

    int get() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool check(int number) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }

    void release(int number) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("379. 电话目录管理系统 (Design Phone Directory)");
    suite.add_manual("样例 1", "[\"PhoneDirectory\",\"get\",\"get\",\"check\",\"get\",\"check\",\"release\",\"check\"]\n[[3],[],[],[2],[],[2],[2],[2]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 3;
            PhoneDirectory solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_value = solver.get();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.get();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.check(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.get();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.check(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                solver.release(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                auto lc_value = solver.check(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
