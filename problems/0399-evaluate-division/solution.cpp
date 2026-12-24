// ============================================================
// LeetCode 399. 除法求值 (Evaluate Division)
// 难度：中等    标签：深度优先搜索、广度优先搜索、并查集、图、数组、字符串、最短路、Floyd 算法、Bellman–Ford 算法
// 链接：https://leetcode.cn/problems/evaluate-division/
// ============================================================
// 用法：./lc run 399      编译并运行样例
//       ./lc bench 399    分析执行用时与内存消耗
//       ./lc show 399 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：浮点结果默认按 1e-5 容差比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("399. 除法求值 (Evaluate Division)");
    suite.add("样例 1", "equations = [[\"a\",\"b\"],[\"b\",\"c\"]], values = [2.0,3.0], queries = [[\"a\",\"c\"],[\"b\",\"a\"],[\"a\",\"e\"],[\"a\",\"a\"],[\"x\",\"x\"]]", "[6.0,0.5,-1.0,1.0,-1.0]", []() -> std::string {
        Solution solver;
        vector<vector<string>> equations = {{"a", "b"}, {"b", "c"}};
        vector<double> values = {2.0, 3.0};
        vector<vector<string>> queries = {{"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"}};
        auto lc_result = lc::timed([&] { return solver.calcEquation(equations, values, queries); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 2", "equations = [[\"a\",\"b\"],[\"b\",\"c\"],[\"bc\",\"cd\"]], values = [1.5,2.5,5.0], queries = [[\"a\",\"c\"],[\"c\",\"b\"],[\"bc\",\"cd\"],[\"cd\",\"bc\"]]", "[3.75,0.4,5.0,0.2]", []() -> std::string {
        Solution solver;
        vector<vector<string>> equations = {{"a", "b"}, {"b", "c"}, {"bc", "cd"}};
        vector<double> values = {1.5, 2.5, 5.0};
        vector<vector<string>> queries = {{"a", "c"}, {"c", "b"}, {"bc", "cd"}, {"cd", "bc"}};
        auto lc_result = lc::timed([&] { return solver.calcEquation(equations, values, queries); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    suite.add("样例 3", "equations = [[\"a\",\"b\"]], values = [0.5], queries = [[\"a\",\"b\"],[\"b\",\"a\"],[\"a\",\"c\"],[\"x\",\"y\"]]", "[0.5,2.0,-1.0,-1.0]", []() -> std::string {
        Solution solver;
        vector<vector<string>> equations = {{"a", "b"}};
        vector<double> values = {0.5};
        vector<vector<string>> queries = {{"a", "b"}, {"b", "a"}, {"a", "c"}, {"x", "y"}};
        auto lc_result = lc::timed([&] { return solver.calcEquation(equations, values, queries); });
        return lc::to_json(lc_result);
    }, lc::Compare::Float);
    return suite.run(argc, argv);
}
