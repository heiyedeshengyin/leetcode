# LeetCode 评测框架 `include/lc.hpp` 说明与自测

本目录对应共享任务 `harness`（Timeline 树 `tree-276a4a1d500a925f`）。

## 文件

| 文件 | 说明 |
| --- | --- |
| `include/lc.hpp` | header-only 评测/序列化/计时/TestSuite 框架（C++17，无第三方依赖，无 `main`） |
| `tests/test_lc.cpp` | 自测：JSON 解析与四种比较模式、`to_json` 全类型、链表/树构造、`timed`、`TestSuite` 正常/基准/异常/参数解析路径 |
| `tests/mock_solution.cpp` | 模拟生成题目文件：`class Solution` + `using namespace std;` + 自动生成风格 `main`，含 list/tree/`vector<ListNode*>`/`vector<TreeNode*>`/Unordered/Float/自定义 checker/manual |
| `tests/README.md` | 本文件 |

题目文件按约定 `#include "../../include/lc.hpp"`，随后可自行 `using namespace std;`。头文件内部不使用 `using namespace std`，不定义 `Solution`、`Node`、`swap`、`main` 等常见名字。

除框架自身所需头文件外，`lc.hpp` 还显式包含了一批常用标准头（`array/bitset/cctype/climits/deque/iterator/list/map/numeric/set/stack/tuple/unordered_map/unordered_set`），因为生成文件只 include `lc.hpp`：例如生成器为题目 133（克隆图）、138（复制带随机指针的链表）生成的辅助代码直接使用 `std::unordered_set` / `std::unordered_map`，题目 116/117/427/428/429/430 的辅助代码使用 `std::queue`；这些均由 `lc.hpp` 提供。这些头文件不会引入全局 `using namespace`。

## 实际 API 清单

### 全局数据结构（LeetCode 通用）

```cpp
struct ListNode {
    int val;
    ListNode *next;
    ListNode();                         // val=0, next=nullptr
    ListNode(int x);
    ListNode(int x, ListNode *next);
};

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode();                         // val=0, left=right=nullptr
    TreeNode(int x);
    TreeNode(int x, TreeNode *left, TreeNode *right);
};
```

自定义 `Node`（如带 `random`、`children` 的节点）由各题目文件自行定义，不放入头文件。

### `namespace lc`：链表/树构造与释放

```cpp
ListNode* make_list(std::initializer_list<int> values);            // 空 -> nullptr
TreeNode* make_tree(std::initializer_list<std::optional<int>> values);
// LeetCode 层序，nullopt 表示空位，末尾多余的 null 自动忽略；空/首元素空 -> nullptr
void free_list(ListNode* head);                                    // 可选的内存释放
void free_tree(TreeNode* root);                                    // 迭代释放，避免深递归
```

### `to_json`（紧凑 JSON，无多余空白）

```cpp
std::string to_json(bool);
std::string to_json(char);                    // JSON 单字符字符串，如 "a"
std::string to_json(const char*);             // nullptr -> null
std::string to_json(const std::string&);
std::string to_json(std::nullptr_t);          // -> null
template <typename T> std::string to_json(T); // 整型（含 size_t/unsigned/long long，排除 bool 与 char）
template <typename T> std::string to_json(T); // 浮点（float/double/long double）
std::string to_json(const ListNode*);         // 值数组；空/空指针 -> []
std::string to_json(const TreeNode*);         // 层序；内部空位 null，尾部 null 裁剪；空树 -> []
std::string to_json(const std::vector<ListNode*>&);  // 显式重载（题目 23 等）
std::string to_json(const std::vector<TreeNode*>&);  // 显式重载（题目 95 等）
template <typename T> std::string to_json(const std::vector<T>&);  // 任意嵌套
std::string to_json(const std::vector<bool>&);
template <typename T> std::string to_json(const std::optional<T>&); // nullopt -> null（扩展，设计类常用）
std::string to_json(const JsonValue&);        // 已解析 JSON 的紧凑重序列化（数字保留原字面量）
```

序列化细节：

- `char` / `vector<char>` 的元素序列化为单字符 JSON 字符串，例如 `vector<char>{'a','b'}` -> `["a","b"]`。
- `string` / `char` 正确转义 `"`、`\`、`\b\f\n\r\t` 及 `< 0x20` 控制字符（`\u00XX`）；非 ASCII 字节原样输出（UTF-8）。
- 浮点输出 15 位有效数字（`std::to_chars(..., general, 15)`），`-0` 归一为 `0`；`NaN/Inf` 输出 `null`（JSON 无对应字面量）。
- 整型按十进制全精度输出（`long long` / `unsigned long long` 最大最小值均正确）。
- `TreeNode*` 使用 BFS：每访问一个非空节点就入队左右孩子（可为空），最后裁剪尾部 `null`；例如 `[1,null,2,3]` 可精确往返。
- `to_json(std::vector<ListNode*>)`、`to_json(std::vector<TreeNode*>)` 为显式非模板重载，空数组 `[]`，元素为 `nullptr` 时按指针序列化为 `[]`。
- 缺失的 `vector<std::pair<...>>`、`std::map`、`std::array`、C 数组等未提供；规范未要求。

### JSON 值与比较

```cpp
struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolean = false;
    std::string text;        // Number: 原始数字字面量；String: 解码后的字符串
    std::vector<JsonValue> array;
    std::vector<std::pair<std::string, JsonValue>> object;
};

enum class Compare { Exact, Unordered, UnorderedDeep, Float };

bool parse_json(const std::string& text, JsonValue& out); // 成功 true；失败 false 且不修改 out
bool is_valid_json(const std::string& text);
bool json_values_equal(const JsonValue& actual, const JsonValue& expected,
                       Compare mode = Compare::Exact, double tol = 1e-5);

bool json_equal(const std::string& actual, const std::string& expected,
                Compare mode = Compare::Exact, double tol = 1e-5);
bool unordered_equal(const std::string& actual, const std::string& expected);
bool unordered_deep_equal(const std::string& actual, const std::string& expected);
bool float_equal(const std::string& actual, const std::string& expected, double tol = 1e-5);
```

- 生成器要求的 `json_equal(actual, expected, mode)`、`unordered_equal`、`unordered_deep_equal`、`float_equal` 均存在；`json_equal` 额外带默认 `tol` 参数，3 参调用完全兼容。
- `json_equal` / 自由比较函数不打印、不抛异常；任一输入为空串或不是合法 JSON 时返回 `false`（空期望也判为不相等，按规范）。
- `TestSuite` 在失败时打印截断后的实际/期望并给出原因提示（期望为空、期望/实际非 JSON 等）。
- 解析器为严格递归下降（RFC 8259 语法）：拒绝前导零、`+1`、`.5`、`1.`、`1e`、尾随垃圾、单引号、未转义控制字符、非法转义、孤立代理项等；支持 `\uXXXX` 与代理对转 UTF-8；空白仅 `空格/\t/\n/\r`；最大嵌套深度 512。对象键顺序不影响比较；重复键按多重集合对处理（罕见）。
- `Exact`：结构一致；数组有序；对象键顺序无关；数字按数值比较（`1` 与 `1.0`、`1e2` 与 `100`、`-0` 与 `0` 等价）；字符串按解码后内容比较（`"\u4f60"` 与 `"你"` 等价）。
- `Unordered`：仅顶层数组按**多重集合**忽略顺序（`[1,1,2]` ≠ `[1,2,2]`）；元素内部仍按 `Exact`；非顶层数组/非数组时等价于 `Exact`。采用规范化键排序匹配，避免大数组 O(n²)。
- `UnorderedDeep`：任意层数组均按多重集合忽略顺序；对象键顺序始终无关。
- `Float`：结构按 `Exact`（数组有序、对象键无关），数字（整数与浮点均）按绝对 + 相对容差：
  `|a-b| <= tol + tol * max(|a|, |b|)`，默认 `tol = 1e-5`；`tol <= 0` 或 NaN 时按 0 处理；非有限值不参与容差（同号无穷相等，NaN 不等）。
- 精确数值比较：整数字面量之间按十进制规范化精确比较；带小数点/指数的数字用 `long double` 解析后比较（x86-64 80 位 `long double` 可精确表示 64 位整数）。

### 计时 API

```cpp
template <typename F>
auto timed(F&& f) -> decltype(std::forward<F>(f)()); // 返回 f() 的结果；f 返回 void 时也可用

long long last_timed_ns(); // 最近一次最外层 timed 的纳秒耗时；无记录返回 -1
void reset_timing();       // 清空记录（TestSuite 每例调用前自动调用）
```

- `steady_clock` 纳秒计时，状态为 `thread_local`；`timed` 可嵌套，**仅最外层记录总耗时**，内层不写入；嵌套调用结束后读取 `last_timed_ns()` 仍是 -1，直到最外层 timed 结束。
- `callable` 抛异常时：RAII 保证嵌套深度恢复、最外层已耗时仍被记录，异常继续向外传播（TestSuite 捕获并打印 `ERROR`）。
- 连续多次顶层 `timed` 调用，后一次覆盖前一次记录；TestSuite 每例调用 `reset_timing()`。
- 生成器只包裹一次求解调用；输入构造、`to_json` 放在 timer 外。若题目未使用 `timed`，TestSuite 回退为整段测试 lambda 的 wall time。

### `TestSuite`

```cpp
class TestSuite {
public:
    explicit TestSuite(std::string title);

    // 参数顺序固定：name, input, expected, fn, compare
    void add(std::string name, std::string input, std::string expected,
             std::function<std::string()> fn, Compare compare = Compare::Exact);

    // 参数顺序固定：name, input, expected, fn, checker
    void add_custom(std::string name, std::string input, std::string expected,
                    std::function<std::string()> fn,
                    std::function<bool(const std::string&, const std::string&)> checker);

    // 新增：手动核对（name, input, fn）
    void add_manual(std::string name, std::string input,
                    std::function<std::string()> fn);

    int run(int argc, char** argv);
    int run(); // 便捷重载，等价 run(0, nullptr)
};
```

生成器 main 用法：

```cpp
int main(int argc, char** argv) {
    lc::TestSuite suite("1. Two Sum");
    suite.add("example 1", "[2,7,11,15], 9", "[0,1]", []() -> std::string {
        Solution solver;
        std::vector<int> nums = {2, 7, 11, 15};
        int target = 9;
        auto result = lc::timed([&] { return solver.twoSum(nums, target); });
        return lc::to_json(result);
    });
    suite.add_custom("custom", input, expected, fn, checker);
    suite.add_manual("manual", input, fn);
    return suite.run(argc, argv);
}
```

## 命令行选项与行为

支持形式：

```text
<程序>                                  普通模式：逐例运行并校验
<程序> --case N | --case=N              只运行第 N 例（1 起始）
<程序> --bench | --bench=N | --bench N  基准模式，每例 N 次，默认 100
<程序> --warmup=M | --warmup M          预热次数，默认 min(10, max(1, N/10))
<程序> -h | --help                      帮助（优先于其他参数，退出码 0）
```

- 次数解析：严格非负十进制整数；`--bench` 要求 `1..1000000`，`--warmup` 允许 `0..1000000`，`--case` 要求 `1..1000000`。非法值（`abc`、空、`0`、负数、小数、`1e3`、超上限等）打印中文错误 + 用法到 stderr，退出码 **2**。
- `--bench N`：仅当下一参数不以 `-` 开头时才作为 N；因此 `--bench --warmup=0` 表示默认 100 次、0 预热。`--bench` 后跟非数字非选项（如 `--bench foo`）会报错；`--bench -1` 会走到未知选项报错。
- 未知选项/位置参数/`--` 后带参数：报错，退出码 2。`--case` 超出样例数：报错，退出码 2。
- `--case` 在普通与基准模式均有效；显示编号仍为 `[原序号/总样例数]`，汇总按本次实际运行数统计。
- 普通模式：
  - 每例输出 `[i/n] 名称  状态  求解用时 X.XXX ms`，状态为 `PASS` / `FAIL` / `ERROR` / `手动核对`。
  - PASS/FAIL/手动核对打印 `输入`、`实际`（PASS/FAIL 还打印 `期望`）；ERROR 打印 `输入` 与 `异常`。
  - 每例 `求解用时` 优先取最外层 `timed` 记录，否则取整段 lambda wall time；ERROR 打印整段耗时。
  - FAIL 时给出说明（比较模式、空期望、非 JSON 等）；大文本预览上限 500 字节（按 UTF-8 边界回退），超出追加 `...（已截断，原长 N 字节）`。
  - 汇总：`汇总: 共 N 例（通过 a，失败 b，异常 c，手动核对 d）`、`总用时`（套件 wall，含输出）、用例执行合计、求解用时合计；全部无失败/异常时 `结果: 全部通过`（含手动核对时提示“其中 d 例已标注手动核对”），退出码 0；否则 `未全部通过`，退出码 1。手动核对成功例不计入失败也不影响退出码；若手动核对 lambda 抛异常则按 ERROR 计，普通模式退出码 1。
  - 没有样例：提示并退出 0。
- 手动核对样例（`add_manual`）：普通模式只运行、打印实际输出并标注 `手动核对`，不比较、不计失败；基准模式与普通样例一样参与预热/计时/统计，输出带 `（手动核对）`，汇总单独给出 `手动核对: m 例（成功 x 例）`。
- 基准模式：
  - 输出 `说明: 每例运行 N 次，预热 W 次；仅统计求解时间...；跳过正确性比较。`
  - 每例先预热 W 次（丢弃结果），再运行 N 次；每次取 `timed` 记录（若调用）否则整段 lambda wall time；报告 `平均`、`中位`、`P95`、`最小`、`最大`（单位 ms，4 位小数）及 `计时来源: lc::timed` / `整段 lambda`（混合时给出比例）。
  - 中位：奇数取中间，偶数取中间两数平均；P95 采用 nearest-rank（第 `ceil(0.95*n)` 个排序样本）；平均与汇总用 `long double` 累加。
  - 汇总：`基准汇总: 成功样例 s/总 M 例（异常 e 例）`、手动核对计数、`平均单轮耗时（所有成功样例合计，按轮平均）`（所有成功样例每次样本之和 ÷ N）、`基准阶段总耗时`、内存、`提示: 基准模式跳过正确性比较，请用 lc run 检查正确性。`
  - 输出不匹配不会失败；测试 lambda 抛异常时该例标 `ERROR`（注明预热/运行第几次），跳过其剩余迭代与统计，其余样例继续。只要至少有一例成功退出 0；所有被选样例均异常退出 1；无样例退出 0。所有异常样例也会报告并继续处理后续样例。
  - 每例结束的 `计时来源` 中，混合情况（部分迭代用 timed）会显示 `lc::timed k/n，其余为整段 lambda`。
- 内存输出：
  ```text
  内存（整个进程峰值，含评测框架，无法逐次精确归因）:
    基线峰值 RSS: A KiB
    结束峰值 RSS: B KiB
    增量: C KiB
    当前 RSS: 基线 ... KiB，结束 ... KiB（参考）
  ```
  - 基线在基准循环（含预热）开始前读取，结束值在所有样例运行完后读取；增量为 `结束峰值 - 基线峰值`（负值按 0）。
  - Linux 来源：`/proc/self/status` 的 `VmHWM`（峰值）与 `VmRSS`（当前）；读取失败时回退 `getrusage(RUSAGE_SELF).ru_maxrss`（单位 KiB，此时当前 RSS 也用峰值近似）。
  - Windows 来源：`GetProcessMemoryInfo` 的 `PeakWorkingSetSize` / `WorkingSetSize`，由 `include/lc_platform_win.cpp` 提供，换算为 KiB。标题仍沿用“峰值 RSS”以保持输出格式一致，但实际语义是进程工作集（Working Set），与 Linux RSS 口径不同。API 失败时对应字段为 `-1` 并显示“不可用”。
  - 其他平台显示“不可用”。
  - 是**整个进程**的峰值，包含框架、用例存储、输出缓冲/序列化等，无法逐次归因到单个样例。
- 颜色：仅在 stdout 为 tty 时使用 ANSI（绿 PASS/结果、红 FAIL/ERROR、黄 手动核对/部分异常）；设置 `LC_NO_COLOR=1`（或非空 `NO_COLOR`）禁用；`LC_NO_COLOR=0` 视为未禁用。管道/重定向无颜色。Windows 使用 `_isatty(_fileno(stdout))` 检测并用 `SetConsoleMode(ENABLE_VIRTUAL_TERMINAL_PROCESSING)` 启用 ANSI；控制台不支持 VT 时不输出颜色。
- 退出码汇总：0 成功/全部通过/基准完成（或基准部分异常但至少一例成功）；1 普通模式有 FAIL/ERROR、基准模式所有样例异常；2 参数/用法错误或 `--case` 越界。

## 自测命令与结果

Linux 环境：Ubuntu 24.04，g++ 13.3.0，`-std=c++17`。

```bash
# 1) 自测（421 项检查）
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/test_lc.cpp -o /tmp/lc_selftest
/tmp/lc_selftest

# 2) 模拟生成文件：普通模式（10 PASS + 1 手动核对，退出 0）
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/mock_solution.cpp -o /tmp/lc_mock
/tmp/lc_mock

# 3) 模拟生成文件：基准模式（11/11 成功，退出 0；内存段包含基线/结束/增量）
/tmp/lc_mock --bench=50 --warmup=3

# 4) 其他路径
/tmp/lc_mock --case 3
/tmp/lc_mock --bench 20 --case 5
/tmp/lc_mock --help
```

Windows/MSVC 环境：Windows 11 x64，MSVC 14.52（Visual Studio 18.13.2），`/std:c++17 /O2 /EHsc /utf-8`。在“Developer PowerShell for VS”或先执行 `vcvars64.bat` 的环境中，自测命令为：

```bat
if not exist build\msvc-x64 mkdir build\msvc-x64
cl /nologo /std:c++17 /O2 /EHsc /utf-8 /c include\lc_platform_win.cpp /Fo:build\msvc-x64\lc_platform_win.obj
cl /nologo /std:c++17 /O2 /EHsc /utf-8 /I include tests\test_lc.cpp build\msvc-x64\lc_platform_win.obj /Fe:build\msvc-x64\lc_selftest.exe /Fo:build\msvc-x64\lc_selftest.obj
build\msvc-x64\lc_selftest.exe
cl /nologo /std:c++17 /O2 /EHsc /utf-8 /I include tests\mock_solution.cpp build\msvc-x64\lc_platform_win.obj /Fe:build\msvc-x64\lc_mock.exe /Fo:build\msvc-x64\lc_mock.obj
build\msvc-x64\lc_mock.exe
build\msvc-x64\lc_mock.exe --bench=50 --warmup=3
```

Windows 下无需手动执行上面的编译命令时，日常开发直接使用 `lc.cmd` 即可；它会按需自动初始化 MSVC 并编译平台支持文件。编译测试程序时必须带上 `lc_platform_win.cpp`（或预先编译的 `.obj`），否则 Windows 工作集与终端检测函数会链接失败。

实测结果：

- `tests/test_lc.cpp`：在原有 418 项基础上新增 3 项平台内存快照检查，共 **421 项检查**；Windows/MSVC 实测 **421 项检查，失败 0 项，退出码 0**。Windows 兼容改动后在 Linux 上复核（g++ 13.3 与 clang++ 18.1.3）：同样 **421 项检查，失败 0 项，退出码 0**；`-Wall -Wextra -Wpedantic -Wshadow` 无警告。
- `tests/mock_solution.cpp` 普通模式：共 11 例，通过 10，失败 0，异常 0，手动核对 1，退出码 0。
- `tests/mock_solution.cpp --bench=50 --warmup=3`：成功样例 11/11，手动核对 1 例（成功 1 例），退出码 0；输出含 `平均/中位/P95/最小/最大`、`计时来源`、`基准汇总`、`平均单轮耗时`、`基准阶段总耗时`、`基线峰值 RSS`、`结束峰值 RSS`、`增量`、`lc run` 提示。Windows/MSVC 下同样通过，内存段给出工作集 KiB 数值。
- 两翻译单元同时包含 `lc.hpp` 链接运行通过（无重复符号）；Linux 上 `-fsanitize=address,undefined`（含 LeakSanitizer）运行自测与 mock 无报错、无泄漏报告。
- Linux pty 下验证：未禁用时输出 ANSI 颜色；`LC_NO_COLOR=1` 时无 ANSI。Windows 下实测：在真实控制台宿主中 `tty=1`、`ENABLE_VIRTUAL_TERMINAL_PROCESSING` 启用成功、`colors_enabled=1` 且输出包含 ANSI 序列；stdout 连接到管道时 `tty=0`、不启用颜色。非 VT 控制台回退为无色。
- 自测覆盖：`to_json` 各标量/char/string/转义、浮点精度与 `-0`/NaN/Inf、嵌套 vector、`vector<bool>`、`vector<char>`、`vector<ListNode*>`、`vector<TreeNode*>`、`optional`、`make_list`/`make_tree`（含尾部 null、内部空位、空树、深树）、JSON 合法/非法语法、Unicode/代理对、四种 Compare 模式、空期望/非 JSON、大数组无序比较（4000 元素）、`timed` 的 void/非 void/嵌套/异常/重置、TestSuite 的 PASS/FAIL/ERROR/手动核对、`--case`、`--bench` 各写法与默认预热、`--warmup`、异常样例、纯异常退出码、参数错误、帮助、颜色禁用、输出截断、`timed` vs 整段 lambda 计时来源。

## 与生成器 / `lc` 脚本对齐（只读核对）

已只读检查 `scripts/generate.py` 与根目录 `lc` 脚本（未修改它们）：

- 生成器实际引用的 `lc::` 符号仅有 `lc::Compare`、`lc::TestSuite`、`lc::make_list`、`lc::make_tree`、`lc::timed`、`lc::to_json`；`suite.add`、`suite.add_custom`、`suite.add_manual` 的参数顺序与头文件签名一致（`add_custom` 仅在 116/117 使用，传 `checker(a, e)`）。
- 生成器映射的输出/输入类型（`int`、`vector<int>`、`vector<vector<int>>`、`string`、`vector<string>`、`vector<vector<string>>`、`char`、`vector<char>`、`vector<vector<char>>`、`bool`、`double`、`vector<double>`、`TreeNode*`、`vector<TreeNode*>`、`ListNode*`、`vector<ListNode*>`）全部被 `to_json` 覆盖；生成文件只 include `../../include/lc.hpp` 并 `using namespace std;`。
- 生成器为 133/138 的辅助代码使用 `std::unordered_set` / `std::unordered_map`，为 116/117/427/428/429/558 等使用 `std::queue`，为 138/429 等使用 `std::optional` / `std::pair` / `std::move` / `std::sort` / `std::to_string`；以上标准头均已由 `lc.hpp` 显式包含，生成文件无需额外 include。
- `lc run` 调用二进制时传入 `--case N`（可选）；`lc bench` 传入 `--bench=N` 与可选的 `--warmup=M`，均在支持范围内。若需其他二进制参数（如 `--help`），Linux 直接运行 `build/<id>/solution`，Windows 直接运行 `build\msvc-x64\<id>\solution.exe`。
- 集成备注：`lc bench` 未显式传 `--warmup` 时不会拼参数，二进制按规范默认 `min(10, max(1, N/10))`；`lc` 脚本帮助文字已同步为同一默认值。
- 全量生成编译核对（只写 `/tmp/gen_test`，未改工作区其他文件）：用 `generate_one` 生成全部 500 题，得到 483 个 C++ 文件；用 `g++ -std=c++17 -O2 -Iinclude` 并行编译，**462 个通过，21 个失败**。失败全部来自生成器/题目模板自身，头文件侧无编译失败；已把具体位置与修复建议报告给 lead：
  - 26/27/80：生成的 lambda 缺少 `Solution solver;`（`generate_prefix_*` 的 `call_code` 前未加入）。
  - 443：`chars` 被声明两次，且同样缺少 `Solution solver;`。
  - 138：`cpp_pairs.append(... + "}}")` 多一个 `}`（改为 `"}"`）。
  - 339/364：`generate_nested_sum` 把值表达式 `vector<NestedInteger>{...}` 直接当类型前缀写成 `... lc_nested_tmp;`；应为 `vector<NestedInteger> lc_nested_tmp = {...};`。
  - 155/170/208/211/225/232/295/352/355/359/362/380/381/432：设计题无参构造生成 `Class solver();`（most vexing parse）；无构造参数时应生成 `Class solver;`。

## 已知限制 / 与规范的说明

1. **编译环境**：使用 C++17 的浮点 `std::from_chars` / `std::to_chars`（locale 无关）。Linux 已验证 g++ 13.3（Ubuntu 24.04）；较旧的 libstdc++（例如 GCC 10 及更早）可能缺少浮点重载而无法编译。Windows 已验证 MSVC 14.52（Visual Studio 18.13.2，x64），构建脚本使用 `/std:c++17`。头文件为方便只 include `lc.hpp` 的生成文件/解法额外包含常用标准容器头（见上）；若解法使用未包含的标准库设施（如 `std::random`、`std::regex`、`std::thread`），需在题目文件顶部自行 `#include`。
2. **浮点序列化精度**：按规范采用 15 位有效数字，不保证所有 `double` 最短往返；需要容差比较时用 `Compare::Float` / `float_equal`，或自定义 checker。非有限值（NaN/Inf）输出 `null`。
3. **数值精确比较**：整数之间精确；带小数/指数的数字经 `long double` 解析，超出其有效位数的十进制差异无法区分；极大整数与带小数点写法之间存在同样的精度边界（LeetCode 常规范围不受影响）。Linux x86-64 g++ 的 `long double` 为 80 位，MSVC 的 `long double` 与 `double` 同为 64 位，因此极高位数的非整数比较在两端可能不同；需要容差时请用 `Compare::Float`。
4. **JSON 解析**：最大嵌套深度 512；不严格校验原始 UTF-8 字节（按字节透传），`\uXXXX` 与代理对会校验并转 UTF-8；允许重复对象键（按多重集合对处理，`Float` 下重复键匹配为贪心）。
5. **比较模式**：`Float` 的数组仍保持顺序（结构按 `Exact`），仅数字使用容差；没有 `Unordered` + `Float` 组合枚举，若特殊判题需要，可用公开的 `parse_json` / `json_values_equal` 或自定义 checker 自行组合。`Exact` 下对象键顺序始终忽略（JSON 语义）。
6. **空期望**：按规范，`expected` 为空串一律判为不相等（自由函数直接返回 false，TestSuite 打印提示）；需要只检查输出时使用 `add_manual`。
7. **基准计数上限**：`--bench` / `--warmup` / `--case` 上限 1,000,000（防止一次性分配过大样本数组导致 OOM）；`--bench=0` 拒绝。
8. **基准统计**：抛异常的样例不进入平均值/单轮汇总；`平均单轮耗时` 使用所有成功样例的每次样本之和除以 N（等价的每轮所有成功用例合计平均）。P95 为 nearest-rank；基准总耗时包含预热但不含结果打印。
9. **内存**：进程级峰值，含框架/用例/输出缓冲；基线为预热前峰值，结束为所有样例后峰值。Linux 使用 RSS（回退 `ru_maxrss` 时“当前 RSS”也近似为峰值）；Windows 使用工作集与峰值工作集。其他平台显示不可用。
10. **手动核对异常**：`add_manual` 的成功例不影响退出码；若其 lambda 抛异常，普通模式按 ERROR 计并退出 1，基准模式按异常样例规则处理（全部异常才退出 1）。这是对“主动核对不计失败”的合理解释：异常属于框架错误而非人工核对结果。
11. **链表/树序列化**：假设结构无环；不检测环（有环会死循环）。`to_json` 不释放节点；自动生成的 main 可不释放（进程结束回收），需要时用 `free_list` / `free_tree`（注意共享子树不要重复释放）。`make_tree` 忽略排队节点耗尽后多余的尾部值。
12. **计时**：`timed` 嵌套仅记录最外层总耗时，内层不覆盖；连续多个顶层 `timed` 以最后一次为准（TestSuite 每例自动 reset）。线程局部存储，跨线程调用不会汇入主线程记录，此时 TestSuite 回退为整段 lambda wall time。
13. **`Unordered` 比较实现**：使用规范化键排序，复杂度约 O(n log n)；字符串键含长度前缀，数字规范化（整数值统一为十进制整数，非整数用 `long double` 可往返格式），避免 O(n²)。
14. **输出**：普通模式会打印输入/实际/期望预览（各上限 500 字节），大输出已截断；PASS 也打印实际/期望，便于人工核查。颜色仅在 tty 生效。
15. **未提供**：`std::pair` / `std::map` / `std::array` / C 数组的 `to_json`、`Swap` 等题目辅助函数、JSON 格式化美化输出；规范未要求。`lc.hpp` 不定义 `Solution`/`Node`。
16. **Stdout 捕获注意**：颜色判断依赖进程真实 stdout 的终端检测（POSIX 为 `isatty(1)`，Windows 为 `_isatty(_fileno(stdout))`），在测试中用 `cout.rdbuf` 重定向时仍可能按 tty 着色；自测通过设置 `LC_NO_COLOR=1` 保证确定性。实际 `lc run` 管道输出默认无颜色。

## Windows/MSVC 验证记录

环境：Windows 11 x64，Visual Studio 18.13.2 / MSVC 14.52，cl 19.52，Python 3.13.17；在普通 PowerShell/CMD（未预先运行 `vcvars64.bat`）中执行 `lc.cmd`。

- `lc.cmd doctor` 自动找到 Visual Studio 安装下的 `vcvars64.bat` 与 `cl.exe`，退出码 0。
- 评测框架自测 421 项检查、失败 0；模拟题普通模式通过 10 例 + 手动核对 1 例；基准模式输出含工作集 KiB 数值。
- `lc.cmd build --all -j 16 --force`：成功 483、新编译 483、失败 0，忽略 17 个非 C++ 题。
- `lc.cmd test --all -j 16 -o build\test-status.json`：自动通过 0、手动核对 96、失败 387（均为空模板 TODO 的自动判题）、编译错误 0、超时 0、错误 0、跳过 17；这是当前题库的预期基线。
- 缓存：修改题解源文件、`include/lc.hpp`、`LC_CXXFLAGS` 时分别触发重编译；第二次相同条件下报告“已是最新”；恢复原时间戳/参数后缓存命中。
- 并发与平台支持文件缓存：临时副本中两个进程同时执行 `build 1 --force` / `build 2 --force`，3 轮均双方退出 0；两个进程同时 `build 1 --force`，2 轮均双方退出 0。修改 `lc_platform_win.cpp` 后 `build 1 2 --quiet` 会把两个 exe 都重编译；只改内容并把 mtime 恢复原值后同样会把两个 exe 都重编译。
- 架构与工具链：从 `VsDevCmd.bat` 默认的 x86 开发者环境启动时，`doctor` 会自动改用 `vcvars64.bat` 和 `Hostx64\x64\cl.exe`；`LC_TOOLCHAIN=gcc` 在 Windows 上会给出“仅支持 MSVC x64”的可读错误。
- 控制台编码：在真实控制台宿主中，运行 `lc.cmd run 1` 与直接 `python lc run 1` 时，子进程看到的代码页都是 65001，返回后恢复原代码页 936。Windows Terminal + PowerShell 7.6.11 中实际运行 `.\lc.cmd run 1` 显示了全部 3 个样例并保留在屏幕上，不再清屏；切换代码页使用 Win32 `SetConsoleOutputCP`，没有调用会触发 ConPTY 清屏的 `chcp.com`。
- 路径与错误：复制最小项目到 `...\LC 测试 dir\leetcode copy`（含空格与中文）后 `lc.cmd run 1 --force` 可编译运行、`compdb` 可生成路径正确的条目、破坏源码会返回非 0 并给出 `error C...` 和“编译命令”、`clean` 只删 `build/`、无效 `LC_VCVARS` 会无 traceback 地报告缺失的 `vcvars64.bat` 配置问题。
- 编译数据库：`lc.cmd compdb` 生成 483 条 `cl.exe` 参数；`--debug` 生成 `/Od /Zi` 版本；自定义带引号参数可解析为单个参数。Visual Studio 自带 clangd 22.1.3 对第 1、116、430 题 `--check` 均 0 errors。
- 调试产物：`scripts/debug_build.py` 生成 `build\msvc-x64\debug\problems\0001-two-sum\solution.exe`、`solution.pdb`；`dumpbin /headers` 显示 RSDS 调试目录指向该 PDB，`llvm-pdbutil` 可读取 PDB。直接在 Windows Terminal/PowerShell 运行调试版 exe 时中文与颜色正常：程序入口在附着控制台时把 CP 从 936 切到 65001，并在 `suite.run` 返回后恢复 936；没有控制台时不切换。VS Code 界面按 F5 的交互式断点未在本次自动化中验证。
- 参数解析：`/FI"C:\Program Files\foo bar\x.h" /O2` 被解析为两个参数（首个带引号标志不再丢失/拆坏），`/DLC_TEXT="hello world"` 保持为单个参数。
