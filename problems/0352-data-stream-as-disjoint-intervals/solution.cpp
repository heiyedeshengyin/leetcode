// ============================================================
// LeetCode 352. 将数据流变为多个不相交区间 (Data Stream as Disjoint Intervals)
// 难度：困难    标签：并查集、设计、哈希表、二分查找、数据流、有序集合
// 链接：https://leetcode.cn/problems/data-stream-as-disjoint-intervals/
// ============================================================
// 用法：./lc run 352      编译并运行样例
//       ./lc bench 352    分析执行用时与内存消耗
//       ./lc show 352 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class SummaryRanges {
public:
    SummaryRanges() {
        // TODO(leetcode): 在这里写你的解法
    }

    void addNum(int value) {
        // TODO(leetcode): 在这里写你的解法
    }

    vector<vector<int>> getIntervals() {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("352. 将数据流变为多个不相交区间 (Data Stream as Disjoint Intervals)");
    suite.add("样例 1", "[\"SummaryRanges\", \"addNum\", \"getIntervals\", \"addNum\", \"getIntervals\", \"addNum\", \"getIntervals\", \"addNum\", \"getIntervals\", \"addNum\", \"getIntervals\"]\n[[], [1], [], [3], [], [7], [], [2], [], [6], []]", "[null,null,[[1,1]],null,[[1,1],[3,3]],null,[[1,1],[3,3],[7,7]],null,[[1,3],[7,7]],null,[[1,3],[6,7]]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            SummaryRanges solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                solver.addNum(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getIntervals();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 3;
                solver.addNum(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getIntervals();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 7;
                solver.addNum(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getIntervals();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 2;
                solver.addNum(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getIntervals();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 6;
                solver.addNum(lc_arg_0);
                lc_append("null");
            }
            {
                auto lc_value = solver.getIntervals();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
