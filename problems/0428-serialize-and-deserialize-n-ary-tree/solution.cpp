// ============================================================
// LeetCode 428. 序列化和反序列化 N 叉树 (Serialize and Deserialize N-ary Tree)
// 难度：困难    标签：树、深度优先搜索、广度优先搜索、字符串
// 链接：https://leetcode.cn/problems/serialize-and-deserialize-n-ary-tree/
// ============================================================
// 用法：./lc run 428      编译并运行样例
//       ./lc bench 428    分析执行用时与内存消耗
//       ./lc show 428 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地测试 serialize/deserialize 往返；编码字符串格式不限，只需能还原原始 N 叉树。
// 本地输出为方便核对而使用递归括号格式，如 [1[3[5][6]][2][4]]。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() : val(0) {}
    explicit Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _children) : val(_val), children(std::move(_children)) {}
};

inline Node* lc_nary_from_level(std::initializer_list<std::optional<int>> values) {
    if (values.size() == 0) return nullptr;
    auto it = values.begin();
    if (!it->has_value()) return nullptr;
    Node* root = new Node(it->value());
    ++it;
    queue<Node*> q;
    q.push(root);
    if (it != values.end() && !it->has_value()) ++it;
    while (!q.empty() && it != values.end()) {
        Node* parent = q.front();
        q.pop();
        while (it != values.end() && it->has_value()) {
            Node* child = new Node(it->value());
            parent->children.push_back(child);
            q.push(child);
            ++it;
        }
        if (it != values.end() && !it->has_value()) ++it;
    }
    return root;
}

inline std::string lc_nary_canon(Node* node) {
    if (node == nullptr) return "null";
    std::string out = "[" + std::to_string(node->val);
    for (Node* child : node->children) out += lc_nary_canon(child);
    out += "]";
    return out;
}


class Codec {
public:
    // 将 N 叉树编码为字符串（编码格式由你决定）。
    string serialize(Node* root) {
        // TODO(leetcode): 在这里写你的解法
        return "";
    }

    // 将字符串还原为 N 叉树。
    Node* deserialize(string data) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("428. 序列化和反序列化 N 叉树 (Serialize and Deserialize N-ary Tree)");
    suite.add_custom("样例 1", "[1,null,2,3,4,5,null,null,6,7,null,8,null,9,10,null,null,11,null,12,null,13,null,null,14]", "[1[2][3[6][7[11[14]]]][4[8[12]]][5[9[13]][10]]]", []() -> std::string {
        Node* lc_root = lc_nary_from_level({1, std::nullopt, 2, 3, 4, 5, std::nullopt, std::nullopt, 6, 7, std::nullopt, 8, std::nullopt, 9, 10, std::nullopt, std::nullopt, 11, std::nullopt, 12, std::nullopt, 13, std::nullopt, std::nullopt, 14});
        Codec solver;
        Node* lc_decoded = nullptr;
        lc::timed([&] {
            std::string lc_encoded = solver.serialize(lc_root);
            lc_decoded = solver.deserialize(lc_encoded);
        });
        return lc_nary_canon(lc_decoded);
    }, [](const std::string& a, const std::string& e) { return a == e; });
    suite.add_custom("样例 2", "[1,null,3,2,4,null,5,6]", "[1[3[5][6]][2][4]]", []() -> std::string {
        Node* lc_root = lc_nary_from_level({1, std::nullopt, 3, 2, 4, std::nullopt, 5, 6});
        Codec solver;
        Node* lc_decoded = nullptr;
        lc::timed([&] {
            std::string lc_encoded = solver.serialize(lc_root);
            lc_decoded = solver.deserialize(lc_encoded);
        });
        return lc_nary_canon(lc_decoded);
    }, [](const std::string& a, const std::string& e) { return a == e; });
    suite.add_custom("样例 3", "[]", "null", []() -> std::string {
        Node* lc_root = lc_nary_from_level({});
        Codec solver;
        Node* lc_decoded = nullptr;
        lc::timed([&] {
            std::string lc_encoded = solver.serialize(lc_root);
            lc_decoded = solver.deserialize(lc_encoded);
        });
        return lc_nary_canon(lc_decoded);
    }, [](const std::string& a, const std::string& e) { return a == e; });
    return suite.run(argc, argv);
}
