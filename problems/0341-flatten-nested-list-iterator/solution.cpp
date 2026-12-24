// ============================================================
// LeetCode 341. 扁平化嵌套列表迭代器 (Flatten Nested List Iterator)
// 难度：中等    标签：栈、树、深度优先搜索、设计、队列、迭代器
// 链接：https://leetcode.cn/problems/flatten-nested-list-iterator/
// ============================================================
// 用法：./lc run 341      编译并运行样例
//       ./lc bench 341    分析执行用时与内存消耗
//       ./lc show 341 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 NestedInteger 类；迭代器的返回值按题目要求收集为数组。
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


class NestedIterator {
public:
    NestedIterator(vector<NestedInteger>& nestedList) {
        // TODO(leetcode): 在这里写你的解法
    }

    int next() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool hasNext() {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("341. 扁平化嵌套列表迭代器 (Flatten Nested List Iterator)");
    suite.add("样例 1", "nestedList = [[1,1],2,[1,1]]", "[1,1,2,1,1]", []() -> std::string {
        vector<NestedInteger> lc_nested = vector<NestedInteger>{lc_ni({NestedInteger(1), NestedInteger(1)}), NestedInteger(2), lc_ni({NestedInteger(1), NestedInteger(1)})};
        vector<int> lc_out;
        lc::timed([&] {
            NestedIterator solver(lc_nested);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    suite.add("样例 2", "nestedList = [1,[4,[6]]]", "[1,4,6]", []() -> std::string {
        vector<NestedInteger> lc_nested = vector<NestedInteger>{NestedInteger(1), lc_ni({NestedInteger(4), lc_ni({NestedInteger(6)})})};
        vector<int> lc_out;
        lc::timed([&] {
            NestedIterator solver(lc_nested);
            while (solver.hasNext()) lc_out.push_back(solver.next());
        });
        return lc::to_json(lc_out);
    });
    return suite.run(argc, argv);
}
