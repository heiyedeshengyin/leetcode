// ============================================================
// LeetCode 281. 锯齿迭代器 (Zigzag Iterator)
// 难度：中等    标签：设计、队列、数组、迭代器
// 链接：https://leetcode.cn/problems/zigzag-iterator/
// ============================================================
// 用法：./lc run 281      编译并运行样例
//       ./lc bench 281    分析执行用时与内存消耗
//       ./lc show 281 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地构造了多组 v1/v2 用例，交替读取并比较完整输出序列。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class ZigzagIterator {
public:
    ZigzagIterator(vector<int>& v1, vector<int>& v2) {
        // TODO(leetcode): 在这里写你的解法
    }

    int next() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool hasNext() {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("281. 锯齿迭代器 (Zigzag Iterator)");
    suite.add("本地用例 1", "[1,2], [3,4,5,6]", "[1,3,2,4,5,6]", []() -> std::string {
        vector<int> lc_v1 = {1, 2};
        vector<int> lc_v2 = {3, 4, 5, 6};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("本地用例 2", "[], [1]", "[1]", []() -> std::string {
        vector<int> lc_v1 = {};
        vector<int> lc_v2 = {1};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("本地用例 3", "[1,2,3], []", "[1,2,3]", []() -> std::string {
        vector<int> lc_v1 = {1, 2, 3};
        vector<int> lc_v2 = {};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("本地用例 4", "[], []", "[]", []() -> std::string {
        vector<int> lc_v1 = {};
        vector<int> lc_v2 = {};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("本地用例 5", "[1,2,3], [4,5,6,7]", "[1,4,2,5,3,6,7]", []() -> std::string {
        vector<int> lc_v1 = {1, 2, 3};
        vector<int> lc_v2 = {4, 5, 6, 7};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("本地用例 6", "[-1,0], [9]", "[-1,9,0]", []() -> std::string {
        vector<int> lc_v1 = {-1, 0};
        vector<int> lc_v2 = {9};
        vector<int> lc_out;
        lc::timed([&] {
            ZigzagIterator solver(lc_v1, lc_v2);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    return suite.run(argc, argv);
}
