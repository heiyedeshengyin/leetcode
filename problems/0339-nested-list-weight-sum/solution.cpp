// ============================================================
// LeetCode 339. 嵌套列表加权和 (Nested List Weight Sum)
// 难度：中等    标签：深度优先搜索、广度优先搜索
// 链接：https://leetcode.cn/problems/nested-list-weight-sum/
// ============================================================
// 用法：./lc run 339      编译并运行样例
//       ./lc bench 339    分析执行用时与内存消耗
//       ./lc show 339 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：本地补全了 NestedInteger 类；NestedInteger 的接口与 LeetCode 官方一致。
// 说明：会员题无本地题面/官方输出，期望值由本地按题意计算，仍可自动判题。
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

class Solution {
public:
    int depthSum(vector<NestedInteger>& nestedList) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("339. 嵌套列表加权和 (Nested List Weight Sum)");
    suite.add("样例 1", "[[1,1],2,[1,1]]", "10", []() -> std::string {
        vector<NestedInteger> lc_nested_tmp = vector<NestedInteger>{lc_ni({NestedInteger(1), NestedInteger(1)}), NestedInteger(2), lc_ni({NestedInteger(1), NestedInteger(1)})};
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.depthSum(lc_nested_tmp); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 2", "[1,[4,[6]]]", "27", []() -> std::string {
        vector<NestedInteger> lc_nested_tmp = vector<NestedInteger>{NestedInteger(1), lc_ni({NestedInteger(4), lc_ni({NestedInteger(6)})})};
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.depthSum(lc_nested_tmp); });
        return lc::to_json(lc_result);
    });
    suite.add("样例 3", "[0]", "0", []() -> std::string {
        vector<NestedInteger> lc_nested_tmp = vector<NestedInteger>{NestedInteger(0)};
        Solution solver;
        auto lc_result = lc::timed([&] { return solver.depthSum(lc_nested_tmp); });
        return lc::to_json(lc_result);
    });
    return suite.run(argc, argv);
}
