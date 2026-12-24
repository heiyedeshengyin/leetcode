// ============================================================
// LeetCode 449. 序列化和反序列化二叉搜索树 (Serialize and Deserialize BST)
// 难度：中等    标签：树、深度优先搜索、广度优先搜索、设计、二叉搜索树、字符串、二叉树
// 链接：https://leetcode.cn/problems/serialize-and-deserialize-bst/
// ============================================================
// 用法：./lc run 449      编译并运行样例
//       ./lc bench 449    分析执行用时与内存消耗
//       ./lc show 449 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地先 serialize 再 deserialize，并比较还原出的树结构。
// 编码字符串的具体格式不限，只要能被你自己的 deserialize 正确还原。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

class Codec {
public:
    // 把二叉树编码为字符串（编码格式由你决定）。
    string serialize(TreeNode* root) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 把编码后的字符串还原为二叉树。
    TreeNode* deserialize(string data) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("449. 序列化和反序列化二叉搜索树 (Serialize and Deserialize BST)");
    suite.add("样例 1", "root = [2,1,3]", "[2,1,3]", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({2, 1, 3});
        Codec solver;
        TreeNode* lc_decoded = nullptr;
        lc::timed([&] {
            std::string lc_encoded = solver.serialize(lc_root);
            lc_decoded = solver.deserialize(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    suite.add("样例 2", "root = []", "[]", []() -> std::string {
        TreeNode* lc_root = lc::make_tree({});
        Codec solver;
        TreeNode* lc_decoded = nullptr;
        lc::timed([&] {
            std::string lc_encoded = solver.serialize(lc_root);
            lc_decoded = solver.deserialize(lc_encoded);
        });
        return lc::to_json(lc_decoded);
    });
    return suite.run(argc, argv);
}
