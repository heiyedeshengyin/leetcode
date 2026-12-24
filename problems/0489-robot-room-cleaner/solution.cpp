// ============================================================
// LeetCode 489. 扫地机器人 (Robot Room Cleaner)
// 难度：困难    标签：回溯、交互
// 链接：https://leetcode.cn/problems/robot-room-cleaner/
// ============================================================
// 用法：./lc run 489      编译并运行样例
//       ./lc bench 489    分析执行用时与内存消耗
//       ./lc show 489 --statement   查看本地题面
// 在下面的 class 中实现你的解法；文件末尾的测试入口通常无需修改。
// 会员题：本地没有完整题面，请通过上面的链接查看（可能需要会员）。
// 说明：会员题；本地按题意实现 Robot 模拟器（0=墙，1=可通行且未清洁，2=已清洁）。
// 本地输出为本次 cleanRoom 调用中机器人实际清洁过的格子数；全部可通行格子都被清洁才算通过。
// 机器人初始朝上；cleanRoom 可以通过 Robot 的 move/turnLeft/turnRight/clean 接口完成搜索。
// ============================================================
#include "../../include/lc.hpp"

using namespace std;

// 本地补全扫地机器人 API；与 LeetCode 的 Robot 接口一致。
class Robot {
public:
    vector<vector<int>> room;
    int row;
    int col;
    int dir;
    int cleaned = 0;

    Robot(const vector<vector<int>>& room_, int row_, int col_)
        : room(room_), row(row_), col(col_), dir(0) {}

    bool move() {
        static const int dr[4] = {-1, 0, 1, 0};
        static const int dc[4] = {0, 1, 0, -1};
        int nr = row + dr[dir];
        int nc = col + dc[dir];
        if (nr < 0 || nc < 0 || nr >= (int)room.size() || nc >= (int)room[0].size()) return false;
        if (room[nr][nc] == 0) return false;
        row = nr;
        col = nc;
        return true;
    }
    void turnLeft() { dir = (dir + 3) % 4; }
    void turnRight() { dir = (dir + 1) % 4; }
    void clean() {
        if (room[row][col] == 1) {
            room[row][col] = 2;
            ++cleaned;
        }
    }
};


class Solution {
public:
    void cleanRoom(Robot& robot) {
        // TODO(leetcode): 在这里写你的解法
    }
};

// ============================================================
// 自动生成的样例测试（通常无需修改；可自行在 main 中添加 suite.add）
// ============================================================
int main(int argc, char** argv) {
    lc::TestSuite suite("489. 扫地机器人 (Robot Room Cleaner)");
    suite.add("样例 1", "[[1,1,1,1,1,0,1,1],[1,1,1,1,1,0,1,1],[1,0,1,1,1,1,1,1],[0,0,0,1,0,0,0,0],[1,1,1,1,1,1,1,1]]\n1\n3", "30", []() -> std::string {
        vector<vector<int>> lc_room = {{1, 1, 1, 1, 1, 0, 1, 1}, {1, 1, 1, 1, 1, 0, 1, 1}, {1, 0, 1, 1, 1, 1, 1, 1}, {0, 0, 0, 1, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1, 1, 1}};
        Robot lc_robot(lc_room, 1, 3);
        Solution solver;
        lc::timed([&] { solver.cleanRoom(lc_robot); });
        return lc::to_json(lc_robot.cleaned);
    });
    suite.add("样例 2", "[[1]]\n0\n0", "1", []() -> std::string {
        vector<vector<int>> lc_room = {{1}};
        Robot lc_robot(lc_room, 0, 0);
        Solution solver;
        lc::timed([&] { solver.cleanRoom(lc_robot); });
        return lc::to_json(lc_robot.cleaned);
    });
    return suite.run(argc, argv);
}
