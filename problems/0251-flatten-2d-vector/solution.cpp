// ============================================================
// LeetCode 251. 展开二维向量 (Flatten 2D Vector)
// 难度：中等    标签：设计、数组、双指针、迭代器
// 链接：https://leetcode.cn/problems/flatten-2d-vector/
// ============================================================
// 用法：./lc run 251      编译并运行样例
//       ./lc bench 251    分析执行用时与内存消耗
//       ./lc show 251 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题无本地官方输出，样例结果需手动核对。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Vector2D {
public:
    Vector2D(vector<vector<int>>& vec) {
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
    lc::TestSuite suite("251. 展开二维向量 (Flatten 2D Vector)");
    suite.add_manual("样例 1", "[\"Vector2D\",\"next\",\"next\",\"next\",\"hasNext\",\"hasNext\",\"next\",\"hasNext\"]\n[[[[1,2],[3],[4]]],[],[],[],[],[],[],[]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            vector<vector<int>> lc_ctor_0 = vector<vector<int>>{{1, 2}, {3}, {4}};
            Vector2D solver(lc_ctor_0);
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
                auto lc_value = solver.next();
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_value = solver.hasNext();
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
    });
    return suite.run(argc, argv);
}
