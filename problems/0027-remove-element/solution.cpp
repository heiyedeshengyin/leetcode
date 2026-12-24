// ============================================================
// LeetCode 27. 移除元素 (Remove Element)
// 难度：简单    标签：数组、双指针
// 链接：https://leetcode.cn/problems/remove-element/
// ============================================================
// 用法：./lc run 27      编译并运行样例
//       ./lc bench 27    分析执行用时与内存消耗
//       ./lc show 27 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 说明：本题按 LeetCode 判题方式检查“返回值 + 原地修改后的有效前缀”。
// 本地输出格式为 [返回值, 有效前缀]；这能同时验证返回值与前缀内容。
// 移除元素后前缀顺序可以改变，因此比较时对前缀排序。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        // TODO(leetcode): 在这里写你的解法
        return 0;
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("27. 移除元素 (Remove Element)");
    suite.add("样例 1", "nums = [3,2,2,3], val = 3", "[2,[2,2]]", []() -> std::string {
        vector<int> nums = {3, 2, 2, 3};
        auto val = 3;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.removeElement(nums, val); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)nums.size()) lc_len = (int)nums.size();
        vector<int> lc_prefix(nums.begin(), nums.begin() + lc_len);
        std::sort(lc_prefix.begin(), lc_prefix.end());
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_prefix) + "]";
    }, lc::Compare::Exact);
    suite.add("样例 2", "nums = [0,1,2,2,3,0,4,2], val = 2", "[5,[0,0,1,3,4]]", []() -> std::string {
        vector<int> nums = {0, 1, 2, 2, 3, 0, 4, 2};
        auto val = 2;
        Solution solver;
        int lc_result = lc::timed([&] { return solver.removeElement(nums, val); });
        int lc_len = lc_result < 0 ? 0 : lc_result;
        if (lc_len > (int)nums.size()) lc_len = (int)nums.size();
        vector<int> lc_prefix(nums.begin(), nums.begin() + lc_len);
        std::sort(lc_prefix.begin(), lc_prefix.end());
        return "[" + std::to_string(lc_result) + "," + lc::to_json(lc_prefix) + "]";
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
