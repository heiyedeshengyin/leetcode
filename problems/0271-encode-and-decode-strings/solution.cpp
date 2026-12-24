// ============================================================
// LeetCode 271. 字符串的编码与解码 (Encode and Decode Strings)
// 难度：中等    标签：设计、数组、字符串
// 链接：https://leetcode.cn/problems/encode-and-decode-strings/
// ============================================================
// 用法：./lc run 271      编译并运行样例
//       ./lc bench 271    分析执行用时与内存消耗
//       ./lc show 271 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地构造了多组往返用例，验证 encode 后能被 decode 还原。
// 编码字符串的具体格式不限，只要 decode(encode(strs)) == strs。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Codec {
public:
    // 把字符串列表编码为一个字符串（编码格式由你决定）。
    string encode(vector<string>& strs) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 把字符串还原为原始列表。
    vector<string> decode(string s) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("271. 字符串的编码与解码 (Encode and Decode Strings)");
    suite.add("本地用例 1", "[\"Hello\",\"World\"]", "[\"Hello\",\"World\"]", []() -> std::string {
        vector<string> lc_strs = {"Hello", "World"};
        Codec solver;
        vector<string> lc_decoded;
        lc::timed([&] {
            std::string lc_encoded = solver.encode(lc_strs);
            lc_decoded = solver.decode(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    suite.add("本地用例 2（空字符串元素）", "[\"\"]", "[\"\"]", []() -> std::string {
        vector<string> lc_strs = {""};
        Codec solver;
        vector<string> lc_decoded;
        lc::timed([&] {
            std::string lc_encoded = solver.encode(lc_strs);
            lc_decoded = solver.decode(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    suite.add("本地用例 3", "[\"abc\",\"def\",\"ghi\"]", "[\"abc\",\"def\",\"ghi\"]", []() -> std::string {
        vector<string> lc_strs = {"abc", "def", "ghi"};
        Codec solver;
        vector<string> lc_decoded;
        lc::timed([&] {
            std::string lc_encoded = solver.encode(lc_strs);
            lc_decoded = solver.decode(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    suite.add("本地用例 4（包含逗号、换行、反斜杠的边界用例）", "[\"\",\"a\",\"a,b\",\"a\\nb\",\"a\\\\b\"]", "[\"\",\"a\",\"a,b\",\"a\\nb\",\"a\\\\b\"]", []() -> std::string {
        vector<string> lc_strs = {"", "a", "a,b", "a\nb", "a\\b"};
        Codec solver;
        vector<string> lc_decoded;
        lc::timed([&] {
            std::string lc_encoded = solver.encode(lc_strs);
            lc_decoded = solver.decode(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    suite.add("本地用例 5", "[\"LeetCode\",\"is\",\"fun\",\"\"]", "[\"LeetCode\",\"is\",\"fun\",\"\"]", []() -> std::string {
        vector<string> lc_strs = {"LeetCode", "is", "fun", ""};
        Codec solver;
        vector<string> lc_decoded;
        lc::timed([&] {
            std::string lc_encoded = solver.encode(lc_strs);
            lc_decoded = solver.decode(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    return suite.run(argc, argv);
}
