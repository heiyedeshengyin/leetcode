// ============================================================
// LeetCode 427. 建立四叉树 (Construct Quad Tree)
// 难度：中等    标签：树、数组、分治、矩阵
// 链接：https://leetcode.cn/problems/construct-quad-tree/
// ============================================================
// 用法：./lc run 427      编译并运行样例
//       ./lc bench 427    分析执行用时与内存消耗
//       ./lc show 427 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本地按 LeetCode 的层序格式输出四叉树（[isLeaf,val] 与 null），再与官方样例比较。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() : val(false), isLeaf(false), topLeft(nullptr), topRight(nullptr), bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf)
        : val(_val), isLeaf(_isLeaf), topLeft(nullptr), topRight(nullptr), bottomLeft(nullptr), bottomRight(nullptr) {}
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight)
        : val(_val), isLeaf(_isLeaf), topLeft(_topLeft), topRight(_topRight), bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
};


class Solution {
public:
    Node* construct(vector<vector<int>>& grid) {
        // TODO(leetcode): 在这里写你的解法
        return nullptr;
    }
};


inline std::string lc_quad_serialize(Node* root) {
    if (root == nullptr) return "[]";
    vector<std::string> tokens;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        if (cur == nullptr) {
            tokens.emplace_back("null");
            continue;
        }
        if (cur->isLeaf) tokens.push_back(std::string("[1,") + (cur->val ? "1" : "0") + "]");
        else tokens.emplace_back("[0,0]");
        // LeetCode 的四叉树层序格式会为每个节点保留 4 个子节点槽位；
        // 叶子节点的 4 个槽位都是 null（尾部 null 最后统一裁剪）。
        if (cur->isLeaf) {
            q.push(nullptr);
            q.push(nullptr);
            q.push(nullptr);
            q.push(nullptr);
        } else {
            q.push(cur->topLeft);
            q.push(cur->topRight);
            q.push(cur->bottomLeft);
            q.push(cur->bottomRight);
        }
    }
    while (!tokens.empty() && tokens.back() == "null") tokens.pop_back();
    std::string out = "[";
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) out += ",";
        out += tokens[i];
    }
    out += "]";
    return out;
}

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("427. 建立四叉树 (Construct Quad Tree)");
    suite.add("样例 1", "grid = [[0,1],[1,0]]", "[[0,0],[1,0],[1,1],[1,1],[1,0]]", []() -> std::string {
        vector<vector<int>> lc_grid = {{0, 1}, {1, 0}};
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.construct(lc_grid); });
        return lc_quad_serialize(lc_result);
    });
    suite.add("样例 2", "grid = [[1,1,1,1,0,0,0,0],[1,1,1,1,0,0,0,0],[1,1,1,1,1,1,1,1],[1,1,1,1,1,1,1,1],[1,1,1,1,0,0,0,0],[1,1,1,1,0,0,0,0],[1,1,1,1,0,0,0,0],[1,1,1,1,0,0,0,0]]", "[[0,0],[1,1],[0,0],[1,1],[1,0],null,null,null,null,[1,0],[1,0],[1,1],[1,1]]", []() -> std::string {
        vector<vector<int>> lc_grid = {{1, 1, 1, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0}};
        Solution solver;
        Node* lc_result = lc::timed([&] { return solver.construct(lc_grid); });
        return lc_quad_serialize(lc_result);
    });
    return suite.run(argc, argv);
}
