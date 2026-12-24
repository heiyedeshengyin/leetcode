// ============================================================
// LeetCode 284. 窥视迭代器 (Peeking Iterator)
// 难度：中等    标签：设计、数组、迭代器
// 链接：https://leetcode.cn/problems/peeking-iterator/
// ============================================================
// 用法：./lc run 284      编译并运行样例
//       ./lc bench 284    分析执行用时与内存消耗
//       ./lc show 284 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地补全了 Iterator 基类；PeekingIterator 只能通过基类接口读取元素。
// 本地样例输出包含构造时的 null 以及每次方法调用的返回值。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// 本地补全 LeetCode 提供的 Iterator 基类，接口与官方一致。
class Iterator {
public:
    Iterator(const vector<int>& nums) : nums_(nums), index_(0) {}
    Iterator(const Iterator&) = default;

    int next() { return nums_[index_++]; }
    bool hasNext() const { return index_ < nums_.size(); }

private:
    vector<int> nums_;
    size_t index_;
};


class PeekingIterator : public Iterator {
public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {
        // TODO(leetcode): 在这里写你的解法
        // 只能通过 Iterator 的接口访问元素（hasNext/next）。
    }

    // 返回下一个元素但不移动迭代器。
    int peek() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    // 返回当前元素并移动迭代器。
    int next() {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }

    bool hasNext() const {
        // TODO(leetcode): 在这里写你的解法
        return false;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("284. 窥视迭代器 (Peeking Iterator)");
    suite.add("样例 1", "[\"PeekingIterator\", \"next\", \"peek\", \"next\", \"next\", \"hasNext\"]\n[[[1, 2, 3]], [], [], [], [], []]", "[null,1,2,2,3,false]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<int> lc_ctor_0 = {1, 2, 3};
            PeekingIterator solver(lc_ctor_0);
            lc_append("null");
            { auto lc_value = solver.next(); lc_append(lc::to_json(lc_value)); }
            { auto lc_value = solver.peek(); lc_append(lc::to_json(lc_value)); }
            { auto lc_value = solver.next(); lc_append(lc::to_json(lc_value)); }
            { auto lc_value = solver.next(); lc_append(lc::to_json(lc_value)); }
            { auto lc_value = solver.hasNext(); lc_append(lc::to_json(lc_value)); }
        });
        lc_out += "]";
        return lc_out;
    });
    return suite.run(argc, argv);
}
