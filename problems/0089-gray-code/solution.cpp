// ============================================================
// LeetCode 89. 格雷编码 (Gray Code)
// 难度：中等    标签：位运算、数学、回溯
// 链接：https://leetcode.cn/problems/gray-code/
// ============================================================
// 用法：./lc run 89      编译并运行样例
//       ./lc bench 89    分析执行用时与内存消耗
//       ./lc show 89 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题存在多个合法答案（与示例不唯一），样例采用手动核对，输出仅供参考。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<int> grayCode(int n) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("89. 格雷编码 (Gray Code)");
    suite.add_manual("样例 1", "n = 2", []() -> std::string {
        Solution solver;
        auto n = 2;
        auto lc_result = lc::timed([&] { return solver.grayCode(n); });
        return lc::to_json(lc_result);
    });
    suite.add_manual("样例 2", "n = 1", []() -> std::string {
        Solution solver;
        auto n = 1;
        auto lc_result = lc::timed([&] { return solver.grayCode(n); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
