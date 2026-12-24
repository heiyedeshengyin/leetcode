// ============================================================
// LeetCode 303. 区域和检索 - 数组不可变 (Range Sum Query - Immutable)
// 难度：简单    标签：设计、数组、前缀和
// 链接：https://leetcode.cn/problems/range-sum-query-immutable/
// ============================================================
// 用法：./lc run 303      编译并运行样例
//       ./lc bench 303    分析执行用时与内存消耗
//       ./lc show 303 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class NumArray {
public:
    NumArray(vector<int>& nums) {
        // TODO(leetcode): 在这里写你的解法
    }

    int sumRange(int left, int right) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("303. 区域和检索 - 数组不可变 (Range Sum Query - Immutable)");
    suite.add("样例 1", "[\"NumArray\", \"sumRange\", \"sumRange\", \"sumRange\"]\n[[[-2, 0, 3, -5, 2, -1]], [0, 2], [2, 5], [0, 5]]", "[null,1,-1,-3]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<int> lc_ctor_0 = vector<int>{-2, 0, 3, -5, 2, -1};
            NumArray solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_arg_0 = 0;
                auto lc_arg_1 = 2;
                auto lc_value = solver.sumRange(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 5;
                auto lc_value = solver.sumRange(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 0;
                auto lc_arg_1 = 5;
                auto lc_value = solver.sumRange(lc_arg_0, lc_arg_1);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
