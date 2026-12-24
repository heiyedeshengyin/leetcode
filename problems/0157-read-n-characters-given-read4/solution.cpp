// ============================================================
// LeetCode 157. 用 Read4 读取 N 个字符 (Read N Characters Given Read4)
// 难度：简单    标签：数组、交互、模拟
// 链接：https://leetcode.cn/problems/read-n-characters-given-read4/
// ============================================================
// 用法：./lc run 157      编译并运行样例
//       ./lc bench 157    分析执行用时与内存消耗
//       ./lc show 157 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地补全了 read4 API，样例输入来自官方示例的 file/queries 数据。
// 本地会同时检查返回值 k 与写入 buf 的内容（157/158 的返回结果用 [k, 内容] 或字符串数组表示）。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// 本地补全 read4 API，模拟一个只能通过 read4 读取的文件。
namespace lc_read4 {
inline std::string file;
inline int pos = 0;
}

inline int read4(char* buf4) {
    int k = 0;
    while (k < 4 && lc_read4::pos < (int)lc_read4::file.size()) {
        buf4[k++] = lc_read4::file[lc_read4::pos++];
    }
    return k;
}


class Solution {
public:
    int read(char *buf, int n) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("157. 用 Read4 读取 N 个字符 (Read N Characters Given Read4)");
    suite.add("样例 1", "\"abc\"\n4", "[3,\"abc\"]", []() -> std::string {
        lc_read4::file = "abc";
        lc_read4::pos = 0;
        int lc_n = 4;
        vector<char> lc_buf(lc_n > 0 ? lc_n : 1);
        Solution solver;
        int lc_k = lc::timed([&] { return solver.read(lc_buf.data(), lc_n); });
        if (lc_k < 0 || lc_k > lc_n) lc_k = 0;
        std::string lc_out(lc_buf.data(), lc_k);
        return "[" + std::to_string(lc_k) + "," + lc::to_json(lc_out) + "]";
    });
    suite.add("样例 2", "\"abcde\"\n5", "[5,\"abcde\"]", []() -> std::string {
        lc_read4::file = "abcde";
        lc_read4::pos = 0;
        int lc_n = 5;
        vector<char> lc_buf(lc_n > 0 ? lc_n : 1);
        Solution solver;
        int lc_k = lc::timed([&] { return solver.read(lc_buf.data(), lc_n); });
        if (lc_k < 0 || lc_k > lc_n) lc_k = 0;
        std::string lc_out(lc_buf.data(), lc_k);
        return "[" + std::to_string(lc_k) + "," + lc::to_json(lc_out) + "]";
    });
    suite.add("样例 3", "\"abcdABCD1234\"\n12", "[12,\"abcdABCD1234\"]", []() -> std::string {
        lc_read4::file = "abcdABCD1234";
        lc_read4::pos = 0;
        int lc_n = 12;
        vector<char> lc_buf(lc_n > 0 ? lc_n : 1);
        Solution solver;
        int lc_k = lc::timed([&] { return solver.read(lc_buf.data(), lc_n); });
        if (lc_k < 0 || lc_k > lc_n) lc_k = 0;
        std::string lc_out(lc_buf.data(), lc_k);
        return "[" + std::to_string(lc_k) + "," + lc::to_json(lc_out) + "]";
    });
    return suite.run(argc, argv);
}
