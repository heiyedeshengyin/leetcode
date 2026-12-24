// ============================================================
// LeetCode 355. 设计推特 (Design Twitter)
// 难度：中等    标签：设计、哈希表、链表、堆（优先队列）
// 链接：https://leetcode.cn/problems/design-twitter/
// ============================================================
// 用法：./lc run 355      编译并运行样例
//       ./lc bench 355    分析执行用时与内存消耗
//       ./lc show 355 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;
class Twitter {
public:
    Twitter() {
        // TODO(leetcode): 在这里写你的解法
    }

    void postTweet(int userId, int tweetId) {
        // TODO(leetcode): 在这里写你的解法
    }

    vector<int> getNewsFeed(int userId) {
        // TODO(leetcode): 在这里写你的解法
        return {};
    }

    void follow(int followerId, int followeeId) {
        // TODO(leetcode): 在这里写你的解法
    }

    void unfollow(int followerId, int followeeId) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的设计题测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("355. 设计推特 (Design Twitter)");
    suite.add("样例 1", "[\"Twitter\", \"postTweet\", \"getNewsFeed\", \"follow\", \"postTweet\", \"getNewsFeed\", \"unfollow\", \"getNewsFeed\"]\n[[], [1, 5], [1], [1, 2], [2, 6], [1], [1, 2], [1]]", "[null,null,[5],null,null,[6,5],null,[5]]", []() -> std::string {
        std::string lc_out = "[";
        bool lc_first = true;
        auto lc_append = [&](const std::string& piece) {
            if (!lc_first) lc_out += ",";
            lc_first = false;
            lc_out += piece;
        };
        lc::timed([&] {
            Twitter solver;
            lc_append("null");
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 5;
                solver.postTweet(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.getNewsFeed(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 2;
                solver.follow(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 2;
                auto lc_arg_1 = 6;
                solver.postTweet(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.getNewsFeed(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
            {
                auto lc_arg_0 = 1;
                auto lc_arg_1 = 2;
                solver.unfollow(lc_arg_0, lc_arg_1);
                lc_append("null");
            }
            {
                auto lc_arg_0 = 1;
                auto lc_value = solver.getNewsFeed(lc_arg_0);
                lc_append(lc::to_json(lc_value));
            }
        });
        lc_out += "]";
        return lc_out;
    }, lc::Compare::Exact);
    return suite.run(argc, argv);
}
