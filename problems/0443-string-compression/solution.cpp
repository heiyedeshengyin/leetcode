// ============================================================
// LeetCode 443. 压缩字符串 (String Compression)
// 难度：中等    标签：双指针、字符串
// 链接：https://leetcode.cn/problems/string-compression/
// ============================================================
// 用法：./lc run 443      编译并运行样例
//       ./lc bench 443    分析执行用时与内存消耗
//       ./lc show 443 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题按 LeetCode 判题方式检查“返回值 + 原地修改后的有效前缀”。
// 本地输出格式为 [返回值, 有效前缀]；这能同时验证返回值与前缀内容。
// 压缩后的字符串由本地根据输入推算期望值，返回长度与前缀需同时正确。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int compress(vector<char>& chars) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("443. 压缩字符串 (String Compression)");
    suite.add("样例 1", "chars = [\"a\",\"a\",\"b\",\"b\",\"c\",\"c\",\"c\"]", "[6,\"a2b2c3\"]", []() -> std::string {
        Solution solver;
        vector<char> chars = {'a', 'a', 'b', 'b', 'c', 'c', 'c'};
        int lc_result = lc::timed([&] { return solver.compress(chars); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)chars.size()) lc_len = (int)chars.size();
        std::string lc_compressed(chars.begin(), chars.begin() + lc_len);
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_compressed) + "]";
    }, lc::Compare::Exact);
    suite.add("样例 2", "chars = [\"a\"]", "[1,\"a\"]", []() -> std::string {
        Solution solver;
        vector<char> chars = {'a'};
        int lc_result = lc::timed([&] { return solver.compress(chars); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)chars.size()) lc_len = (int)chars.size();
        std::string lc_compressed(chars.begin(), chars.begin() + lc_len);
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_compressed) + "]";
    }, lc::Compare::Exact);
    suite.add("样例 3", "chars = [\"a\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\",\"b\"]", "[4,\"ab12\"]", []() -> std::string {
        Solution solver;
        vector<char> chars = {'a', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b'};
        int lc_result = lc::timed([&] { return solver.compress(chars); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)chars.size()) lc_len = (int)chars.size();
        std::string lc_compressed(chars.begin(), chars.begin() + lc_len);
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_compressed) + "]";
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
