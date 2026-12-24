// ============================================================
// LeetCode 385. 迷你语法分析器 (Mini Parser)
// 难度：中等    标签：栈、深度优先搜索、字符串
// 链接：https://leetcode.cn/problems/mini-parser/
// ============================================================
// 用法：./lc run 385      编译并运行样例
//       ./lc bench 385    分析执行用时与内存消耗
//       ./lc show 385 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 NestedInteger 类；输出按 LeetCode 的序列化格式比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// 本地补全 LeetCode 提供的 NestedInteger 接口，界面与官方一致。
class NestedInteger {
    bool is_int_ = false;
    int value_ = 0;
    vector<NestedInteger> list_;

public:
    NestedInteger() = default;
    NestedInteger(int value) : is_int_(true), value_(value) {}

    bool isInteger() const { return is_int_; }
    int getInteger() const { return value_; }
    void setInteger(int value) {
        is_int_ = true;
        value_ = value;
        list_.clear();
    }
    void add(const NestedInteger& ni) {
        is_int_ = false;
        list_.push_back(ni);
    }
    const vector<NestedInteger>& getList() const { return list_; }
    vector<NestedInteger>& getList() { return list_; }
};

inline NestedInteger lc_ni(std::initializer_list<NestedInteger> items) {
    NestedInteger node;
    for (const auto& item : items) node.add(item);
    return node;
}

inline std::string lc_nested_json(const NestedInteger& ni) {
    if (ni.isInteger()) return std::to_string(ni.getInteger());
    std::string out = "[";
    bool first = true;
    for (const auto& child : ni.getList()) {
        if (!first) out += ",";
        first = false;
        out += lc_nested_json(child);
    }
    out += "]";
    return out;
}

inline std::string lc_nested_to_json(const NestedInteger& ni) { return lc_nested_json(ni); }

class Solution {
public:
    NestedInteger deserialize(string s) {
        // TODO(leetcode): 在这里写你的解法
        return NestedInteger();
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("385. 迷你语法分析器 (Mini Parser)");
    suite.add("样例 1", "s = \"324\",", "324", []() -> std::string {
        auto s = "324";
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.deserialize(s); });
        return lc_nested_json(lc_result);
    });
    suite.add("样例 2", "s = \"[123,[456,[789]]]\",", "[123,[456,[789]]]", []() -> std::string {
        auto s = "[123,[456,[789]]]";
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.deserialize(s); });
        return lc_nested_json(lc_result);
    });
    return suite.run(argc, argv);
}
