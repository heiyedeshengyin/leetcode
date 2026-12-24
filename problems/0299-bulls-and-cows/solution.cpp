// ============================================================
// LeetCode 299. 猜数字游戏 (Bulls and Cows)
// 难度：中等    标签：哈希表、字符串、计数
// 链接：https://leetcode.cn/problems/bulls-and-cows/
// ============================================================
// 用法：./lc run 299      编译并运行样例
//       ./lc bench 299    分析执行用时与内存消耗
//       ./lc show 299 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    string getHint(string secret, string guess) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("299. 猜数字游戏 (Bulls and Cows)");
    suite.add("样例 1", "secret = \"1807\", guess = \"7810\"", "\"1A3B\"", []() -> std::string {
        Solution solver;
        auto secret = "1807";
        auto guess = "7810";
        auto lc_result = lc::timed([&] { return solver.getHint(secret, guess); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    suite.add("样例 2", "secret = \"1123\", guess = \"0111\"", "\"1A1B\"", []() -> std::string {
        Solution solver;
        auto secret = "1123";
        auto guess = "0111";
        auto lc_result = lc::timed([&] { return solver.getHint(secret, guess); });
        return lc::to_json(lc_result);
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
