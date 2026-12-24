// tests/mock_solution.cpp - 模拟自动生成题目文件（含 class Solution + TestSuite main）
//
// 运行：
//   g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/mock_solution.cpp -o /tmp/lc_mock
//   /tmp/lc_mock                 # 普通模式：校验 10 个 PASS + 1 个手动核对
//   /tmp/lc_mock --bench=200     # 基准模式：每例 200 次，默认预热 10 次
//   /tmp/lc_mock --bench 50 --case 3
#include "../include/lc.hpp"

#include <algorithm>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int> &nums, int target) {
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
                if (nums[i] + nums[j] == target) return {i, j};
            }
        }
        return {};
    }

    void reverseString(vector<char> &s) {
        for (int i = 0, j = static_cast<int>(s.size()) - 1; i < j; ++i, --j) {
            const char tmp = s[i];
            s[i] = s[j];
            s[j] = tmp;
        }
    }

    double oneThird() { return 1.0 / 3.0; }

    ListNode *reverseList(ListNode *head) {
        ListNode *previous = nullptr;
        while (head != nullptr) {
            ListNode *next = head->next;
            head->next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

    vector<ListNode *> reverseEach(vector<ListNode *> &lists) {
        for (ListNode *&head : lists) head = reverseList(head);
        return lists;
    }

    int maxDepth(TreeNode *root) {
        if (root == nullptr) return 0;
        return 1 + std::max(maxDepth(root->left), maxDepth(root->right));
    }

    // 题目 95 风格：返回多棵独立树（元素互不共享，便于释放）。
    vector<TreeNode *> sampleTrees() {
        return {new TreeNode(1, nullptr, new TreeNode(2)),
                new TreeNode(2, new TreeNode(1), nullptr)};
    }
};

int main(int argc, char **argv) {
    lc::TestSuite suite("1. Two Sum / mock generated file");

    suite.add("example 1", "[2,7,11,15], 9", "[0,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {2, 7, 11, 15};
        int target = 9;
        auto result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(result);
    });

    suite.add("example 2 (unordered)", "[3,2,4], 6", "[2,1]", []() -> std::string {
        Solution solver;
        vector<int> nums = {3, 2, 4};
        int target = 6;
        auto result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(result);
    }, lc::Compare::Unordered);

    suite.add_custom("example 3 (custom checker)", "[3,3], 6", "[1,0]",
                     []() -> std::string {
                         Solution solver;
                         vector<int> nums = {3, 3};
                         int target = 6;
                         auto result = lc::timed([&] { return solver.twoSum(nums, target); });
                         return lc::to_json(result);
                     },
                     [](const std::string &actual, const std::string &expected) {
                         return lc::unordered_equal(actual, expected);
                     });

    suite.add("reverse string (void + timed)", "[\"h\",\"e\",\"l\",\"l\",\"o\"]",
              "[\"o\",\"l\",\"l\",\"e\",\"h\"]", []() -> std::string {
        Solution solver;
        vector<char> s = {'h', 'e', 'l', 'l', 'o'};
        lc::timed([&] { solver.reverseString(s); });
        return lc::to_json(s);
    });

    suite.add("float average (Compare::Float)", "1/3", "0.333333", []() -> std::string {
        Solution solver;
        double result = 0.0;
        lc::timed([&] { result = solver.oneThird(); });
        return lc::to_json(result);
    }, lc::Compare::Float);

    suite.add("reverse list (ListNode*)", "[1,2,3,4,5]", "[5,4,3,2,1]", []() -> std::string {
        Solution solver;
        ListNode *head = lc::make_list({1, 2, 3, 4, 5});
        auto result = lc::timed([&] { return solver.reverseList(head); });
        const std::string output = lc::to_json(result);
        lc::free_list(result);
        return output;
    });

    suite.add("max depth (TreeNode*)", "[3,9,20,null,null,15,7]", "3", []() -> std::string {
        Solution solver;
        TreeNode *root = lc::make_tree({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
        auto result = lc::timed([&] { return solver.maxDepth(root); });
        lc::free_tree(root);
        return lc::to_json(result);
    });

    suite.add("max depth empty tree", "[]", "0", []() -> std::string {
        Solution solver;
        TreeNode *root = lc::make_tree({});
        auto result = lc::timed([&] { return solver.maxDepth(root); });
        lc::free_tree(root);
        return lc::to_json(result);
    });

    suite.add("vector<ListNode*> (problem 23 style)", "[[1,2,3],[4,5]]", "[[3,2,1],[5,4]]",
              []() -> std::string {
        Solution solver;
        vector<ListNode *> lists = {lc::make_list({1, 2, 3}), lc::make_list({4, 5})};
        auto result = lc::timed([&] { return solver.reverseEach(lists); });
        const std::string output = lc::to_json(result);
        for (ListNode *node : result) lc::free_list(node);
        return output;
    });

    suite.add("vector<TreeNode*> (problem 95 style)", "n=2", "[[1,null,2],[2,1]]",
              []() -> std::string {
        Solution solver;
        auto result = lc::timed([&] { return solver.sampleTrees(); });
        const std::string output = lc::to_json(result);
        for (TreeNode *node : result) lc::free_tree(node);
        return output;
    });

    suite.add_manual("manual check: random-ish two sum", "seed=2024", []() -> std::string {
        Solution solver;
        vector<int> nums = {11, 2, 15, 7};
        int target = 9;
        auto result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(result);
    });

    return suite.run(argc, argv);
}
