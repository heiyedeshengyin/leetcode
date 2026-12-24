// ============================================================
// LeetCode 492. 构造矩形 (Construct the Rectangle)
// 难度：简单    标签：数学
// 链接：https://leetcode.cn/problems/construct-the-rectangle/
// ============================================================
// 用法：./lc run 492      编译并运行样例
//       ./lc bench 492    分析执行用时与内存消耗
//       ./lc show 492 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> constructRectangle(int area) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("492. 构造矩形 (Construct the Rectangle)");
    suite.add("样例 1", "4", "[2,2]", []() -> std::string {
        Solution solver;
        auto area = 4;
        auto lc_result = lc::timed([&] { return solver.constructRectangle(area); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "area = 37", "[37,1]", []() -> std::string {
        Solution solver;
        auto area = 37;
        auto lc_result = lc::timed([&] { return solver.constructRectangle(area); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 3", "area = 122122", "[427,286]", []() -> std::string {
        Solution solver;
        auto area = 122122;
        auto lc_result = lc::timed([&] { return solver.constructRectangle(area); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
