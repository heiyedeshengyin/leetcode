// ============================================================
// LeetCode 478. 在圆内随机生成点 (Generate Random Point in a Circle)
// 难度：中等    标签：几何、数学、拒绝采样、随机化
// 链接：https://leetcode.cn/problems/generate-random-point-in-a-circle/
// ============================================================
// 用法：./lc run 478      编译并运行样例
//       ./lc bench 478    分析执行用时与内存消耗
//       ./lc show 478 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题包含随机输出，本地样例只运行并打印结果，请手动核对或结合题意判断。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    Solution(double radius, double x_center, double y_center) {
        // TODO(leetcode): 在这里写你的解法
    }

    vector<double> randPoint() {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("478. 在圆内随机生成点 (Generate Random Point in a Circle)");
    suite.add_manual("样例 1", "[\"Solution\",\"randPoint\",\"randPoint\",\"randPoint\"]\n[[1.0, 0.0, 0.0], [], [], []]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = 1.0;
            auto lc_ctor_1 = 0.0;
            auto lc_ctor_2 = 0.0;
            Solution solver(lc_ctor_0, lc_ctor_1, lc_ctor_2);
            lc_append("null");
            {
                auto lc_value = solver.randPoint();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.randPoint();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.randPoint();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
