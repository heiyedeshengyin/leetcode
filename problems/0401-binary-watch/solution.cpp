// ============================================================
// LeetCode 401. 二进制手表 (Binary Watch)
// 难度：简单    标签：位运算、回溯
// 链接：https://leetcode.cn/problems/binary-watch/
// ============================================================
// 用法：./lc run 401      编译并运行样例
//       ./lc bench 401    分析执行用时与内存消耗
//       ./lc show 401 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 判题：结果对顺序不敏感，本地会按多重集合比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    vector<string> readBinaryWatch(int turnedOn) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("401. 二进制手表 (Binary Watch)");
    suite.add("样例 1", "turnedOn = 1", "[\"0:01\",\"0:02\",\"0:04\",\"0:08\",\"0:16\",\"0:32\",\"1:00\",\"2:00\",\"4:00\",\"8:00\"]", []() -> std::string {
        Solution solver;
        auto turnedOn = 1;
        auto lc_result = lc::timed([&] { return solver.readBinaryWatch(turnedOn); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    suite.add("样例 2", "turnedOn = 9", "[]", []() -> std::string {
        Solution solver;
        auto turnedOn = 9;
        auto lc_result = lc::timed([&] { return solver.readBinaryWatch(turnedOn); });
        return lc::to_json(lc_result);
    }, lc::Compare::Unordered);
    return suite.run(argc, argv);
}
