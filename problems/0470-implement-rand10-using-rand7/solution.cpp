// ============================================================
// LeetCode 470. 用 Rand7() 实现 Rand10() (Implement Rand10() Using Rand7())
// 难度：中等    标签：数学、拒绝采样、概率与统计、随机化
// 链接：https://leetcode.cn/problems/implement-rand10-using-rand7/
// ============================================================
// 用法：./lc run 470      编译并运行样例
//       ./lc bench 470    分析执行用时与内存消耗
//       ./lc show 470 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：rand7 的随机序列不可复现，官方示例输出也只是示意；本地用手动核对模式展示结果。
// 正确性要求：rand10 每次返回 [1,10] 内的整数，且分布均匀；本地样例不做精确序列比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

#include <random>
inline int rand7() {
    static std::mt19937 rng(123456789u);
    static std::uniform_int_distribution<int> dist(1, 7);
    return dist(rng);
}


class Solution {
public:
    int rand10() {
        // TODO(leetcode): 在这里写你的解法
        return 1;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("470. 用 Rand7() 实现 Rand10() (Implement Rand10() Using Rand7())");
    suite.add_manual("本地用例 1", "1", []() -> std::string {
        int lc_n = 1;
        Solution solver;
        vector<int> lc_out;
        lc::timed([&] { for (int i = 0; i < lc_n; ++i) lc_out.push_back(solver.rand10()); });
        return lc::to_json(lc_out);
    });
    suite.add_manual("本地用例 2", "2", []() -> std::string {
        int lc_n = 2;
        Solution solver;
        vector<int> lc_out;
        lc::timed([&] { for (int i = 0; i < lc_n; ++i) lc_out.push_back(solver.rand10()); });
        return lc::to_json(lc_out);
    });
    suite.add_manual("本地用例 3", "3", []() -> std::string {
        int lc_n = 3;
        Solution solver;
        vector<int> lc_out;
        lc::timed([&] { for (int i = 0; i < lc_n; ++i) lc_out.push_back(solver.rand10()); });
        return lc::to_json(lc_out);
    });
    suite.add_manual("范围检查（人工观察）", "200 次调用", []() -> std::string {
        Solution solver;
        vector<int> lc_out;
        lc::timed([&] { for (int i = 0; i < 200; ++i) lc_out.push_back(solver.rand10()); });
        return lc::to_json(lc_out);
    });
    return suite.run(argc, argv);
}
