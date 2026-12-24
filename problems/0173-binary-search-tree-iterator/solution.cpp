// ============================================================
// LeetCode 173. 二叉搜索树迭代器 (Binary Search Tree Iterator)
// 难度：中等    标签：栈、树、设计、二叉搜索树、二叉树、迭代器
// 链接：https://leetcode.cn/problems/binary-search-tree-iterator/
// ============================================================
// 用法：./lc run 173      编译并运行样例
//       ./lc bench 173    分析执行用时与内存消耗
//       ./lc show 173 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class BSTIterator {
public:
    BSTIterator(TreeNode* root) {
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
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("173. 二叉搜索树迭代器 (Binary Search Tree Iterator)");
    suite.add("样例 1", "[\"BSTIterator\", \"next\", \"next\", \"hasNext\", \"next\", \"hasNext\", \"next\", \"hasNext\", \"next\", \"hasNext\"]\n[[[7, 3, 15, null, null, 9, 20]], [], [], [], [], [], [], [], [], []]", "[null,3,7,true,9,true,15,true,20,false]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            auto lc_ctor_0 = lc::make_tree({7, 3, 15, std::nullopt, std::nullopt, 9, 20});
            BSTIterator solver(lc_ctor_0);
            lc_append("null");
            {
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.hasNext();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.hasNext();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.hasNext();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.hasNext();
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
