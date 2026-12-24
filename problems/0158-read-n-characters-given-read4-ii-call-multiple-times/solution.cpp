// ============================================================
// LeetCode 158. 用 Read4 读取 N 个字符 II - 多次调用 (Read N Characters Given read4 II - Call Multiple Times)
// 难度：困难    标签：数组、交互、模拟
// 链接：https://leetcode.cn/problems/read-n-characters-given-read4-ii-call-multiple-times/
// ============================================================
// 用法：./lc run 158      编译并运行样例
//       ./lc bench 158    分析执行用时与内存消耗
//       ./lc show 158 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地补全了 read4 API，样例输入来自官方示例的 file/queries 数据。
// 说明：会员题；本地补全了 read4 API，并连续多次调用 read 来检查内部状态。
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
    lc::TestSuite suite("158. 用 Read4 读取 N 个字符 II - 多次调用 (Read N Characters Given read4 II - Call Multiple Times)");
    suite.add("样例 1", "\"abc\"\n[1,2,1]", "[\"a\",\"bc\",\"\"]", []() -> std::string {
        lc_read4::file = "abc";
        lc_read4::pos = 0;
        vector<int> lc_queries = {1, 2, 1};
        Solution solver;
        vector<string> lc_chunks;
        lc::timed([&] {
            for (int lc_n : lc_queries) {
                vector<char> lc_buf(lc_n > 0 ? lc_n : 1);
                int lc_k = solver.read(lc_buf.data(), lc_n);
                if (lc_k < 0 || lc_k > lc_n) lc_k = 0;
                lc_chunks.emplace_back(lc_buf.data(), lc_k);
            }
        });
        return lc::to_json(lc_chunks);
    });
    suite.add("样例 2", "\"abc\"\n[4,1]", "[\"abc\",\"\"]", []() -> std::string {
        lc_read4::file = "abc";
        lc_read4::pos = 0;
        vector<int> lc_queries = {4, 1};
        Solution solver;
        vector<string> lc_chunks;
        lc::timed([&] {
            for (int lc_n : lc_queries) {
                vector<char> lc_buf(lc_n > 0 ? lc_n : 1);
                int lc_k = solver.read(lc_buf.data(), lc_n);
                if (lc_k < 0 || lc_k > lc_n) lc_k = 0;
                lc_chunks.emplace_back(lc_buf.data(), lc_k);
            }
        });
        return lc::to_json(lc_chunks);
    });
    return suite.run(argc, argv);
}
