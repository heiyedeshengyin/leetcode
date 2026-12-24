// ============================================================
// LeetCode 398. 随机数索引 (Random Pick Index)
// 难度：中等    标签：水塘抽样、哈希表、数学、随机化
// 链接：https://leetcode.cn/problems/random-pick-index/
// ============================================================
// 用法：./lc run 398      编译并运行样例
//       ./lc bench 398    分析执行用时与内存消耗
//       ./lc show 398 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题包含随机输出，本地样例只运行并打印结果，请手动核对或结合题意判断。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    Solution(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }

    int pick(int target) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("398. 随机数索引 (Random Pick Index)");
    suite.add_manual("样例 1", "[\"Solution\", \"pick\", \"pick\", \"pick\"]\n[[[1, 2, 3, 3, 3]], [3], [1], [3]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<int> lc_ctor_0 = vector<int>{1, 2, 3, 3, 3};
            Solution solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 3;
                auto lc_value = solver.pick(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.pick(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                auto lc_value = solver.pick(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
