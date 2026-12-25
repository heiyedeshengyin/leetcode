# LeetCode 前 500 题 C++ 刷题工程

在本地写 LeetCode 风格的 `class Solution`（或设计类），一条命令编译运行、自动对比样例，并分析**执行用时**与**峰值内存**。

- 覆盖题号 **1–500**：**483 个可编译 C++ 模板** + **17 个数据库/Shell 说明**（SQL/Shell 题无法用 C++ 实现，保留编号与题面链接）。
- 每道算法题一个独立文件：`problems/<编号>-<slug>/solution.cpp`，文件内包含题目信息、LeetCode 风格签名和自动生成的测试入口。
- 免费题嵌入本地样例：共 **1139 个测试用例**（941 个自动比较 + 198 个手动核对）；其中 **387 个文件自动判题**、**96 个文件只含手动核对用例**。
- 88 道会员题仍生成签名与可运行的输入样例（本地没有官方题面/输出时按手动核对处理）。
- 38 类特殊题型有专门适配：链表、树、图、随机指针、四叉树、N 叉树、嵌套列表、迭代器、编解码器、设计题、交互 API、随机题等。
- 性能分析：`./lc bench <题号>` 会多次运行并给出平均/中位/P95/最小/最大耗时，以及进程峰值 RSS、相对基线增量和当前 RSS。

> 本地数据是 2026-12-24 从力扣中国站公开接口抓取的快照。题面与官方样例的版权归 LeetCode 所有，本工程仅供个人本地刷题使用，请不要重新分发 `data/raw` 中的题面全文。

---

## 1. 快速开始

环境要求：Linux、`g++`（支持 C++17）、`python3`（仅用标准库）。本项目在 g++ 13.3 / Python 3.12 下验证。

```bash
cd /home/wxrd/dsh/workspaces/leetcode

./lc list --difficulty easy --limit 10   # 找题
./lc show 1 --statement                  # 看题面、签名与样例
$EDITOR problems/0001-two-sum/solution.cpp

./lc run 1                               # 编译并跑样例
./lc bench 1 -n 1000                     # 重复 1000 次，统计用时与内存
```

模板里的 `class Solution` 初始是空实现并带 `TODO(leetcode)` 标记，所以第一次 `run` 会编译成功但样例 FAIL，这是正常的。写完代码后直接再次 `./lc run 1` 即可，修改过的源文件会自动重新编译。也可以在题目文件中设置断点后按 **F5** 调试（见 4.7 节）。

想确认环境：

```bash
./lc doctor
./lc stats
```

---

## 2. 目录结构

```text
.
├── lc                         # 主命令（Python 标准库脚本）
├── Makefile                   # make run/bench/build/test 等快捷方式
├── README.md                  # 本文件
├── compile_commands.json      # clangd 编译数据库（483 个 C++ 文件）
├── .vscode/
│   ├── launch.json            # F5 调试配置（gdb / cppdbg，./lc vscode 生成）
│   └── tasks.json             # F5 前编译当前题目的调试版本（同上）
├── include/
│   └── lc.hpp                 # header-only 评测/序列化/计时/内存框架
├── problems/
│   ├── 0001-two-sum/solution.cpp
│   ├── ...
│   ├── 0483-smallest-good-base/solution.cpp
│   └── 0175-combine-two-tables/README.md   # 17 个数据库/Shell 题占位说明
├── data/
│   ├── problems.json          # 500 题归一化数据（题面、签名、元数据、样例）
│   ├── raw/                   # 原始接口缓存
│   └── REPORT.md              # 数据抓取与题型审计报告
├── scripts/
│   ├── fetch_data.py          # 抓取/规范化题库（带缓存、重试、限速）
│   ├── generate.py            # 生成模板、样例测试与特殊题型适配
│   ├── generate_compile_commands.py  # 生成 clangd 编译数据库
│   └── debug_build.py         # F5 调试前编译当前 solution.cpp
├── tests/
│   ├── test_lc.cpp            # lc.hpp 自测
│   ├── mock_solution.cpp      # 模拟题目集成自测
│   ├── README.md              # 框架 API、命令行与自测说明
│   └── VALIDATION.md          # 参考实现验证记录
└── build/                     # 编译产物（可随时 ./lc clean）
```

`problems/` 中每道 C++ 题只有 `solution.cpp`；不需要额外的 `main.cpp`，测试入口就在同一个文件末尾。

---

## 3. 覆盖范围与数据

| 项目 | 数量 | 说明 |
| --- | ---: | --- |
| 题号 1–500 | 500 | 无缺号、无重复；题号 1–500 完整 |
| C++ 算法题模板 | 483 | 全部提供 LeetCode 风格签名并可编译 |
| 数据库题 | 13 | 175/176/177/178/180/181/182/183/184/185/196/197/262，生成 README 说明 |
| Shell 题 | 4 | 192/193/194/195，生成 README 说明 |
| 免费题 | 412 | 其中算法题 395；有中文题面与官方样例 |
| 会员题 | 88 | 本地无题面/官方样例输出；保留签名与输入 |
| 自动判题文件 | 387 | 失败会返回非 0；覆盖大部分普通函数题和部分特殊题 |
| 仅手动核对文件 | 96 | 76 道会员题 + 20 道多解/随机/无法唯一样例的免费题 |
| 测试用例总数 | 1139 | 941 个自动比较（含 10 个自定义 checker）+ 198 个手动核对 |
| 特殊题型处理器 | 38 | 见第 6 节 |

难度分布：全部 500 题为简单 115 / 中等 292 / 困难 93；483 道 C++ 题为简单 107 / 中等 285 / 困难 91。

更细的审计（每个题号的自定义类型、签名来源、示例对齐异常等）见 [`data/REPORT.md`](data/REPORT.md)。

### 为什么不是 500 个 `.cpp`？

题号 1–500 中有 17 道数据库/Shell 题，没有 C++ 函数签名。强行生成 C++ 文件既不能提交也无法本地判题，所以为它们保留 `README.md` 说明和官方链接，其余 483 道逐一生成 C++ 模板。这样题号覆盖是完整的 500/500。

---

## 4. 单题使用流程

### 4.1 找题

```bash
./lc list                       # 全部 500 题
./lc list --difficulty easy     # 简单题
./lc list --tag tree            # 按标签（英文 slug 或名称）筛选
./lc list --search 链表          # 按中英文标题/题号搜索
./lc list --todo                # 还没改动的模板
./lc list --done                # 已经去掉 TODO 标记的模板
```

“已编辑”只是根据文件中是否还含 `TODO(leetcode)` 标记做的粗略判断；如果你保留 TODO 但又写了代码，它仍显示“未动”，不影响运行。

### 4.2 看题

```bash
./lc show 1 --statement         # 题面、样例、签名、链接、文件路径
./lc show 146 --statement
./lc show 170                   # 会员题：可能没有本地题面，会给出链接
./lc path 1                     # 只打印源文件路径，方便编辑器/脚本调用
```

免费题的中文题面已缓存在 `data/problems.json`，可以离线阅读；会员题本地没有题面（这是 LeetCode 接口限制）。

### 4.3 写代码

打开 `problems/0001-two-sum/solution.cpp`，只需修改 `class Solution`（或设计题的类）。测试入口在文件底部，通常无需改动。

例如 `1. 两数之和` 的实现：

```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;
        for (int i = 0; i < (int)nums.size(); ++i) {
            auto it = seen.find(target - nums[i]);
            if (it != seen.end()) return {it->second, i};
            seen[nums[i]] = i;
        }
        return {};
    }
};
```

### 4.4 编译运行与调试

```bash
./lc run 1                      # 编译（如需要）并运行全部本地样例
./lc run 1 --case 2             # 只运行第 2 个样例
./lc run 1 --force              # 强制重新编译
./lc compile 1 --force          # 只编译，不运行
```

`run` 的退出码：全部自动样例通过（手动核对样例外）为 0，否则为 1；编译失败、题号错误等也是非 0。手动核对样例只打印实际输出、不计失败，因此**手动核对文件退出码为 0 并不代表实现正确**。

编译默认使用：

```bash
g++ -std=c++17 -O2 -pipe -I include problems/<...>/solution.cpp -o build/<id>/solution
```

可通过环境变量调整，例如：

```bash
LC_CXXFLAGS="-std=c++20 -O2" ./lc run 1
CXX=clang++ ./lc run 1
LC_CXXFLAGS="-std=c++17 -O1 -g -fsanitize=address,undefined" ./lc run 1
```

使用 sanitizer 或 `-O0` 时，基准用时和内存不再有参考意义。

### 4.5 用时与内存分析

```bash
./lc bench 1 -n 1000            # 每例重复 1000 次，默认预热 min(10, N/10) = 10 次
./lc bench 1 -n 1000 --warmup 20
./lc bench 1                    # 默认 N=100
```

`bench` 输出示例：

```text
[1/3] 样例 1
  平均: 0.0001 ms
  中位: 0.0001 ms
  P95:  0.0001 ms
  最小: 0.0000 ms
  最大: 0.0001 ms
  计时来源: lc::timed

基准汇总: 成功样例 3/3 例
平均单轮耗时（所有成功样例合计，按轮平均）: 0.0002 ms
内存（整个进程峰值，含评测框架，无法逐次精确归因）:
  基线峰值 RSS: 3672 KiB
  结束峰值 RSS: 3768 KiB
  增量: 96 KiB
```

指标说明：

- **执行用时**：默认优先读取 `lc::timed(...)` 记录的求解调用耗时（`steady_clock`，纳秒），不包含输入构造与输出序列化；未使用 `timed` 的测试会回退为整个 lambda 的墙钟时间，输出里会标明"计时来源"。
  - 设计题会在一段 `timed` 中执行完整的构造 + 操作序列，并包含结果收集，因此更接近"端到端"。
  - 少数特殊题（如 `read4`、编解码）会把输入状态重置或编解码步骤一并计入；具体以生成文件里的测试代码为准。
- **基准即多次运行**：每例先预热再重复 N 次，跳过正确性比较。测完请用 `./lc run` 检查正确性。
- **执行用时是本地墙钟时间**：会受 CPU 频率、系统负载和编译选项影响；适合比较自己的两种实现，不等价于 LeetCode 服务器的官方用时/排名。
- **内存**是进程级峰值 RSS（`VmHWM`，兜底 `getrusage`），包含测试框架、输入数据和输出缓冲；输出给出基线、结束时峰值和增量。它在单次进程内不会下降，不能精确归因到某一次分配/某个函数。
- 需要更细内存排查时，可配合 `/usr/bin/time -v`、valgrind massif、heaptrack 等外部工具；本工程保持零依赖。
- 一个用例很快时（亚微秒），N 较小时数值会有抖动；可增大 `-n`，例如 10000。

---

### 4.6 VS Code + clangd（编译数据库）

项目根目录已有 `compile_commands.json`，包含全部 **483 个 C++ 模板**的编译命令，clangd 会从工作区根目录自动读取，用于代码补全、跳转、悬停和诊断：

```json
{
  "directory": "/home/wxrd/dsh/workspaces/leetcode",
  "file": "/home/wxrd/dsh/workspaces/leetcode/problems/0001-two-sum/solution.cpp",
  "arguments": [
    "/usr/bin/x86_64-linux-gnu-g++-13", "-std=c++17", "-O2",
    "-I", "/home/wxrd/dsh/workspaces/leetcode/include",
    "-c", "/home/wxrd/dsh/workspaces/leetcode/problems/0001-two-sum/solution.cpp"
  ]
}
```

使用步骤：

1. 用 VS Code 打开**项目根目录**（`/home/wxrd/dsh/workspaces/leetcode`），不要只打开单个题目子目录。
2. 安装并启用 clangd 扩展（`llvm-vs-code-extensions.vscode-clangd`）。
3. 打开任意 `solution.cpp`，clangd 会自动加载数据库；在输出面板的 clangd 日志中可看到 `Loaded compilation database from .../compile_commands.json`。
4. 如果同时安装了 Microsoft C/C++ 扩展，建议禁用它的 IntelliSense（只保留 clangd），避免两套补全/诊断互相干扰。
5. 首次加载或数据库刚更新后，如未生效，执行 VS Code 的 `clangd: Restart language server`（Clangd: Restart language server）或重新加载窗口。

数据库只影响编辑器体验，**不参与** `./lc run`/`build` 的实际编译；实际编译仍由 `lc` 调用 g++。生成或更新数据库：

```bash
./lc compdb                              # 默认优化版（-O2）；或 make compdb
./lc compdb --debug                       # Debug 版（-O0 -g -fno-omit-frame-pointer）
./lc compdb --debug -o compile_commands.debug.json   # 另存一份 Debug 版
./lc compdb --compiler clang++ --cxxflags "-std=c++20 -O2"
CXX=clang++ LC_CXXFLAGS="-std=c++20 -O2" ./lc compdb
```

- `--debug` 是一个参数预设：使用 `LC_DEBUG_CXXFLAGS`（默认 `-std=c++17 -O0 -g -fno-omit-frame-pointer`），与 F5 调试编译的参数一致。默认仍生成优化版（`LC_CXXFLAGS` 或 `-std=c++17 -O2`）。
- `--debug` 默认写入根目录 `compile_commands.json`（即 clangd 当前读取的文件），会覆盖优化版；恢复优化版执行 `./lc compdb`。想同时保留两份，用 `-o/--output` 指定另一个路径；clangd 默认只自动读取根目录的 `compile_commands.json`，另存的文件需要自行指定/切换。
- `--debug` 与 `--cxxflags` 互斥；`--cxxflags` 用于完全自定义参数。
- 默认编译器为环境变量 `CXX` 或 `g++`；生成时还会追加 `-I <项目>/include`。
- `compile_commands.json` 里的路径是**绝对路径**；移动工作区、重命名目录后需要重新运行 `./lc compdb`。
- `python3 scripts/generate.py` 在生成结束时也会自动刷新该文件；即使只生成单个题，数据库仍覆盖全部 C++ 题。
- 如 clangd 找不到 C++ 标准库头文件，可让 clangd 查询系统 g++：在 clangd 启动参数中加入 `--query-driver=/usr/bin/g++*`（或实际 g++ 路径）。本机 clangd 18.1.3 直接读取数据库即可正常解析，无需额外设置。
- 已实测：`clangd 18.1.3` 加载数据库后，对 1、116、430 等题执行 `clangd --check=...` 均为 **0 errors**。

---

### 4.7 VS Code 按 F5 调试（gdb）

`.vscode/launch.json` + `.vscode/tasks.json` 已经配置好“一键调试当前题目”，它们由 `./lc vscode` 生成；需要重新创建或更新配置时执行：

```bash
./lc vscode            # 生成缺失文件；已存在且内容不同时跳过，避免覆盖你的自定义
./lc vscode --force    # 强制用生成内容覆盖这两个文件（不会改动 settings.json）
```


1. 打开要调试的题目文件，例如 `problems/0001-two-sum/solution.cpp`；
2. 在代码行号左侧点击设置断点（可选，不设断点则直接运行到程序结束）；
3. 按 **F5**（或“运行和调试”面板 → `LC: 调试当前题目 (gdb)` → 绿色启动按钮）。

F5 会自动执行以下流程：

- 运行前置任务 `LC: 构建当前题目（Debug）`，调用 [`scripts/debug_build.py`](scripts/debug_build.py) 编译**当前活动文件**；
- 调试编译参数：`g++ -std=c++17 -O0 -g -fno-omit-frame-pointer -I include`，输出到 `build/debug/problems/<题目目录>/solution`；
- 用 gdb 启动调试程序，工作目录为项目根目录；支持断点、单步（F10/F11）、变量查看、监视、调用栈；
- 程序带 `--case` 参数时可只运行指定样例。默认运行全部本地样例；如想只调某一个样例，把 `.vscode/launch.json` 中的 `"args": []` 改成 `"args": ["--case", "2"]` 即可。

前置条件（本机已满足）：

- VS Code 的 **C/C++ 扩展**（`ms-vscode.cpptools`，提供 `cppdbg` 调试器）和 `gdb`；`clangd` 负责代码补全/跳转，**不负责调试**，两者可以共存。若同时装了 C/C++ 扩展，建议关闭其 IntelliSense，只用它做调试。
- 用 VS Code 打开**项目根目录**，并让当前活动编辑器是某个 `problems/<题目>/solution.cpp`；在其他文件上按 F5 会提示“F5 调试只支持 problems/<题号-slug>/solution.cpp”。
- 当前 `launch.json` 的 `miDebuggerPath` 是 `/usr/bin/gdb`；如果 gdb 在其他位置，修改该项即可。
- 如果你手动修改过 `launch.json`（例如调整个性化 `args`），`./lc vscode` 默认会跳过它，不会覆盖；确实要恢复生成模板时再用 `--force`。`.vscode/settings.json` 始终不会被该命令修改。

其他细节：

- 调试编译与 `./lc run` / `./lc bench` 使用的 `-O2` 构建完全分开，互不影响；调试路径在 `build/debug/`，`./lc clean` 会一起清理。
- `Ctrl+Shift+B` 也可以单独运行“LC: 构建当前题目（Debug）”（不启动调试）。
- 如需更换调试编译器或参数，可在启动 VS Code 时的环境里设置 `CXX`、`LC_DEBUG_CXXFLAGS`，例如 `CXX=clang++ LC_DEBUG_CXXFLAGS="-std=c++20 -O0 -g"`。
- 空模板按 F5 时程序会运行本地测试并报告 FAIL（这是模板未实现时的正常行为）；在 `class Solution` 中设置断点后即可进入你的实现。

---

## 5. 本地判题机制

### 5.1 比较模式

自动判题用 `suite.add` / `suite.add_custom`，默认先解析 JSON 再做语义比较（忽略空白、`1` 与 `1.0` 的数值等价等）：

| 模式 | 行为 |
| --- | --- |
| `Exact` | 结构和值完全相等 |
| `Unordered` | 仅顶层数组按多重集合忽略顺序，元素内部仍有序 |
| `UnorderedDeep` | 任意层数组都按多重集合忽略顺序 |
| `Float` | 数字按绝对/相对容差 1e-5 比较 |

比较模式是在理解题意后手工标注的，例如：

- `15 / 18` 三数/四数之和、`39 / 40 / 77 / 78 / 90 / 216` 组合/子集类以及 `49` 字母异位词分组使用 `UnorderedDeep`（组内顺序也不重要；`254` 为会员题，本地手动核对）；
- `46 / 47` 排列使用 `Unordered`（排列内部顺序有意义，不能深层无序）；
- `1 / 30 / 187 / 260 / 438` 等按题意允许任意顺序；
- `336` 回文对的外层顺序不敏感，但每个 pair 内部的顺序有意义，因此只使用顶层 `Unordered`；
- `4 / 50 / 399 / 480` 以及设计题中的浮点返回值使用 `Float`；
- 多解/随机题（如 `5 / 89 / 108 / 109 / 162 / 166 / 210 / 280 / 324 / 368 / 450 / 451`，以及随机设计题）使用手动核对，避免用示例答案误杀其他合法解。

**本地样例不是完整 LeetCode 评测**：它不覆盖隐藏测试、不验证输入约束、不执行时间/内存限制。通过本地样例是正确性的必要条件，不是充分条件。

### 5.2 手动核对文件

96 个文件只含 `suite.add_manual(...)`（另有 198 个手动核对用例）。普通模式会打印实际输出并标注"手动核对"，不计失败。这些文件包括：

- 76 道会员题：本地没有官方输出；
- 20 道免费题：`5 最长回文子串`、`89 格雷编码`、`108/109 有序数组/链表转二叉搜索树`、`162 寻找峰值`、`166 分数到小数`、`210 课程表 II`、`324 摆动排序 II`、`368 最大整除子集`、`450 删除二叉搜索树中的节点`、`451 根据字符出现频率排序`、`380/381/382/384/398/432/478/497`（随机/多解设计题）、`470 用 Rand7 实现 Rand10`。

这些题请结合题意核对输出，或自行在 `main` 中追加断言。运行输出里 198 个手动核对用例会标为"手动核对"；整体返回 0 只说明没有自动判题失败。

### 5.3 添加自己的测试

每个文件的 `main` 里都可以继续添加 `suite.add`，不需要改 `include/lc.hpp`：

```cpp
suite.add("我的用例", "nums = [1,2,3], target = 4", "[0,2]", []() -> std::string {
    Solution solver;
    vector<int> nums = {1, 2, 3};
    int target = 4;
    auto result = lc::timed([&] { return solver.twoSum(nums, target); });
    return lc::to_json(result);
}, lc::Compare::Unordered);
```

只想执行不比较（特殊格式/随机）：

```cpp
suite.add_manual("观察随机输出", "n = 10", []() -> std::string {
    Solution solver;
    vector<int> out;
    lc::timed([&] { for (int i = 0; i < 10; ++i) out.push_back(solver.rand10()); });
    return lc::to_json(out);
});
```

自定义比较器：

```cpp
suite.add_custom("校验奇偶性", "n = 2", "偶数", []() -> std::string { /* ... */ },
                 [](const std::string& actual, const std::string& expected) {
                     return actual == expected;
                 });
```

`include/lc.hpp` 还提供 `lc::make_list`、`lc::make_tree`、`lc::to_json`、`lc::timed`、`parse_json` 等工具；完整 API 和基准命令行参数见 [`tests/README.md`](tests/README.md)。每个编译出的程序也支持：

```bash
./build/0001/solution --help
./build/0001/solution --case 2
./build/0001/solution --bench=500 --warmup=20
```

---

## 6. 特殊题型与本地输出约定

以下题目不是直接比较函数返回值；生成器使用了专用适配器，或改为手动核对。做题时按题目要求实现即可，测试会自动驱动；若想了解具体驱动方式，看对应 `solution.cpp` 的 `main`。

| 题号 | 本地处理 / 输出约定 |
| --- | --- |
| 26 / 27 / 80 / 443 | 同时检查返回值 k 与原地修改后的有效前缀；输出 `[k, 前缀]`。27 的前缀顺序允许任意；443 的期望压缩串由输入推算，输出 `[k, 压缩串]` |
| 116 / 117 | 补全带 `next` 的 `Node`；输出 `[1,#,2,3,#,...]`，`#` 表示一层结束，并校验 next 关系 |
| 133 | 补全图 `Node`；输出按节点值排序后的邻接表，同时检查是否深拷贝（没有复用原节点） |
| 138 | 补全带 `random` 的 `Node`；输出 `[[val, random下标或null], ...]`，并检查深拷贝 |
| 141 / 142 | 按 `pos` 构造环形链表；141 输出布尔值；142 输出入环节点下标（无环为 `null`） |
| 157 / 158 | 补全 `read4` API；157 输出 `[k, 读取内容]`；158 连续调用并输出每次读取到的字符串数组 |
| 68 | 题面 HTML 抽取会压缩连续空格；本地期望由输入按题目规则重新计算，保留每行空格，自动比较严格文本 |
| 160 | 按 `skipA/skipB` 构造共享尾部；输出交点值（不相交为 `null`），检查返回值确实指向公共节点 |
| 235 / 236 / 285 | 235/236 的 `p,q` 按节点值找到后传入；285 的 `p` 由元数据里的节点值转成 `TreeNode*`；输出节点值或 `null` |
| 237 | 按 `head` 与 `node` 值构造链表，只把待删除节点传给 `deleteNode`；输出删除后的链表 |
| 271 | 自建 `Codec`（encode/decode），使用 5 组往返用例；编码格式任意，只需能还原 |
| 281 / 284 | 补全题目要求的类；284 额外提供了一层 `Iterator` 基类实现（只允许通过基类接口访问） |
| 277 / 278 / 374 | 补全 `knows` / `isBadVersion` / `guess` API；277 的输出由关系矩阵计算 |
| 297 / 449 | `Codec` 的序列化/反序列化往返；输出还原后的树 |
| 339 / 341 / 364 / 385 | 补全 `NestedInteger` 接口；385 输出嵌套 JSON 序列化结果，341 输出迭代器收集的数组 |
| 428 / 431 | N 叉树编解码往返；输出递归括号格式，如 `[1[3[5][6]][2][4]]` |
| 426 | 把 BST 转为排序的循环双向链表；输出中序值数组，并校验 prev/next 与循环关系 |
| 427 | 四叉树层序格式 `[isLeaf,val]` + `null`；内部节点的 `val` 按题意允许任意值，比较时归一化 |
| 429 / 430 | N 叉树层序遍历 / 多级链表扁平化；输入按题目格式构造，430 校验 prev 指针 |
| 470 | 补全 `rand7`；随机输出只做手动核对（示例输出并非可复现序列） |
| 489 | 补全 `Robot` 模拟器；按 `cleanRoom` 实际清洁的格子数判断是否清理完所有可通行格子 |
| 5 / 89 / 108 / 109 / 162 / 166 / 210 / 280 / 324 / 368 / 450 / 451 | 多解 / 多一个合法答案且与示例不唯一（如 5 可返回任意最长回文、450 可返回任意合法 BST）：手动核对 |
| 380 / 381 / 382 / 384 / 398 / 432 / 478 / 497 | 随机或（432）可返回任意 key 的设计题：手动核对 |
| 设计题（其余 33 道） | 自动解析操作序列与参数，构造对象并依次调用方法；输出由构造 `null` 与各方法返回值组成，与官方示例比较 |

> 会员题（带 `paidOnly` 标记）本地无官方输出，其中的自动判题（157/158/271/277/281/285/339/364/426/428/431/489）使用本地按题意推导的期望值；如果与题面有出入，请以官方链接为准并自行调整测试。

---

## 7. 数据、生成器与定制

### 7.1 数据

- 数据源：力扣中国站题库目录 `https://leetcode.cn/api/problems/all/` 与 GraphQL 题目详情；抓取时限制了并发（默认 4）并带缓存、重试。
- 500 题全部有 `metaData`；395 道免费算法题有 C++ 片段与中文题面；88 道会员题的题面和 C++ 片段为 `null`，签名由元数据类型或人工适配得到。
- 395 道免费算法题共解析 943 个官方示例；示例输入取自 `jsonExampleTestcases`，输出取自题面示例（部分中文/英文示例差异已在数据层改用对齐版本）。
- 数据文件中的 `topics[].nameZh` 有 104 个缺失，展示时回退英文标签名；`hints` 仅英文，未在模板中大量展示。

常用命令：

```bash
python3 scripts/fetch_data.py --cache-only    # 只用当前缓存重建 data/problems.json
python3 scripts/fetch_data.py --refresh-catalog --refresh-details   # 重新抓取（注意礼貌限速）
```

抓取脚本的完整选项、审计结论和已知数据缺口见 [`data/REPORT.md`](data/REPORT.md)。

### 7.2 生成器

```bash
python3 scripts/generate.py                  # 补齐不存在的文件（不会覆盖已存在的文件）
python3 scripts/generate.py --only 1-20      # 只处理 1–20（仍然默认不覆盖）
python3 scripts/generate.py --force          # 重新生成并覆盖；会丢弃你写的代码，慎用！
```

- 普通函数题和设计题由 `metaData` + C++ 片段生成模板；38 道特殊题型（文本对齐、链表环、图、随机指针、N 叉树、嵌套列表、迭代器、编解码器、交互 API、随机题、前缀返回等）由 `scripts/generate.py` 中的专用处理器生成。
- 每次成功生成后会自动刷新根目录的 `compile_commands.json`（clangd 编译数据库）；完整重建也可用 `./lc compdb`。
- 生成器的样例/测试依赖 `data/problems.json` 与 `examples` 字段。首次生成后，重新运行生成器默认不会覆盖你已编辑的文件，适合新增题或重新拉取数据后补缺。
- 如果你重新抓取了题面/数据，想同步测试但保留自己的实现，需要手动处理；`--force` 会重置模板和测试，请先备份或用 git 管理 `problems/`。

---

## 8. 常用命令速查

| 命令 | 作用 |
| --- | --- |
| `./lc list` | 列出题目与状态；支持 `--difficulty`、`--tag`、`--search`、`--todo`、`--done`、`--limit`、`--json` |
| `./lc show <id> [--statement]` | 题目信息、签名、本地样例；`--statement` 显示本地题面 |
| `./lc path <id>` | 打印题目文件路径 |
| `./lc run <ids...>` | 编译并运行样例；支持 `1,2`、`1-10`；`--case`、`--force` |
| `./lc bench <id> [-n N] [--warmup M]` | 多次运行并统计用时/内存 |
| `./lc compile <ids...>` | 只编译；可用 `--quiet`、`--force` |
| `./lc build [ids...] [--all] [-j N]` | 并行编译；默认全部 C++ 题；`-j` 默认 min(8, CPU) |
| `./lc test [ids...] [--all] [-j N] [--timeout S] [-v] [-o FILE]` | 批量运行样例测试；默认全部；自动判题分“自动通过/失败”，手动核对文件单列 |
| `./lc stats` | 题库覆盖、难度、测试套件、模板完成情况 |
| `./lc compdb` | 重新生成 clangd 使用的 `compile_commands.json`；可用 `--debug`、`-o/--output`、`--compiler`、`--cxxflags` |
| `./lc vscode` | 生成/更新 `.vscode/launch.json` 与 `.vscode/tasks.json`（F5 调试）；可用 `--force` |
| `./lc clean` | 删除 `build/` |
| `./lc doctor` | 检查编译器、数据、头文件、clangd 数据库 |

Makefile 快捷方式：

```bash
make list
make show ID=1
make run ID=1
make bench ID=1 N=1000
make compile ID=1
make build JOBS=8
make test IDS="1 2 3"
make compdb
make vscode
make clean
```

全部模板编译（约 1–2 分钟，8 并发）：

```bash
./lc build --all -j 8
```

初始空模板下批量运行：

```bash
./lc test --all -j 8 -o /tmp/status.json
```

会得到 387 个自动判题文件失败、96 个手动核对文件显示“手动核对（未自动校验）”；这是预期现象，不代表手动题已完成。

---

## 9. 已验证内容

- 500/500 题数据完整，题号、slug、样例输入已校验；详见 `data/REPORT.md`（`warnings=[]`、`missingIds=[]`）。
- 483/483 个 C++ 模板用 g++ 13.3、`-std=c++17 -O2` 编译通过；用空模板运行全部测试无崩溃/异常。
- 评测框架 `include/lc.hpp` 自带 418 项自测检查及模拟题目集成测试，覆盖 JSON 比较、序列化、计时、异常、基准参数等；见 [`tests/README.md`](tests/README.md)。
- 使用参考实现验证了普通函数题、设计题与特殊题型适配器的判题行为；抽样范围、逐题结果和后续修正记录见 [`tests/VALIDATION.md`](tests/VALIDATION.md)。
- `compile_commands.json` 覆盖 483 个 C++ 模板；clangd 18.1.3 可自动加载并对抽查文件报告 0 errors，详见验证记录。
- F5 调试链路已用 gdb 批量模式验证：调试构建可生成带 `-g` 信息的可执行文件，在 `Solution::twoSum` 断点处能停在对应源码行并查看参数。
- `./lc vscode` 可从零生成 `launch.json`/`tasks.json`，默认保护内容不同的自定义文件，`--force` 可重建；`./lc compdb --debug` 可生成 Debug 参数数据库并已验证 clangd 可加载。

验证是**对本地测试的验证**，不等于让 483 道题都通过了 LeetCode 全量隐藏测试；本项目不提供题解答案，模板仍是待你填写的。

---

## 10. 已知限制

1. **本地样例数量有限**：免费题每个只有官方示例级别的输入（部分题额外构造了边界用例），无法替代 LeetCode 隐藏测试和大规模性能测试。
2. **会员题缺失题面/官方输出**：88 道会员题的链接可能需要会员；其中 12 道由本地按题意推导期望值，其余为手动核对。推导值不保证在所有解释下都与官方一致。
3. **手动核对文件**：96 个文件没有自动断言；`run` 成功不代表实现正确。随机题（如 `470`）的示例输出不可复现，本地 `rand7` 使用固定种子。
4. **特殊判题器的覆盖是有限的**：本工程为常见多解题手工配置了有序/无序/浮点比较；少数题（例如输出任意拓扑序、任意合法方案）改为手动核对。若你发现某个合法实现被本地判为失败，可以修改该文件的 `main` 比较方式（`lc::Compare` 或 `add_custom`），而不是怀疑自己的算法。
5. **性能数字是本地墙钟/RSS**：不等价于 LeetCode 官方用时/内存；内存是进程峰值且含框架。基准模式不做正确性校验。
6. **数据库/Shell 题**：只能看 README 中的题面并去官方链接练习，本地无 C++ 模板。
7. **快照性质**：题目描述、示例和签名来自 2026-12-24 的数据快照，之后 LeetCode 可能更新题面/测试/默认签名。重新抓取可更新数据，但生成器的特殊适配需随题目变化维护。
8. **不要公开再分发题面**：本工作区保存了题面全文以便离线阅读，请仅在个人本地使用。
9. **clangd 编译数据库使用绝对路径**：移动/复制工作区后需运行 `./lc compdb` 重新生成，否则 clangd 可能无法解析头文件或源文件。
10. **F5 调试配置面向本机 Linux + gdb + C/C++ 扩展**：若使用 CodeLLDB 等其他调试器，或 gdb 不在 `/usr/bin/gdb`，需要自行调整 `.vscode/launch.json`。

---

## 11. 常见问题

**Q：`./lc run 1` 编译成功但全部 FAIL？**
A：模板初始是空实现。把 `class Solution` 里的 `TODO` 换成你的代码后再运行。

**Q：改了代码但好像没重新编译？**
A：`lc` 会比较源文件和 `include/lc.hpp` 的修改时间；通常会自动重编译。如仍怀疑缓存，用 `./lc run 1 --force`。

**Q：怎么用 C++20 / ASan / 不开优化？**
A：设置 `LC_CXXFLAGS`，例如 `LC_CXXFLAGS="-std=c++20 -O2" ./lc run 1`；`CXX` 可切换编译器。

**Q：`./lc test --all` 为什么显示 96 个“手动核对”？**
A：这 96 个文件只含手动核对用例，不参与自动断言；`lc test` 会把它们单列为“手动核对（未自动校验）”，退出码仍为 0。请用 `./lc run <id>` 查看实际输出，或补充自己的测试。

**Q：会员题的签名准吗？**
A：大多数由元数据生成并已验证；少数需要人工适配的会员题（157/158/271/277/281/285/426/428/431/489）已做专门处理。会员题没有本地题面，请以官方链接为准。

**Q：不想让 `--force` 覆盖我的代码，如何安全使用生成器？**
A：默认不带 `--force` 时生成器不会覆盖已有的 `solution.cpp`；`--force` 前请先备份或使用 git。`build/` 是编译产物，可放心用 `./lc clean` 删除。

**Q：怎么删除编译缓存？**
A：`./lc clean`，只删除工作区下的 `build/`。
