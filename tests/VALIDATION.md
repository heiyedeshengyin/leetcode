# 验证记录

验证日期：2026-12-24（Asia/Shanghai）。环境：Linux、g++ 13.3.0、Python 3.12.3。

本文件记录**测试工程本身**的验证，包括编译、空模板运行、评测框架自测，以及用正确参考实现抽查判题逻辑。验证副本都在 `/tmp` 下进行，没有把参考实现写入工作区。

## 1. 生成与编译

```bash
python3 scripts/generate.py --quiet --force
./lc build --all -j 8 --quiet
```

结果：

- 生成 500 个题目目录：483 个 `solution.cpp` + 17 个数据库/Shell 的 `README.md`，失败 0。
- 483/483 个 C++ 模板编译通过，失败 0；`-j 8` 用时约 106 秒。
- 编译选项：`g++ -std=c++17 -O2 -pipe -I include ...`。

## 2. 空模板运行

```bash
./lc test --all -j 8 --timeout 20 -o /tmp/test_final.json
```

结果：

```text
共 500 题：自动通过 0，手动核对 96（未自动校验），失败 387，编译错误 0，超时 0，错误 0，跳过 17，用时 0.2s
```

- **387 个自动判题文件在空模板下全部失败**：说明自动测试确实调用了实现并用期望值做了比较，不存在“空实现自动通过”的自动题。
- **96 个手动核对文件**：只打印输出、不做断言；空模板也返回成功，这是 `add_manual` 的设计行为，已在 README 中明确警告。
- 17 个数据库/Shell 题被跳过，无编译错误、无运行时异常、无超时。
- 模板文件数：1139 个用例 = 931 个 `suite.add` + 10 个 `suite.add_custom` + 198 个 `suite.add_manual`。

## 3. 评测框架自测

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/test_lc.cpp -o /tmp/lc_selftest && /tmp/lc_selftest
g++ -std=c++17 -O2 -Iinclude tests/mock_solution.cpp -o /tmp/lc_mock && /tmp/lc_mock
```

结果：

- `tests/test_lc.cpp`：**418 项检查**（2026-12-24 改动前版本；新增 3 项平台内存快照检查后当前为 421 项），失败 0 项，退出码 0。
- `tests/mock_solution.cpp`：11 个样例，10 PASS + 1 手动核对，失败 0；基准模式 11/11 成功，输出包含平均/中位/P95/最小/最大、内存基线/结束/增量。

覆盖点包括：JSON 解析与四种比较模式、`to_json` 各类型与转义、链表/树构造与序列化、`timed` 的 void/非 void/异常、TestSuite 的 PASS/FAIL/ERROR/手动核对、`--case`、`--bench`、`--warmup`、参数错误与退出码。详见 [`README.md`](README.md)。

## 4. 参考实现验证

为确认“正确实现能通过、测试期望/输入构造/比较模式合理”，在临时副本中保留生成的测试 `main`，只把 `class Solution`（或设计类）替换成正确参考实现，再用与 `./lc run` 相同的编译参数编译运行。共覆盖 **129 道不同题目**：

- 38 道特殊题型处理器；
- 58 道普通函数题（抽样覆盖各输入/输出类型、原地修改、任意顺序、浮点）；
- 33 道设计题（全部 `isDesign` 且非特殊处理器的设计题）。

### 4.1 特殊题型（38 题）

- 自动判题通过（37）：26, 27, 68, 80, 116, 117, 133, 138, 141, 142, 157, 158, 160, 235, 236, 237, 271, 277, 278, 281, 284, 285, 297, 339, 341, 364, 374, 385, 426, 427, 428, 429, 430, 431, 443, 449, 489。
- 仅手动核对（1）：470。参考实现 200 次调用输出均在 `[1,10]` 内，频次范围合理；示例随机序列不做逐项比较。
- 额外复验：`26/27/80` 的前缀顺序、`285` 的节点值签名适配、`430` 的 3 组多级链表、`489` 按起点 BFS 可达格数统计，均通过参考实现。
- 可选 271（encode/decode 往返）5/5 PASS，281（ZigzagIterator）6/6 PASS；空模板下 271 为 0/5、281 为 1/6（空输入用例本就期望 `[]`）。

验证中发现并修复的问题：

1. **116/117 期望值错误**：`[1,#,...]` 不是严格 JSON，解析失败后回退成 `"[]"`；改为直接使用题面示例的原始输出，并逐层校验 `next` 链。
2. **427 四叉树**：补齐 LeetCode 层序格式中叶子节点的 4 个 `null` 槽位；内部节点的 `val` 按题意可以任意，统一归一化为 `[0,0]` 后比较。
3. **26/27/80**：原先把前缀排序后再比较；现在只有 27 允许乱序，26/80 严格按原顺序检查。
4. **489**：期望改为从起点 BFS 可达的开放格数，避免不连通房间的误判。
5. **430**：增加硬编码样例结构与输入的显式断言，数据变化时生成器会报错而不是悄悄生成错误测试。
6. **138/339/364/443 等编译问题**：修复了 pair 字面量括号、NestedInteger vector 初始化、443 重复声明/缺少 solver、设计题无参构造 most vexing parse 等问题；最终 483/483 编译通过。

### 4.2 普通函数题（抽样 59 题）

覆盖 ID：1, 2, 3, 4, 5, 7, 9, 13, 14, 15, 17, 18, 20, 22, 23, 24, 31, 36, 37, 39, 46, 48, 49, 50, 56, 68, 73, 75, 78, 88, 93, 94, 95, 99, 102, 108, 109, 114, 143, 186, 189, 206, 215, 228, 240, 257, 283, 289, 336, 344, 347, 399, 442, 448, 480, 500，以及 210、280、324。

结果：

- 自动判题：正确参考实现全部通过；68 在修复后期望由输入按题意计算，复验 3/3 PASS。
- 原地修改题：31, 37, 48, 73, 75, 88, 99, 114, 143, 186, 189, 283, 289, 344 均验证了**修改后的参数/树/链表**，而不是误比较返回值。
- 链表/树：2, 23, 24, 94, 95（`vector<TreeNode*>`）, 99, 102, 114, 143, 206 等均验证序列化/比较正常。
- 浮点：4, 50, 399（`double[]`）, 480（`double[]`）走 `Float`；探针确认在 1e-5 容差内通过、明显错误值失败。
- 任意顺序探针：
  - 1, 17, 22, 46, 93, 257, 336, 347, 442, 448 的外层反转通过；
  - 15, 39, 78 的**内层数组反转**通过（修复了 `UnorderedDeep` 判断顺序后验证）；
  - 46 缺失排列、93 重复地址、336 翻转每个 pair、442/448 重复元素等错误探针失败；
  - 336 pair 内部顺序仍按题意严格检查，不做深层无序。
- 多解题：5（任意最长回文，如 `"aba"`/`"bab"`）、450（删除 BST 节点有多种合法结构）改为手动核对，避免误杀；229 若出现多个多数元素，允许任意顺序。
- 手动文件 108/109/210/280/324（及 186）均能运行、输出形式合理；空模板下不会误报自动通过（它们本来就只有手动核对）。

### 4.3 设计题（33 题）

覆盖 ID：146, 155, 170, 173, 208, 211, 225, 232, 244, 251, 288, 295, 303, 304, 307, 308, 346, 348, 352, 353, 355, 359, 362, 379, 380, 381, 382, 384, 398, 432, 460, 478, 497。

结果：

- **14 道自动判题全部 PASS**：146, 155, 173, 208, 211, 225, 232, 295, 303, 304, 307, 352, 355, 460。
  - 操作序列、构造参数、C-only 参数过滤（303/304/307/308）、TreeNode/ListNode 构造（173/382）、`null` 返回收集、double 比较（295）均正常。
  - 空模板下这 14 题全部 FAIL，区分度正常。
- **19 道手动核对输出语义正确**：170, 244, 251, 288, 308, 346, 348, 353, 359, 362, 379, 380, 381, 382, 384, 398, 432, 478, 497。
  - 会员题按官方样例语义核对（170/244/251/288/308/346/348/353/359/362/379）。
  - 随机/不唯一题逐一核对值域与语义：380/381（getRandom ∈ 当前集合）、382（∈ 链表值）、384（排列 + reset）、398（∈ 目标索引）、432（最大/最小 key 合法）、478（圆内）、497（矩形内）。
  - 432 因并列时允许返回任意 key，当前从自动比较改为手动核对。
- 空模板下手动设计题同样只显示“手动核对（未自动校验）”，不参与失败计数。

### 4.4 发现并修复的通用问题

| 问题 | 处理 |
| --- | --- |
| 68 文本左右对齐：HTML 抽取压缩连续空格，期望输出错误 | 生成器改为按输入重新计算每行，严格比较空格；同时修正 `data/problems.json` 中该题示例展示（见 `data/REPORT.md` §11） |
| 116/117 非 JSON 输出导致期望回退为 `[]` | 直接使用题面原始 output |
| 427 四叉树缺少 null 槽位、内部 val 比较过严 | 补齐 null 槽位；内部 val 归一化 |
| `UnorderedDeep` 被 `Unordered` 抢先判断 | 调整判断顺序；15/18/39/40/49/77/78/90/216 均正确使用深层无序 |
| 5 最长回文、450 删除 BST 节点存在多个合法答案 | 改为手动核对 |
| 229 多数元素 II 可能返回多个元素 | 顶层无序比较 |
| 26/80 前缀被错误地排序比较 | 只有 27 允许乱序 |
| `data/problems.json` 的 slug 一度被 topic 覆盖 | 数据抓取阶段已修复，并有 1/2/146/208/480/500 锚点断言 |
| 空设计题无参构造 `Class solver();` 被解析成函数声明 | 改为 `Class solver;` |
| 443 重复声明变量/缺 solver、138 pair 括号、339/364 初始化 | 已修复并复验 |

### 4.5 clangd 编译数据库验证

```bash
./lc compdb
clangd --check=problems/0001-two-sum/solution.cpp
clangd --check=problems/0116-populating-next-right-pointers-in-each-node/solution.cpp
clangd --check=problems/0430-flatten-a-multilevel-doubly-linked-list/solution.cpp
```

结果：

- `compile_commands.json`：**483 条**，与 483 个 `solution.cpp` 一一对应，无重复、无缺失；17 个非 C++ 题目不包含在内。
- 每条记录包含 `directory`、`file`、`arguments` 三个字段；参数为 `g++ -std=c++17 -O2 -I include -c <file>`（编译器为解析后的绝对路径）。
- clangd 18.1.3 日志确认 `Loaded compilation database from .../compile_commands.json`；题 1、116、430 三个不同复杂度的模板均为 **All checks completed, 0 errors**，退出码 0。
- `./lc compdb`、`make compdb` 均可重新生成；`python3 scripts/generate.py` 在生成结束后自动刷新该文件。
- `./lc doctor` 会显示数据库条目数、clangd 可执行文件位置。
- `./lc compdb --debug`：生成 483 条，参数为 `-std=c++17 -O0 -g -fno-omit-frame-pointer -I include`，无 `-O2`；clangd 仍能加载并报告 0 errors；之后执行 `./lc compdb` 可恢复默认 `-O2` 数据库（sha256 与修改前一致）。
- `./lc compdb --debug -o /tmp/compile_commands.debug.json`：可另存 Debug 版而不覆盖根目录默认库；`--debug` 与 `--cxxflags` 同时使用会以参数错误退出（退出码 2）。

### 4.6 F5 调试链路验证

```bash
python3 scripts/debug_build.py problems/0001-two-sum/solution.cpp
gdb -q -batch -ex 'break Solution::twoSum' -ex 'run' -ex 'bt 3' -ex 'info args' \
    build/debug/problems/0001-two-sum/solution
```

结果：

- `.vscode/launch.json`、`.vscode/tasks.json` 均为合法 JSON；`preLaunchTask` 与任务标签 `LC: 构建当前题目（Debug）` 一致。
- 调试构建脚本按当前 `problems/<题目>/solution.cpp` 输出到 `build/debug/problems/<题目>/solution`，与 `launch.json` 中 `${workspaceFolder}/build/debug/${relativeFileDirname}/solution` 的路径规则一致。
- 调试编译参数为 `-std=c++17 -O0 -g -fno-omit-frame-pointer -I include`；调试文件与 `-O2` 的 `lc` 构建分离。
- gdb 在 `Solution::twoSum` 的源码第 17 行命中断点，`bt` 显示 `main → lambda → lc::timed → Solution::twoSum`，`info args` 能读到 `nums = {2,7,11,15}`、`target = 9`，说明调试符号和源码行映射正常。
- 未在图形界面中自动点击 F5（终端环境无法驱动 VS Code UI）；验证的是 F5 实际依赖的编译任务、路径解析和 gdb 启动/断点链路。
- 新增 `./lc vscode`：删除 `.vscode/launch.json`、`.vscode/tasks.json` 后可从零生成，生成结果与仓库内文件逐字节一致；修改其中一个文件后默认命令会跳过并提示，`--force` 可恢复到生成版本；`.vscode/settings.json` 内容保持不变。`make vscode` 复用同一命令。

## 5. 验证的边界

- 参考实现测试的是**本地样例**和少量探针，不等价于 LeetCode 全部隐藏用例、时间限制和大规模性能测试。
- 129/483 道题有独立参考实现验证；其余 354 道自动/手动文件主要通过统一生成逻辑、编译、空模板区分度和针对性静态审计覆盖。同类输入输出模式的缺陷通常会在这 129 道抽样中暴露，但不能保证 100% 穷尽。
- 96 个手动核对文件没有自动断言；空模板也会显示“通过（手动核对）”，请以实际输出为准。
- 随机题只验证值域/语义，不验证长期分布均匀性。
- 本工程未联网对照 LeetCode 在线判题器；本地样例来自题面快照，若之后题面/判题规则变化，应刷新数据并复核。

## 6. 复现验证的命令

```bash
# 数据与生成
python3 scripts/fetch_data.py --cache-only
python3 scripts/generate.py --force

# 编译
./lc build --all -j 8

# clangd 编译数据库（生成后自动更新，也可单独重建）
./lc compdb
./lc compdb --debug -o /tmp/compile_commands.debug.json
clangd --check=problems/0001-two-sum/solution.cpp

# 生成/刷新 VS Code F5 调试配置
./lc vscode

# 空模板运行（预期：自动通过 0，手动核对 96，失败 387，跳过 17）
./lc test --all -j 8 --timeout 20

# 框架自测
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/test_lc.cpp -o /tmp/lc_selftest && /tmp/lc_selftest
g++ -std=c++17 -O2 -Iinclude tests/mock_solution.cpp -o /tmp/lc_mock && /tmp/lc_mock

# 单题做题（以 1 为例）
./lc run 1
./lc bench 1 -n 1000
```
