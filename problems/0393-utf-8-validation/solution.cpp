// ============================================================
// LeetCode 393. UTF-8 编码验证 (UTF-8 Validation)
// 难度：中等    标签：位运算、数组
// 链接：https://leetcode.cn/problems/utf-8-validation/
// ============================================================
// 用法：./lc run 393      编译并运行样例
//       ./lc bench 393    分析执行用时与内存消耗
//       ./lc show 393 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    bool validUtf8(vector<int>& data) {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("393. UTF-8 编码验证 (UTF-8 Validation)");
    suite.add("样例 1", "data = [197,130,1]", "true", []() -> std::string {
        Solution solver;
        vector<int> data = {197, 130, 1};
        auto lc_result = lc::timed([&] { return solver.validUtf8(data); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "data = [235,140,4]", "false", []() -> std::string {
        Solution solver;
        vector<int> data = {235, 140, 4};
        auto lc_result = lc::timed([&] { return solver.validUtf8(data); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
