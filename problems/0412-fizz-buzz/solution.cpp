// ============================================================
// LeetCode 412. Fizz Buzz
// 难度：简单    标签：数学、字符串、模拟
// 链接：https://leetcode.cn/problems/fizz-buzz/
// ============================================================
// 用法：./lc run 412      编译并运行样例
//       ./lc bench 412    分析执行用时与内存消耗
//       ./lc show 412 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> fizzBuzz(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("412. Fizz Buzz");
    suite.add("样例 1", "n = 3", "[\"1\",\"2\",\"Fizz\"]", []() -> std::string {
        Solution solver;
        auto n = 3;
        auto lc_result = lc::timed([&] { return solver.fizzBuzz(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "n = 5", "[\"1\",\"2\",\"Fizz\",\"4\",\"Buzz\"]", []() -> std::string {
        Solution solver;
        auto n = 5;
        auto lc_result = lc::timed([&] { return solver.fizzBuzz(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "n = 15", "[\"1\",\"2\",\"Fizz\",\"4\",\"Buzz\",\"Fizz\",\"7\",\"8\",\"Fizz\",\"Buzz\",\"11\",\"Fizz\",\"13\",\"14\",\"FizzBuzz\"]", []() -> std::string {
        Solution solver;
        auto n = 15;
        auto lc_result = lc::timed([&] { return solver.fizzBuzz(n); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
