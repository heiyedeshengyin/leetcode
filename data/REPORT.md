# LeetCode 中国站 1–500 题数据抓取与题型审计报告

- 任务树：`tree-276a4a1d500a925f`；本报告对应 `data` 下的 `data-api` / `data-audit`。
- 数据范围：题号 `1–500`，数据源为力扣中国站（`leetcode.cn`）。
- 本次生成时间：`2026-12-24T02:42:03Z`（北京时间 10:42）。
- 产物：`scripts/fetch_data.py`、`data/raw/`（原始缓存）、`data/problems.json`（500 题归一化数据）、`data/REPORT.md`（本报告）。

## 0. 结论摘要

| 指标 | 结果 |
|---|---|
| 题号 1–500 覆盖 | **500/500**，无缺号、无重复（`id` 为 int，`slug` 唯一 500 个） |
| 难度（Easy / Medium / Hard） | 115 / 292 / 93 |
| 题型（Algorithms / Database / Shell） | 483 / 13 / 4 |
| 有 C++ 代码片段 | **395** |
| 无 C++ 代码片段 | **105** = 88 会员题 + 17 数据库/Shell 题（无重叠） |
| 会员题 | **88** 题；`content` 与 `codeSnippets` 均为 `null` |
| 设计题（class 构造/多方法/Codec 等） | **41** 题（免费 26、会员 15） |
| 函数题（算法题且非设计题） | **442** 题（免费 369、会员 73） |
| `metaData` | 500 题全部存在；无缺失、无 JSON 解析失败 |
| 签名可得（cpp 或 metaData） | 483 题；`signatureReliable=true` 473 题，不可靠 10 题 |
| 免费题中文题面 | 412/412 有 `translatedContent`；全部 500 题有 `translatedTitle` |
| 内容示例解析 | 395 道免费算法题全部解析并标记可靠；共 943 个示例 |
| 示例与官方样例输入完全对齐 | **391/395**；1 题顺序不同、1 题数量不同、2 题内容本身不同 |
| `exampleTestcases` 与 `jsonExampleTestcases` | **500/500** 满足 `exampleTestcases == "\n".join(jsonExampleTestcases)`；500/500 满足 `sampleTestCase == jsonExampleTestcases[0]` |
| `questionId` | 500 个均为整数（来自完整目录）；490 题等于前端题号，10 题为内部 ID 偏移 |

一句话结论：**500 题齐全、结构完整，可直接驱动 C++ 代码生成；主要风险集中在 88 道会员题没有题面/样例输出、10 道会员题的 `metaData` 不是可用函数签名、41 道设计题与 Node/NestedInteger 等自定义结构需要专门适配，以及 21 道题的中文示例与官方样例输入不一致（已改用对齐的英文示例并标注来源）。**

## 1. 交付物与复现

```text
scripts/fetch_data.py          抓取、缓存、归一化、校验的唯一入口
data/raw/catalog.json          完整 GET https://leetcode.cn/api/problems/all/ 原始响应（1,754,653 字节，4540 题）
data/raw/questions/0001.json   每题一个 GraphQL 响应缓存文件，共 500 个（约 3.6 MB）
data/raw/failures.json         仅在有失败时写入；本次无失败，文件不存在
data/problems.json             归一化结果（4,768,751 字节；500 题）
data/REPORT.md                 本报告
```

常用命令（脚本以自身位置定位仓库根目录，可从任意目录运行）：

```bash
python3 scripts/fetch_data.py                 # 只抓缺失项；全部命中缓存时只请求一次目录
python3 scripts/fetch_data.py --cache-only    # 完全离线：只读缓存、重新归一化
python3 scripts/fetch_data.py --refresh-catalog
python3 scripts/fetch_data.py --refresh-details
python3 scripts/fetch_data.py --stale-days 7
```

实现要点：

- 目录与详情都落盘；每题响应写入后立即 `atomic replace`，中断后可断点续抓。
- 并发上限强制为 **4**（`--workers 5` 直接报错）；每个请求前有随机礼貌延迟（默认 0.2s 基准）。
- 每个请求最多 4 次尝试，指数退避 1.5s 起、上限 30s，并尊重 `Retry-After`；失败记录到 `data/raw/failures.json`，下次自动重试。
- GraphQL 返回 `question=null`、网络错误、HTTP 错误、非 JSON/反爬 HTML 页面都会被识别；反爬页面会给出明确报错，不会把 HTML 当成数据。
- 归一化阶段有完整性校验与锚点断言：`#1=two-sum`、`#2=add-two-numbers`、`#146=lru-cache`、`#208=implement-trie-prefix-tree`、`#480=sliding-window-median`、`#500=keyboard-row`；并检查 `id` 为 int、`slug` 唯一且格式合法、`jsonExampleTestcases` 为字符串列表、`examples` 元素含非空 input/output、`paidOnly` 题没有 content 等。
- 不完整时只写 `data/problems.partial.json` 并以非 0 退出；只有 500 题齐全才写 `data/problems.json`（`--allow-missing` 可显式允许不完整写正式文件，但退出码仍为 1）。

本次运行的实际情况：

- 目录 API 与 GraphQL 在 10:33 左右一度被阿里云反爬 HTML 挑战页拦截（HTTP 200、`text/html`、8KB 左右）；10:38 恢复，`data/raw/catalog.json` 已保存完整原始响应。
- 500 道题的详情缓存来自 lead 先前已完成的 GraphQL 探针（`/tmp/lead_probe/questions/0001.json…0500.json`），每条为 `{id, slug, question}`；本脚本将其转换为 `{data:{question:{…}}}` 后写入 `data/raw/questions/`。该缓存覆盖了本报告所需字段，但**不含** `questionId`、`judgeType`、`status`、`enableRunCode`、`enableTestMode`；`data/problems.json` 的 `questionId` 由完整目录的 `question_id` 补齐（见 §8）。如需让原始缓存也包含这些字段，可直接运行 `python3 scripts/fetch_data.py --refresh-details`（脚本的 GraphQL 查询已包含它们，本次单题验证通过，未再批量请求以避免再次触发限流）。

## 2. 字段与语义

`data/problems.json` 顶层字段：`schemaVersion`、`generatedAt`、`source`、`count`、`idRange`、`complete`、`missingIds`、`summary`、`warnings`、`problems`。`problems` 按题号升序，每项主要字段：

| 字段 | 含义 |
|---|---|
| `id` / `slug` / `title` / `titleZh` | 前端题号、URL slug、英文标题、中文标题（缺失时回退英文，并用 `titleZhAvailable` 标记） |
| `difficulty` / `difficultyZh` | `Easy/Medium/Hard` 与 `简单/中等/困难` |
| `paidOnly` | 会员题标记（与详情 `isPaidOnly` 一致） |
| `categoryTitle` / `problemType` / `isAlgorithm` | 原始分类（`Algorithms`/`Database`/`Shell`）与归一化 `algorithm`/`database`/`shell`/`other` |
| `topics` | `{name, slug, nameZh}`；`nameZh` 来自 `translatedName`，缺失为 `null` |
| `hints` | 原始提示数组（英文；中文提示字段本次未在 API 查询中取得） |
| `contentHtml` / `contentZhHtml` / `contentEnHtml` / `contentSource` | 优先中文题面；会员题三者均为 `null`、`contentSource=null`；免费题 `contentSource="zh"` |
| `exampleTestcases` / `jsonExampleTestcases` / `sampleTestCase` | 官方样例输入：原始拼接串、逐示例数组、第一个示例 |
| `metaData` | 原始 metaData 解析后的对象（或 `null`；本次 500 题均非 null） |
| `manual` | `metaData.manual` 布尔值（判题驱动/特殊判题标记，不等于设计题） |
| `codeSnippets` / `cppSnippet` / `hasCppSnippet` | 全部语言片段（langSlug→code 映射）/ C++ 片段 / 是否有 C++ 片段 |
| `isDesign` / `cppClassName` / `metaDataName` | 设计题标记、C++ 类名（无法取得时为 `null`）、`metaData.name` |
| `signatureAvailable` / `signatureSource` | 是否可从 cppSnippet 或 metaData 得到签名；来源 `cppSnippet`/`metaData`/`none` |
| `signatureReliable` | 该签名是否可直接当 C++ 函数/类签名使用（见 §7.10） |
| `examples` | 可靠解析出的示例数组：`{input, output, explanation?}`；不可靠时为空数组 |
| `examplesStatus` / `examplesReliable` / `examplesSource` | 示例解析状态、是否可靠、示例取自 `zh`/`en`（会员题无内容时为 `null`） |
| `exampleAlignment` | 示例与 `jsonExampleTestcases` 的对齐结果：`matched`/`order-mismatch`/`count-mismatch`/`value-mismatch`/`unverified`/`no-content`/`no-testcases`/`not-applicable` |
| `questionId` | LeetCode 内部题号（由目录 `question_id` 填入，非前端题号；见 §8） |

说明：`examples` 只在解析可靠时暴露；中文与英文题面分别解析，优先中文，中文不匹配官方样例输入而英文匹配时采用英文并设置 `examplesSource="en"`；中文正文仍完整保留在 `contentZhHtml`。非算法题（Database/Shell）示例解析状态为 `not-applicable`，`examples=[]`。

## 3. 基础统计

### 3.1 数量、难度、题型

| 维度 | 结果 |
|---|---|
| 总数 | 500 |
| 难度 | Easy 115、Medium 292、Hard 93（会员题：Easy 13、Medium 57、Hard 18；免费题：Easy 102、Medium 235、Hard 75） |
| 题型 | Algorithms 483、Database 13、Shell 4 |
| 有 C++ 片段 | 395（全部是免费算法题） |
| 无 C++ 片段 | 105 = 88 会员题 + 17 非算法题 |
| 设计题 | 41 |
| 函数题 | 442 = 483 − 41 |
| 内容 / 中文标题 | 412 题有中英文题面（全部免费题）；88 会员题无题面；500 题都有中文标题 |
| 话题标签 | 共 1686 个标签实例；104 个标签在 75 道题中缺 `translatedName`（`nameZh=null`），生成器应回退到 `name` |
| 提示 | 92 题共 233 条 `hints`，均英文 |

### 3.2 非 C++ 题（数据库/Shell，17 题）

这 17 题没有 C++ 代码片段、没有 C++ 签名（`signatureAvailable=false`），`metaData` 是数据库 schema / Shell 元数据，不是函数参数结构。

| 题号 | 标题 | 类型 | slug |
|---|---|---|---|
| 175 | Combine Two Tables | Database | `combine-two-tables` |
| 176 | Second Highest Salary | Database | `second-highest-salary` |
| 177 | Nth Highest Salary | Database | `nth-highest-salary` |
| 178 | Rank Scores | Database | `rank-scores` |
| 180 | Consecutive Numbers | Database | `consecutive-numbers` |
| 181 | Employees Earning More Than Their Managers | Database | `employees-earning-more-than-their-managers` |
| 182 | Duplicate Emails | Database | `duplicate-emails` |
| 183 | Customers Who Never Order | Database | `customers-who-never-order` |
| 184 | Department Highest Salary | Database | `department-highest-salary` |
| 185 | Department Top Three Salaries | Database | `department-top-three-salaries` |
| 192 | Word Frequency | Shell | `word-frequency` |
| 193 | Valid Phone Numbers | Shell | `valid-phone-numbers` |
| 194 | Transpose File | Shell | `transpose-file` |
| 195 | Tenth Line | Shell | `tenth-line` |
| 196 | Delete Duplicate Emails | Database | `delete-duplicate-emails` |
| 197 | Rising Temperature | Database | `rising-temperature` |
| 262 | Trips and Users | Database | `trips-and-users` |

### 3.3 会员题（88 题）

题号：

156、157、158、159、161、163、170、186、243、244、245、246、247、248、249、250、251、252、253、254、255、256、259、261、265、266、267、269、270、271、272、276、277、280、281、285、286、288、291、293、294、296、298、302、305、308、311、314、317、320、323、325、333、339、340、346、348、351、353、356、358、359、360、361、362、364、366、369、370、379、408、411、418、422、425、426、428、431、439、444、465、469、471、484、487、489、490、499。

会员题特征（数据实测）：

- 88/88：`content` 与 `translatedContent` 均为 `null`，`contentHtml/contentZhHtml/contentEnHtml = null`；`codeSnippets` 为 `null` 或空，`cppSnippet=null`、`hasCppSnippet=false`。
- 88/88：`translatedTitle` 存在（中文标题可用）；`metaData` 存在；`exampleTestcases`、`jsonExampleTestcases`、`sampleTestCase` 都存在（**只有输入，没有官方样例输出**）。
- 会员设计题 15 题：170、244、251、271、281、288、308、346、348、353、359、362、379、428、431。
- 会员函数题 73 题（其余会员题）；其中 `signatureReliable=true` 的有 67 题，`false` 的 6 题为 157、158、277、285、426、489；会员设计题中 271、281、428、431 的签名为不可靠（`metaData` 没有完整 class 接口）。
- 全部 88 题中，`signatureReliable=false` 共 **10** 题：157、158、271、277、281、285、426、428、431、489。

### 3.4 设计题（class 构造/多方法，41 题）

判定依据（按可信度依次）：`metaData` 含 `constructor`/`methods`；C++ 片段中非 `Solution` 类（如 `LRUCache`、`Trie`、`Codec`、`NestedIterator`）；`class Solution` 带显式构造函数（384/398/478/497）；`topics` 含 `design`（补齐 271/281/431）；`metaData.name == "CodecDriver"`（补齐 428）。人工核对后为 41 题，无多判/漏判。

| 题号 | 标题 | 类名(class) | 会员 | exampleTestcases 形态 |
|---|---|---|---|---|
| 146 | LRU Cache | `LRUCache` | 否 | 操作序列+参数(2行/例, 1例) |
| 155 | Min Stack | `MinStack` | 否 | 操作序列+参数(2行/例, 1例) |
| 170 | Two Sum III - Data structure design | `TwoSum` | 是 | 操作序列+参数(2行/例, 1例) |
| 173 | Binary Search Tree Iterator | `BSTIterator` | 否 | 操作序列+参数(2行/例, 1例) |
| 208 | Implement Trie (Prefix Tree) | `Trie` | 否 | 操作序列+参数(2行/例, 1例) |
| 211 | Design Add and Search Words Data Structure | `WordDictionary` | 否 | 操作序列+参数(2行/例, 1例) |
| 225 | Implement Stack using Queues | `MyStack` | 否 | 操作序列+参数(2行/例, 1例) |
| 232 | Implement Queue using Stacks | `MyQueue` | 否 | 操作序列+参数(2行/例, 1例) |
| 244 | Shortest Word Distance II | `WordDistance` | 是 | 操作序列+参数(2行/例, 1例) |
| 251 | Flatten 2D Vector | `Vector2D` | 是 | 操作序列+参数(2行/例, 1例) |
| 271 | Encode and Decode Strings | `encode`（meta 名；实际为 Codec 类，人工确认） | 是 | 单行输入(2例, 字符串数组) |
| 281 | Zigzag Iterator | `ZigzagIterator` | 是 | 构造参数(2行/例, 3例) |
| 284 | Peeking Iterator | `PeekingIterator` | 否 | 操作序列+参数(2行/例, 1例) |
| 288 | Unique Word Abbreviation | `ValidWordAbbr` | 是 | 操作序列+参数(2行/例, 1例) |
| 295 | Find Median from Data Stream | `MedianFinder` | 否 | 操作序列+参数(2行/例, 1例) |
| 297 | Serialize and Deserialize Binary Tree | `Codec` | 否 | 单行输入(2例, root) |
| 303 | Range Sum Query - Immutable | `NumArray` | 否 | 操作序列+参数(2行/例, 1例) |
| 304 | Range Sum Query 2D - Immutable | `NumMatrix` | 否 | 操作序列+参数(2行/例, 1例) |
| 307 | Range Sum Query - Mutable | `NumArray` | 否 | 操作序列+参数(2行/例, 1例) |
| 308 | Range Sum Query 2D - Mutable | `NumMatrix` | 是 | 操作序列+参数(2行/例, 1例) |
| 341 | Flatten Nested List Iterator | `NestedIterator` | 否 | 单行输入(2例, nestedList) |
| 346 | Moving Average from Data Stream | `MovingAverage` | 是 | 操作序列+参数(2行/例, 1例) |
| 348 | Design Tic-Tac-Toe | `TicTacToe` | 是 | 操作序列+参数(2行/例, 1例) |
| 352 | Data Stream as Disjoint Intervals | `SummaryRanges` | 否 | 操作序列+参数(2行/例, 1例) |
| 353 | Design Snake Game | `SnakeGame` | 是 | 操作序列+参数(2行/例, 1例) |
| 355 | Design Twitter | `Twitter` | 否 | 操作序列+参数(2行/例, 1例) |
| 359 | Logger Rate Limiter | `Logger` | 是 | 操作序列+参数(2行/例, 1例) |
| 362 | Design Hit Counter | `HitCounter` | 是 | 操作序列+参数(2行/例, 1例) |
| 379 | Design Phone Directory | `PhoneDirectory` | 是 | 操作序列+参数(2行/例, 1例) |
| 380 | Insert Delete GetRandom O(1) | `RandomizedSet` | 否 | 操作序列+参数(2行/例, 1例) |
| 381 | Insert Delete GetRandom O(1) - Duplicates allowed | `RandomizedCollection` | 否 | 操作序列+参数(2行/例, 1例) |
| 382 | Linked List Random Node | `Solution` | 否 | 操作序列+参数(2行/例, 1例) |
| 384 | Shuffle an Array | `Solution` | 否 | 操作序列+参数(2行/例, 1例) |
| 398 | Random Pick Index | `Solution` | 否 | 操作序列+参数(2行/例, 1例) |
| 428 | Serialize and Deserialize N-ary Tree | `CodecDriver`（meta 名；实际为 Codec 类，人工确认） | 是 | 单行输入(3例, N 叉树根) |
| 431 | Encode N-ary Tree to Binary Tree | `CodecDriver`（meta 名；实际为 Codec 类，人工确认） | 是 | 单行输入(3例, N 叉树根) |
| 432 | All O`one Data Structure | `AllOne` | 否 | 操作序列+参数(2行/例, 1例) |
| 449 | Serialize and Deserialize BST | `Codec` | 否 | 单行输入(2例, root) |
| 460 | LFU Cache | `LFUCache` | 否 | 操作序列+参数(2行/例, 1例) |
| 478 | Generate Random Point in a Circle | `Solution` | 否 | 操作序列+参数(2行/例, 1例) |
| 497 | Random Point in Non-overlapping Rectangles | `Solution` | 否 | 操作序列+参数(2行/例, 1例) |

设计题的 `sampleTestCase`/`exampleTestcases` 形态（重要）：

- **34 题**：每个 `jsonExampleTestcases` 条目是两行——第一行操作名序列，第二行参数矩阵（`["LRUCache",...]\n[[2],...]`）。按行数不能推断示例数。
- **281**：3 个条目，每个两行，但实际是构造函数参数 `v1`、`v2`，不是操作序列。
- **271、297、341、428、431、449**：每个条目单行（字符串数组 / root / nestedList / N 叉树根），需要专门 harness（Codec 编解码往返、NestedIterator 构造等）。
- 271/281/428/431 是会员题且无 C++ 片段，`metaData` 只有驱动级字段；必须人工提供类接口。

### 3.5 函数题与签名

- 函数题 = 算法题且 `isDesign=false`：**442** 题（免费 369、会员 73）。
- `hasCppSnippet=true`：395 题；这些题的 `signatureSource="cppSnippet"`，`signatureReliable=true`。
- `signatureAvailable=true` 但来源 `metaData`：88 题（全部会员算法题）；其中 78 题 `signatureReliable=true`（非 manual 函数题或带完整 class 接口的设计题），10 题 `signatureReliable=false`（见 §3.3/§7.10）。
- `signatureAvailable=false`：17 道 Database/Shell 题。
- `metaData.return` 缺失：仅 **470**（`Implement Rand10() Using Rand7()`）；其 C++ 片段 `int rand10()` 可用，`signatureReliable=true`。
- 470 的 `metaData.params` 有 `n`（判题侧调用次数），不是 `rand10()` 的 C++ 参数。

## 4. metaData 参数/返回类型分布

统计口径：算法题（483）中，函数题取 `metaData.params` 与 `metaData.return`；设计题取 `constructor.params` + `methods[].params` 与 `methods[].return`（271/281/297/341/428/431/449 这些没有 constructor/methods 的付费/Codec 题回退到顶层 `params`/`return`）。**会员/manual 题的 `metaData` 可能包含判题驱动参数（见 §7.10），下表是“metaData 声明分布”，不等于最终用户签名分布。** Database/Shell 的 schema 元数据未计入。`void` 返回计入返回表。

### 4.1 参数类型（共 747 个参数声明）

| 类型 | 出现次数 | 涉及题数 |
|---|---:|---:|
| `integer` | 264 | 179 |
| `integer[]` | 148 | 131 |
| `string` | 140 | 103 |
| `integer[][]` | 56 | 55 |
| `TreeNode` | 46 | 45 |
| `ListNode` | 31 | 27 |
| `string[]` | 21 | 21 |
| `character[][]` | 11 | 11 |
| `double` | 6 | 4 |
| `list<string>` | 6 | 6 |
| `list<integer>` | 4 | 2 |
| `list<list<integer>>` | 3 | 3 |
| `character[]` | 3 | 3 |
| `list<list<string>>` | 3 | 2 |
| `list<NestedInteger>` | 3 | 3 |
| `ListNode[]` | 1 | 1 |
| `double[]` | 1 | 1 |

### 4.2 返回类型（共 517 个返回声明）

| 类型 | 出现次数 | 涉及题数 |
|---|---:|---:|
| `integer` | 204 | 201 |
| `boolean` | 83 | 80 |
| `void` | 40 | 36 |
| `string` | 38 | 37 |
| `list<list<integer>>` | 26 | 26 |
| `integer[]` | 23 | 22 |
| `ListNode` | 23 | 23 |
| `list<string>` | 22 | 22 |
| `list<integer>` | 21 | 21 |
| `TreeNode` | 14 | 14 |
| `list<list<string>>` | 6 | 6 |
| `integer[][]` | 6 | 6 |
| `double` | 4 | 4 |
| `double[]` | 3 | 3 |
| `list<TreeNode>` | 1 | 1 |
| `NestedInteger` | 1 | 1 |
| `character` | 1 | 1 |
| `string[]` | 1 | 1 |

补充：

- **没有缺失 `metaData` 的题**（缺失数 0），也没有 `metaData` JSON 解析失败。
- `metaData` 中从未出现 `Node` 类型（`Node` 系列全靠 C++ 片段/题面/`typescriptCustomType` 识别，见 §6.4）；`ListNode`/`TreeNode` 在部分 manual 题里还会标错（138/430/426/116/117 等，见 §7.10）。
- 类型记法不统一：同时存在 `integer[]` 与 `list<integer>`、`list<list<integer>>`、`list<string>`、`list<TreeNode>`、`ListNode[]`、`list<NestedInteger>` 等；生成器需做规范化映射。
- `void` 返回 40 个声明 / 36 题，其中函数题 20 题（§7.8），其余为设计题方法（如 `push`/`pop`/`put`/`addNum`）。
- 设计题顶层 `params`/`return` 常是驱动产物，不能当接口：如 295 顶层 `return=boolean`（实际 `double findMedian()`）、478 顶层 `return=list<String>`（实际 `vector<double> randPoint()`）、382 顶层 `return=boolean`（实际 `int getRandom()`）。生成器应以 `constructor`/`methods` 或 cppSnippet 为准。
- 470 的 `metaData.return` 缺失；470 由 cppSnippet 得到 `int rand10()`。

## 5. 示例解析与官方样例输入

### 5.1 `exampleTestcases` 与 `jsonExampleTestcases` 的关系（可靠）

对 500 题逐题验证，关系为**确定性的**：

- `exampleTestcases == "\n".join(jsonExampleTestcases)`：**500/500**。
- `sampleTestCase == jsonExampleTestcases[0]`（无样例时为 `null`）：**500/500**。
- `jsonExampleTestcases` 长度分布：1 例 51 题、2 例 261 题、3 例 179 题、4 例 6 题、5 例 3 题；共 1149 个示例条目。
- 函数题的每个条目是“该示例的判题侧参数逐行拼接”；行数=参数个数，不是示例数。例：278 的 `jsonExampleTestcases` 是 `["5\n4", "1\n1"]`（n、bad 两行一个示例），所以 `exampleTestcases` 是 4 行但只有 2 个示例。
- 设计题多数为“操作序列 + 参数矩阵”两行一个条目（34 题）；281 是构造参数两行；271/297/341/428/431/449 是单行输入（见 §3.4）。
- **manual 题的测试输入是判题驱动输入，不等同于用户函数参数**：278 的 `bad`、374 的 `pick`、237 的 `head`、470 的 `n`、489 的 `room/row/col`、133 的 `edges`、157/158 的 `file/queries` 等都属于驱动侧。

### 5.2 内容示例解析覆盖

| 状态 | 题数 | 说明 |
|---|---:|---|
| `parsed`（可靠） | 395 | 全部免费算法题；`examplesReliable=true`；共 943 个示例（1 例 24 题、2 例 206 题、3 例 156 题、4 例 6 题、5 例 3 题） |
| `no-content` | 88 | 会员题，无题面 |
| `not-applicable` | 17 | Database/Shell；不解析内容示例 |

示例来源：`zh` 374 题、`en` 21 题、`none` 105 题（= 88 会员 + 17 非算法）。解析器支持：

- `<strong>输入：</strong>value`、`<strong>输入</strong>` 换行 value（老题如 146）、`Input:`/`Input` 两种写法；
- `输入`/`输出`/`解释`/`说明`、`Input`/`Output`/`Explanation`；`示例 N:`/`Example N:`、无编号 `示例:`；
- 约束/提示段停止收集（`提示`/`注意`/`Constraints`/`Note`/`Follow up`/`进阶`）；
- 多行输出、解释、图片占位（`[image]`）；示例标题数量与解析数量一致性检查；孤立输出/未闭合输入检测。

### 5.3 与 `jsonExampleTestcases` 的对齐结果（最终采用示例）

| `exampleAlignment` | 题数 |
|---|---:|
| `matched` | **391** |
| `order-mismatch` | 1（38） |
| `count-mismatch` | 1（365） |
| `value-mismatch` | 2（204、205） |
| `no-content` | 88 |
| `not-applicable` | 17 |

4 个未完全对齐的题（示例本身解析可靠，且示例内部的 input/output 配对是自洽的）：

| 题号 | 现象 | 建议 |
|---|---|---|
| 38 Count and Say | 中英文示例顺序都是 `n=4, n=1`；官方样例输入顺序是 `1, 4`（同一集合，顺序不同） | 不要按 `examples[i]` 与 `jsonExampleTestcases[i]` 直接 zip；按输入匹配或使用示例自身的 input/output |
| 204 Count Primes | 题面示例是 `n=10,0,1`；官方样例输入是 `0,1,2`（`n=10` 不在样例输入，`n=2` 不在题面） | 示例可用作题面展示；本地判题以官方输入 + 参考输出为准，不能假设题面示例与样例输入集合相同 |
| 205 Isomorphic Strings | 中英文题面示例 2 都是 `s="f11", t="b23"`（解释也围绕 1 的映射冲突），但官方样例输入是 `foo/bar` | 题面与样例输入不同步，是平台数据本身的不一致；生成器不要把示例输出直接用于 `jsonExampleTestcases` 判题 |
| 365 Water and Jug Problem | 题面有 3 个示例；官方样例输入只有第 1 个（`3,5,4`） | 多出的示例仅作展示，不参与官方样例测试 |

### 5.4 21 道采用英文示例的题（中文示例与官方样例输入不一致）

中文题面示例与英文/官方样例输入不同步，采用对齐的英文示例以保证 `examples` 与 `jsonExampleTestcases` 一致；中文题面仍在 `contentZhHtml` 中完整保留：

- **中文示例数量不同（17 题）**：7、13、24、62、94、123、168、235、297、326、388、394、410、433、434、458、488。
  - 例：7 中文多出 `x=0`；13 中文多出 `IV`、`IX`；24 中文少一个 `[1,2,3]`；62 中文 4 个示例、英文/官方 2 个；94 中文少一个大树例；297 中文 4 个、英文/官方 2 个；434 中文 1 个、英文/官方 2 个。
- **中文示例值不同（3 题）**：335、417、496。
- **中文题面没有 `输入/输出` 标签，改用英文（1 题）**：480。
  - 480 中文题面用旧式叙述（`给出 nums=..., 以及 k=...` + 表格 + 文字给出结果），没有标准 `输入：/输出：` 块；英文有标准 2 个示例，已采用英文并在 `examplesSource="en"` 标注。

> 这说明：中文 `translatedContent` 是独立维护的文本，不能假设它就是英文题面的逐字翻译；生成中文页面时应展示中文题面，但本地测试/示例对齐应以 `exampleAlignment` 和 `examplesSource` 为准。

### 5.5 会员题与非算法题

- **会员题 88/88 无 content**：`contentHtml/contentZhHtml/contentEnHtml` 全为 `null`，`examples=[]`、`examplesStatus="no-content"`、`examplesSource=null`、`exampleAlignment="no-content"`。但 88/88 有 `exampleTestcases`/`jsonExampleTestcases`/`sampleTestCase`（仅输入）。
- **Database/Shell 17 题**：有中英文题面，但 `examplesStatus="not-applicable"`、`exampleAlignment="not-applicable"`；它们不是 C++ 函数题，示例不作为 C++ 测试用例。`exampleTestcases`/`jsonExampleTestcases` 仍保留在数据中（SQL 表数据/Shell 输入）。
- 会员题无官方样例输出：`jsonExampleTestcases` 只有输入。不要从题面示例（不存在）或其他题推断输出。

## 6. 需要自定义适配的题号清单与原因

### 6.1 一页总表

| 适配类别 | 数量 | 题号 |
|---|---:|---|
| 非 C++（Database/Shell） | 17 | 见 §3.2 |
| 会员题（无题面、无 C++、无样例输出） | 88 | 见 §3.3 |
| 设计题（class 构造/多方法/Codec） | 41 | 见 §3.4 |
| 函数题 | 442 | 其余算法题 |
| ListNode | 26 | 见 §6.2 |
| TreeNode | 48 | 见 §6.2 |
| Node 系列（next 指针/图/随机指针/双向链表/N 叉树/QuadTree） | 10 | 见 §6.3 |
| NestedInteger | 4 | 见 §6.4 |
| Trie / QuadTree | 2 / 1 | 208、211 / 427 |
| 交互式/预置 API | 7 | 见 §6.5 |
| 随机输出 | 8 | 见 §6.6 |
| 返回 void 的函数题 | 20 | 见 §6.7 |
| 题面要求/提及原地 | 11 + 6 | 见 §6.7 |
| 设计题方法返回 void | 16 | 见 §6.7 |
| 特殊判题：任意顺序 | 29 | 见 §6.8 |
| 特殊判题：多解/任意一个 | 8 | 见 §6.8 |
| 特殊判题：浮点容差（题面明确） | 2 | 295、480（另 4/50/478 返回浮点但题面未写容差） |
| `manual`（判题驱动/特殊判题） | 41 | 见 §6.9 |
| 签名不可靠（会员 manual 无 cpp） | 10 | 157、158、271、277、281、285、426、428、431、489 |

### 6.2 ListNode 与 TreeNode

- **ListNode（实际使用 ListNode，26 题）**：2、19、21、23、24、25、61、82、83、86、92、109、141、142、143、147、148、160、203、206、234、237、328、369、382、445。
  - 其中 382 是设计题（构造函数接收 `ListNode* head`）；237 是 `void deleteNode(ListNode* node)`（题面/样例的 `head` 是驱动参数）；109 同时返回 TreeNode。
  - `metaData` 声明含 ListNode 共 29 题；138、426、430 实际是自定义 `Node`，不应按 ListNode 处理（见 §6.3）。
- **TreeNode（实际使用 TreeNode，48 题）**：94、95、98、99、100、101、102、103、104、105、106、107、108、109、110、111、112、113、114、124、129、144、145、156、173、199、222、226、230、235、236、250、257、270、272、285、297、298、314、333、337、366、404、426、431、437、449、450。
  - 其中 297/449 是 Codec 设计题；173 是 BSTIterator；426 的输入是 TreeNode、输出是自定义 Node；431 的输入是 N 叉树 Node、输出是 TreeNode；156/250/270/272/285/298/314/333/366 为会员题。
  - 116、117 的 `metaData` 写的是 TreeNode，但实际结构是带 `next` 的 `Node`，已从 TreeNode 列表排除，放入 §6.3。

### 6.3 Node 系列（图/随机指针/多级链表/N 叉树/next 指针/QuadTree）

`metaData` 完全没有 `Node` 类型；以下 10 题需要按 C++ 片段/题面/`typescriptCustomType` 识别并自定义构建/序列化：

| 题号 | 标题 | 实际结构 |
|---|---|---|
| 116 | Populating Next Right Pointers in Each Node | `Node(val,left,right,next)`，完全二叉树 next 指针 |
| 117 | Populating Next Right Pointers in Each Node II | `Node(val,left,right,next)`，next 指针 II |
| 133 | Clone Graph | `Node(val,neighbors)`，无向图邻接表 |
| 138 | Copy List with Random Pointer | `Node(val,next,random)`，随机指针链表 |
| 426 | Convert Binary Search Tree to Sorted Doubly Linked List | `Node(val,left,right)`，BST 转有序双向链表（会员，`manual`） |
| 427 | Construct Quad Tree | QuadTree `Node(val,isLeaf,topLeft,...)` |
| 428 | Serialize and Deserialize N-ary Tree | `Node(val,children)`，序列化/反序列化（会员设计题） |
| 429 | N-ary Tree Level Order Traversal | `Node(val,children)`，层序遍历 |
| 430 | Flatten a Multilevel Doubly Linked List | `Node(val,prev,next,child)`，多级双向链表 |
| 431 | Encode N-ary Tree to Binary Tree | N 叉树 `Node(val,children)` → TreeNode（会员设计题） |

子类说明：

- **图**：133（克隆图；输出需按邻接表还原/比较）。
- **随机指针**：138（`random` 指针；判题按序列化 `[[val, random_index], ...]`）。
- **多级链表**：430（`prev/next/child`）。
- **N 叉树**：428、429、431（结构体 `children` 数组）。
- **next 指针**：116、117（完全二叉树填充 `next`）。
- **双向链表**：426（BST → 有序循环双向链表，返回 `Node*`）。
- **QuadTree**：427（`Node` 含 `isLeaf` 和四个象限指针；返回类型实际是 `Node*`，`metaData` 写成 `list<list<integer>>`）。

### 6.4 NestedInteger 与 Trie/QuadTree

- **NestedInteger（4 题）**：339、341、364、385。
  - 339、364：会员题，参数 `list<NestedInteger>`（339 已废弃/会员；364 为 Nested List Weight Sum II）。
  - 341：设计题 `NestedIterator`，构造参数为 `NestedInteger` 嵌套列表；`metaData` 为 `list<NestedInteger>`；需要实现 `NestedInteger` 接口（`isInteger()`、`getInteger()`、`getList()`）。
  - 385：`NestedInteger deserialize(string s)`（返回自定义 `NestedInteger`；cpp 片段含接口注释）。
- **Trie（2 题）**：208（`Trie` 类）、211（`WordDictionary` 类，含通配符 `.`）。
- **QuadTree（1 题）**：427（`Node* construct(vector<vector<int>>& grid)`；返回 QuadTree 根节点，非 `list<list<integer>>`）。

### 6.5 交互式/预置 API（7 题）

| 题号 | 标题 | 预置 API / 说明 | 会员 |
|---|---|---|---|
| 157 | Read N Characters Given Read4 | `read4(char[] buf)`；`int read(char[] buf, int n)` | 是 |
| 158 | Read N Characters Given read4 II - Call Multiple Times | `read4` + 多次 `read` 调用 | 是 |
| 277 | Find the Celebrity | `Relation.knows(a, b)`；`int findCelebrity(int n)` | 是 |
| 278 | First Bad Version | `isBadVersion(version)`；`int firstBadVersion(int n)` | 否 |
| 374 | Guess Number Higher or Lower | `guess(num)`；`int guessNumber(int n)` | 否 |
| 470 | Implement Rand10() Using Rand7() | `rand7()`；`int rand10()`；`metaData` 的 `n` 是调用次数驱动参数，且缺 `return` | 否 |
| 489 | Robot Room Cleaner | `Robot` 的 `move/turnLeft/turnRight/clean`；`void cleanRoom(Robot& robot)` | 是 |

- 278、374、470 是免费题，`cppSnippet` 以注释形式给出 API 声明，但注释里没有 C++ 头文件/实现；生成器需在 C++ 文件中补 `isBadVersion`/`guess`/`rand7` 的声明（按题面/原注释）以及本地测试桩。
- 277 的 `Relation` 是接口类；157/158 的 `read4` 也是接口函数；489 的 `Robot` 是接口类，需要提供模拟实现。
- 157/158/277/489 为会员题，无题面、无 cppSnippet；只能按题目已知接口人工写桩，不能从 `metaData.params` 直接推用户签名（见 §6.9）。

### 6.6 随机输出（8 题）

380、381、382、384、398、470、478、497。

- 380/381：`getRandom()` 等概率返回；`RandomizedSet`/`RandomizedCollection`。
- 382：链表随机节点 `getRandom()`；设计题。
- 384：打乱数组 `shuffle()`（返回随机排列）/ `reset()`。
- 398：随机索引 `pick(target)`；同一 target 多个索引时等概率。
- 470：`rand10()` 基于 `rand7()` 的分布正确性（不是固定输出）。
- 478：圆内均匀随机点；497：非重叠矩形内均匀随机点。
- 注意 138 的 `random` 是随机指针（固定结构），**不属于**随机输出/等概率判题，已排除。
- 这些题的判题通常是多次调用统计分布/容差，不是单次输出比对；需要专门的随机性验证器或跳过本地测试。

### 6.7 返回 void、原地修改、设计题 void 方法

- **函数题返回 void（20 题）**：31、37、48、73、75、88、99、114、130、143、186、189、237、280、283、286、289、324、344、489。
  - 其中 186、280、286 为会员题；489 为交互式题；88 合并到 `nums1`、99 修改树、143 修改链表、237 删除节点、280 原地 wiggle、286 填充距离，均靠副作用判题。
- **题面明确要求原地（11 题）**：26、27、31、48、73、75、80、130、283、344、443。
  - 26/27/80 返回 k（检查数组前 k 项），443 返回压缩长度，也属于原地/副作用类。
- **题面“进阶/可选”提及原地（6 题）**：114、147、151、189、289、324。
- **明确不需要原地**：57（Insert Interval，题面写“不需要原地修改”，不纳入原地类）。
- **设计题含 void 方法（16 题）**：146、155、170、208、211、225、232、295、307、308、352、355、362、379、432、460（如 `put`、`push`、`pop`、`addNum`、`update`、`inc` 等；设计题按操作序列整体判题）。

### 6.8 特殊判题（顺序/多解/浮点/序列化）

**任意顺序（题面显式措辞，29 题）**：

1、17、18、27、30、39、46、47、49、51、77、78、90、93、95、140、187、216、241、257、260、301、310、347、349、350、401、438、491。

- 来源包括 `任意顺序`、`按任意顺序`、`答案可以按任意顺序返回`、`any order` 等；27 是剩余元素可任意顺序，310 是根节点列表顺序无关。
- 这是“题面显式声明”的清单，不保证穷尽所有判题器实际忽略顺序的题；例如 15（3Sum）、40（Combination Sum II）、22 等未在题面写“任意顺序”，但结果集的输出顺序是否敏感应以判题器规则为准。生成器做本地断言时应优先使用“集合/多重集比较”并保留顺序规则配置。

**多个合法解/任意一个（8 题）**：

89（任一有效格雷码序列）、108（任一高度平衡 BST）、166（多个合法小数表示返回任意一个）、210（任一拓扑序）、368（任一最大整除子集）、398（多个合法随机索引，等概率）、432（`getMaxKey`/`getMinKey` 返回任意一个最大/最小键）、451（字符频率排序返回任意一个）。

**浮点容差**：

- **题面明确容差（2 题）**：295（Find Median from Data Stream，`10^-5`）、480（Sliding Window Median，`10^-5`）。
- **返回浮点/浮点数组但题面未写容差（3 题）**：4（Median of Two Sorted Arrays，`double`）、50（Pow(x, n)，`double`）、478（Generate Random Point in a Circle，`vector<double>`，随机分布）。
- 生成器本地断言对浮点题应使用绝对/相对误差（建议 `1e-5` 或更严），不要做字符串/精确相等比较。

**序列化/Codec 与返回自定义对象**：

- 297（二叉树 Codec，序列化字符串可为任意合法编码）、449（BST Codec）、428（N 叉树 Codec）、431（N 叉树↔二叉树 Codec）、271（字符串编码/解码 Codec，会员）、341（NestedIterator，返回迭代器接口）、385（返回 NestedInteger）、427（返回 QuadTree Node）、133（返回图 Node）、138（返回随机指针链表 Node）、426（返回双向链表 Node）、430（返回多级链表 Node）、116/117（修改 next 指针后返回根）。
- 这些题的判题不是简单返回值比较；生成器需为每类写专门的序列化/反序列化校验或跳过本地测试。

### 6.9 `manual` 题（41 题）与驱动参数

`manual=true` 不是“设计题”的同义词，而是判题驱动/特殊判题标记。41 题分组：

- **交互式/预置 API（7）**：157、158、277、278、374、470、489。
- **设计题（10）**：271、281、284、297、341、348、353、428、431、449。
- **自定义链表/树/Node 驱动（17）**：116、117、133、138、141、142、160、200、235、236、237、240、285、426、427、429、430。
- **Database/Shell（7）**：175、177、192、193、194、195、196。

全部 41 题：116、117、133、138、141、142、157、158、160、175、177、192、193、194、195、196、200、235、236、237、240、271、277、278、281、284、285、297、341、348、353、374、426、427、428、429、430、431、449、470、489。

**关键：manual 题的 `metaData` 不能直接当用户函数签名**（免费题以 cppSnippet 为准；会员题有 10 题没有 cppSnippet，签名不可靠）：

| 题号 | `metaData` 声明 | 实际/风险 |
|---|---|---|
| 116、117 | `connect(TreeNode* root) -> TreeNode` | cpp 实际是 `Node* connect(Node*)`（带 `next`）；`metaData` 类型标成 TreeNode |
| 133 | `edges: integer[][]`，返回 `boolean` | cpp 实际 `Node* cloneGraph(Node* node)`；`edges`/`boolean` 是驱动参数/返回值 |
| 138 | `head: ListNode -> ListNode` | cpp 实际 `Node* copyRandomList(Node*)`；`metaData` 误标 ListNode |
| 237 | `head: ListNode, node: integer -> void` | cpp 实际 `void deleteNode(ListNode* node)`；样例传 `head, node` 两个驱动参数 |
| 278 | `n: integer, bad: integer -> integer` | cpp 实际 `int firstBadVersion(int n)`；`bad` 是驱动参数 |
| 374 | `n: integer, pick: integer -> integer` | cpp 实际 `int guessNumber(int n)`；`pick` 是驱动参数 |
| 427 | `grid: integer[][]`，返回 `list<list<integer>>` | cpp 实际 `Node* construct(vector<vector<int>>& grid)`（QuadTree） |
| 429 | `root: integer`，返回 `list<list<integer>>` | cpp 实际 `vector<vector<int>> levelOrder(Node* root)` |
| 430 | `head: ListNode -> ListNode` | cpp 实际 `Node* flatten(Node*)`（多级链表） |
| 470 | `n: integer`，无 `return` | cpp 实际 `int rand10()`；`n` 是判题调用次数驱动参数 |
| 426 | `root: TreeNode -> ListNode` | 会员题无 cpp；实际返回自定义 `Node*`（BST 转有序双向链表）；签名不可靠 |
| 285 | `root: TreeNode, p: integer -> TreeNode` | 会员题无 cpp；实际 `p` 应为 `TreeNode*`；签名不可靠 |
| 489 | `room: integer[][], row: integer, col: integer -> void` | 会员题无 cpp；实际 `void cleanRoom(Robot& robot)`；签名不可靠 |
| 157 | `file: string, n: integer -> string` | 会员题无 cpp；实际 `int read(char* buf, int n)` + `read4` 接口；签名不可靠 |
| 158 | `file: string, queries: integer[] -> list<string>` | 会员题无 cpp；`read4` 多次调用接口；签名不可靠 |
| 277 | `graph: integer[][] -> integer` | 会员题无 cpp；实际 `int findCelebrity(int n)` + `Relation.knows`；签名不可靠 |
| 271 | `dummy_input: list<string> -> list<string>` | 会员设计题无 cpp；实际 Codec 的 `encode/decode`；签名不可靠（类名需人工确认） |
| 281 | `v1: list<integer>, v2: list<integer> -> list<integer>` | 会员设计题无 cpp；实际 `ZigzagIterator` 构造 + `next/hasNext`；签名不可靠 |
| 428 | `root: integer -> integer` | 会员设计题无 cpp；实际 Codec 序列化/反序列化 N 叉树；签名不可靠 |
| 431 | `root: TreeNode -> TreeNode` | 会员设计题无 cpp；实际 Codec 的 N 叉树↔二叉树；签名不可靠 |

- 免费 manual 题的 `signatureReliable=true` 是因为采用 cppSnippet，而不是因为 `metaData` 正确；生成器应**始终优先 cppSnippet**。
- 这 10 题 `signatureReliable=false`：157、158、271、277、281、285、426、428、431、489。若生成器要用它们，必须人工提供接口/测试桩或跳过测试。

### 6.10 关键题人工核对（146/155/208/2/133/138/297/341/278/374 等）

| 题号 | slug | 类型/结构 | 签名来源 | 示例来源/对齐 | 核验结论 |
|---|---|---|---|---|---|
| 146 | `lru-cache` | design/`LRUCache` | cppSnippet/reliable | zh/matched | `metaData` 有 classname/constructor/methods；cpp 类骨架一致；1 个示例为操作序列 2 行；1 个测试条目 2 行 |
| 155 | `min-stack` | design/`MinStack` | cppSnippet/reliable | zh/matched | 方法含 `void push/pop`、`int top/getMin`；1 个示例/1 个测试条目（2 行） |
| 208 | `implement-trie-prefix-tree` | design/`Trie` | cppSnippet/reliable | zh/matched | `insert` 返回 void；`search/startsWith` 返回 bool；1 个测试条目（2 行） |
| 2 | `add-two-numbers` | ListNode | cppSnippet/reliable | zh/matched | `metaData` 参数/返回 ListNode；cpp 片段含注释版 ListNode 定义；3 个示例 |
| 133 | `clone-graph` | Node/图 | cppSnippet/reliable | zh/matched | `metaData` 的 `edges`/`boolean` 是驱动字段，不能当签名；cpp 为 `Node* cloneGraph(Node*)`；3 个示例 |
| 138 | `copy-list-with-random-pointer` | Node/随机指针 | cppSnippet/reliable | zh/matched | `metaData` 误写 ListNode；cpp 是 `Node* copyRandomList(Node*)`；3 个示例；无 `random` 输出判题 |
| 297 | `serialize-and-deserialize-binary-tree` | design/`Codec` | cppSnippet/reliable | en/matched | 中文 4 个示例 vs 英文/官方 2 个；采用英文；`metaData` `manual=true` 且无 methods，靠 cpp 的 `class Codec` 识别设计；测试条目单行 root（2 例） |
| 341 | `flatten-nested-list-iterator` | design/`NestedIterator` | cppSnippet/reliable | zh/matched | `metaData.name=""`、`params=list<NestedInteger>`、`manual=true`；cpp 类 `NestedIterator`；需要 NestedInteger 接口；2 个单行示例 |
| 278 | `first-bad-version` | 交互 API | cppSnippet/reliable | zh/matched | cpp 注释声明 `isBadVersion`；`metaData` 多出 `bad`；2 个测试条目各 2 行（n,bad） |
| 374 | `guess-number-higher-or-lower` | 交互 API | cppSnippet/reliable | zh/matched | cpp 注释声明 `guess`；`metaData` 多出 `pick`；3 个测试条目各 2 行（n,pick） |
| 480 | `sliding-window-median` | function | cppSnippet/reliable | en/matched | 中文题面无 `输入/输出` 标签（旧式叙述），解析失败后改用英文 2 个示例；题面明确 `10^-5` 容差；返回 `double[]` |
| 271 | `encode-and-decode-strings` | design（会员） | metaData/UNRELIABLE | -/no-content | 无 cpp/无题面；`metaData` 只有 `encode` + `dummy_input`；topics 有 `design`；实际 Codec 需人工补；测试条目单行字符串数组（2 例） |
| 428 | `serialize-and-deserialize-n-ary-tree` | design（会员） | metaData/UNRELIABLE | -/no-content | 无 cpp/无题面；`metaData.name=CodecDriver`、`root: integer`；实际 N 叉树 Codec；3 个单行测试条目 |
| 431 | `encode-n-ary-tree-to-binary-tree` | design（会员） | metaData/UNRELIABLE | -/no-content | 无 cpp/无题面；`metaData.name=CodecDriver`、`root: TreeNode`；实际 N 叉树↔二叉树 Codec；3 个单行测试条目 |
| 426 | `convert-binary-search-tree-to-sorted-doubly-linked-list` | Node（会员） | metaData/UNRELIABLE | -/no-content | `metaData` 写 TreeNode→ListNode；实际自定义 Node；无 cpp；需人工适配 |
| 285 | `inorder-successor-in-bst` | 函数（会员） | metaData/UNRELIABLE | -/no-content | `metaData` 中 `p: integer` 不可靠（应为 TreeNode*）；无 cpp |
| 237 | `delete-node-in-a-linked-list` | ListNode | cppSnippet/reliable | zh/matched | cpp 为 `void deleteNode(ListNode* node)`；测试输入是 `head, node` 两个驱动参数 |
| 470 | `implement-rand10-using-rand7` | 函数/随机 API | cppSnippet/reliable | zh/matched | cpp 为 `int rand10()`；`metaData` 有 `n`、缺 `return`；`n` 是驱动调用次数 |

## 7. 缺失、风险与注意事项

1. **会员题（88 题）无题面、无 C++ 片段、无官方样例输出**：这是 leetcode.cn API 的真实行为（`content`/`translatedContent`/`codeSnippets` 为 `null`），不是抓取失败。数据如实保留 `null`，未伪造。`metaData` 和样例输入可用，但 `metaData` 对 manual 题可能是驱动级（§6.9）。
2. **10 道会员题签名不可靠**（157、158、271、277、281、285、426、428、431、489）：`signatureAvailable=true` 只表示“有 metaData 可解析”，不代表能直接生成 C++ 接口；`signatureReliable=false` 的题必须人工适配或跳过测试。
3. **Node 结构不在 `metaData` 类型体系内，且有误标**：`Node` 出现 0 次；138/426/430 被标成 ListNode/TreeNode，116/117 被标成 TreeNode，427/429 的返回类型写成 `list<list<integer>>`，428/431 是 `CodecDriver`/`integer` 等驱动字段。必须按 §6.3 的 10 题清单特殊处理。
4. **中文题面与英文/官方样例不同步**：21 题中文示例与官方样例输入不一致（已改用英文示例并标注）；另有 4 题即使采用英文/任一种语言也无法与 `jsonExampleTestcases` 完全对齐（38、204、205、365）。205 的题面示例 `f11/b23` 与官方样例 `foo/bar` 不同步，属于平台内容不一致；204 的题面示例（10,0,1）与样例输入（0,1,2）不同步。
5. **`exampleTestcases` 是判题侧参数，不是用户函数参数**：278/374/237/470/489/133/138/157/158/277/285/426/427/429/430/116/117 等 manual 题必须按驱动逻辑解释；设计题的测试输入形态有 3 类（§3.4/§5.1），不能统一按“每行一个参数”解析。
6. **设计题 41 题中有 7 题签名/类名无法从 `metaData` 直接获得**：271、281、297、341、428、431、449（其中 297/341/449 有 cppSnippet 类骨架；271/281/428/431 为会员题无 cpp）。`cppClassName` 对 271 为 `null`、281 为 `ZigzagIterator`、428/431 为 `null`；271/428/431 的实际类名为人工确认的 `Codec`（生成器应人工配置）。
7. **`metaData` 顶层字段对设计题不可靠**：295 顶层 `return=boolean`、478 顶层 `return=list<String>`、382 顶层 `return=boolean`；470 `return` 缺失。设计题应使用 `constructor`/`methods` 或 cppSnippet；函数题签名应优先 cppSnippet。
8. **类型记法不一致、手动驱动参数混入**：`integer[]` 与 `list<integer>` 并存；manual 题的 `metaData.params` 会多出 `bad`/`pick`/`head`/`n`/`room/row/col` 等；生成器若用 metaData 统计/生成签名，必须使用 `signatureReliable` 并把 manual 题分流。
9. **`topics.nameZh` 有 104 个缺失**（75 题）：多为 `Manacher 算法`、`KMP 算法`、`Floyd 判圈算法` 等已自带中文/专名的标签；生成器应使用 `nameZh or name`。`hints` 只有英文（233 条/92 题）。
10. **`questionId` 不是前端题号**：500 个 `questionId` 均来自完整目录的 `question_id`；490 题恰好等于前端题号，10 题为内部 ID 偏移：426→758、427→772、428→765、429→764、430→766、431→771、470→903、478→915、489→865、497→914。生成器不要用 `questionId` 替代 `id`。
11. **原始缓存来源与字段**：`data/raw/questions/*.json` 由 lead 的 GraphQL 探针缓存转换而来，字段是本报告所需的 question 字段子集；`questionId` 由目录补齐。`data/raw/catalog.json` 是完整目录原始响应（10:38 恢复后重新抓取）。如需让 raw 文件也包含 `judgeType`/`status`/`enableRunCode` 等字段，运行 `--refresh-details` 重新抓取；本次未批量重抓以避免再次触发反爬限流。
12. **版权与数据使用**：题面正文/HTML 来自 leetcode.cn，仅用于本地生成与审计；会员题内容未抓取/未伪造。对外分发时请只保留必要内容/链接，遵守力扣服务条款；不要把 `data/raw/` 中的题面全文直接再分发。
13. **示例解析边界**：解析器当前对 395 道免费算法题全部可靠；但 4 个 `exampleAlignment` 异常说明“解析可靠”≠“与官方样例输入一一对应”。本地判题应以 `jsonExampleTestcases`（输入）+ 自己生成的参考输出/官方样例输出为准；`examples` 用于展示/辅助测试。`examples` 总数为 943，不等于 1149 个官方样例输入条目。
14. **特殊判题清单的口径**：`any-order` 29 题、`multiple-valid` 8 题来自题面显式措辞，可能不穷尽；`float` 仅 295/480 题面明确，4/50/478 返回浮点但未写容差；`Any order` 题本地比较应使用多重集/集合比较，`multiple-valid` 需题特判或跳过。随机题不能用单次输出比对。
15. **Database/Shell 17 题**：没有 C++ 签名，`metaData` 是 schema 元数据；如生成器要求所有题都有 C++ 文件，应显式跳过这 17 题并生成说明页/链接，而不是伪造空函数。
16. **`examples` 对 non-algorithm 留空**：17 道 SQL/Shell 题虽然题面有示例，但本数据不解析为 C++ 示例（`not-applicable`）；若未来需要 SQL 测试，请单独解析 SQL/表结构。

## 8. 开放数据集调查（会员题样例输出）

调查时间：2026-12-24。以下仅检索公开资料，**未下载、未复制任何外部数据集**；仅记录来源、许可证与可行性，供后续决策。HF/GitHub 页面在沙箱内直接 `web_fetch` 被网络拒绝，许可证信息来自搜索结果摘要/公开页面元数据，使用前请自行复核。

### 8.1 官方条款与现状

- 力扣中国站[服务条款](https://leetcode.cn/terms-c/)与[会员服务协议](https://leetcode.cn/document/agreement/)：会员服务禁止通过机器人/蜘蛛/爬虫等程序方式获取；会员内容不能商用。**不要抓取或批量复制会员题面**。
- 本次 API 实测：88 道会员题 `content`/`translatedContent`/`codeSnippets` 均为 `null`；`exampleTestcases`/`jsonExampleTestcases` 只有输入，没有官方样例输出。
- 结论：**不存在“官方且开放许可”的会员题样例输出数据源**。

### 8.2 候选来源与可行性

| 来源 | 许可证/公开信息 | 会员覆盖 | 样例输出/权威性 | 结论 |
|---|---|---|---|---|
| [newfacade/LeetCodeDataset](https://huggingface.co/datasets/newfacade/LeetCodeDataset) | 页面显示 Apache-2.0；LeetCode 评测基准数据集（约 3,150 题，按版本发布 train/test JSONL） | 未验证是否覆盖会员题（需抽样核对） | 面向代码生成评测；题解/测试来自社区，非官方样例输出；论文/公开说明也指出无官方验证解 | 可作为免费题/题解的交叉参考；**不能**当作会员题官方样例输出来源 |
| [whiskwhite/leetcode-complete](https://huggingface.co/datasets/whiskwhite/leetcode-complete) | 页面称包含 premium 题与 AI 生成题解；许可证信息未完整核验 | 声称包含 premium | AI 生成题解，非官方；样例输出权威性无保证 | 不建议作为权威数据源；如使用需逐题校验并有 ToS/许可风险 |
| [doocs/leetcode](https://github.com/doocs/leetcode) | CC-BY-SA-4.0（搜索结果显示）；README 注明社区著作权/商业转载需授权 | 社区题解，可能含部分会员题解（未逐题核验） | 社区题解，非官方样例输出；题面版权仍属 LeetCode | 可人工抽样核对，需署名/相同方式共享；不可当作官方数据批量复制 |
| [Alishohadaee/leetcode-problems-dataset](https://huggingface.co/datasets/Alishohadaee/leetcode-problems-dataset) | 页面明确“No premium problem is shared!” | 不含 premium | — | 对会员题补全无帮助 |
| [leetcode.ca](https://leetcode.ca/) | 会员题面镜像站；无开放许可证 | 覆盖会员题面 | 社区镜像，非官方；抓取/使用有 ToS 风险 | 不建议抓取；仅可作为人工查阅线索 |
| [APPS / 通用编程数据集](https://huggingface.co/datasets/codeparrot/apps)（非 LeetCode 专属） | 通用竞赛题数据集 | 非 LeetCode 会员题专属 | 有自建测试，但不是 LeetCode 官方样例 | 不适用于补全本项目的会员题样例输出 |

### 8.3 可行性判断与建议

1. **补全会员题“样例输出”**：
   - 仅靠 `exampleTestcases`（输入）无法知道官方期望输出；对多解题/浮点题/随机题，输出甚至不唯一。
   - 技术上有一种非官方路径：对每道会员题的 `exampleTestcases` 运行已通过（AC）的社区参考解，生成候选输出。但这需要：
     - 找到可靠 AC 解（社区解可能错误；会员题无官方解可对照）；
     - 处理多解（任意顺序/任意一个）、浮点容差、随机分布、设计题/交互题/自定义 Node 等；
     - 逐题人工审阅，并标注“社区推导、非官方”；
     - 注意许可证/署名与 LeetCode 条款。
   - **不建议**把该结果作为默认本地测试的“官方期望输出”；如确需，建议作为 `data/derived/` 的独立可选层，带来源与置信度，不混入 `problems.json` 的官方字段。
2. **补全会员题题面**：
   - 没有合法开放许可的权威来源；付费订阅/官方授权是唯一正规途径。
   - 本项目保持 `content=null`，生成页面时用标题 + 元数据 + 官方链接（`https://leetcode.cn/problems/<slug>/`）替代题面；如要覆盖少量高频会员题，建议人工编写摘要/链接，不复制全文。
3. **可立即采用的替代方案**：
   - 免费 412 题：题面、示例、官方输入与 metaData 完整，可直接生成 C++ 题解页和本地测试。
   - 会员 88 题：保留在题目目录/索引中，展示标题/难度/标签/官方链接和可用签名（`signatureReliable=true` 的 78 题）；无题面时生成“请前往力扣查看”占位说明；不生成本地断言测试（或仅做编译/签名骨架检查）。
   - 会员题中 10 道签名不可靠题（§6.9）：人工维护接口/桩或跳过。

## 9. 验收核对

- [x] 题号 1–500 完整：500/500，无缺号、无重复；`id` 为 int；`slug` 唯一 500 个。
- [x] 锚点断言通过：1=two-sum、2=add-two-numbers、146=lru-cache、208=implement-trie-prefix-tree、480=sliding-window-median、500=keyboard-row。
- [x] `jsonExampleTestcases` 为 list；`examples` 的 input/output 结构校验通过；不可靠示例不暴露。
- [x] 500/500 `exampleTestcases == "\n".join(jsonExampleTestcases)`；500/500 `sampleTestCase == jsonExampleTestcases[0]`。
- [x] 会员题无 content、无 codeSnippets；会员题 testcases/metaData 保留；非 C++ 17 题如实标记。
- [x] `metaData` 缺失 0；解析失败 0；`questionId` 500 个整数（10 个与前端题号不同，来自目录内部 ID）。
- [x] 设计题 41 题、函数题 442 题、C++ 题 395 题、会员题 88 题与数据统计一致。
- [x] 示例解析：395 道免费算法题可靠解析，943 个示例；391 对齐，4 个异常已列出；21 题使用英文示例并标注。
- [x] `scripts/fetch_data.py`：可重复执行、`--cache-only` 离线复现、目录/详情缓存、并发 ≤4、延迟/重试/退避、失败记录、完整性校验、原子写入。
- [x] 本次已验证：完整目录 GET（10:38 恢复后）、单题 GraphQL 查询（字段完整）、`--cache-only` 全量归一化；全量 `--refresh-details` 未重复执行（使用 lead 缓存，避免再次触发限流），脚本保留该路径。
- [x] `data/REPORT.md` 已包含全部要求的统计、清单、风险与开放数据集调查；未伪造会员题数据、未抓取/复制外部数据集。

## 10. 给后续 C++ 生成器的 5 条要点

1. **签名来源优先级**：`cppSnippet` > 设计题 `constructor/methods` > 会员非 manual 的 `metaData`；`signatureReliable=false` 的 10 题（157、158、271、277、281、285、426、428、431、489）必须人工提供接口/桩或跳过测试。不要用 manual 题的 `metaData.params/return` 直接生成 C++ 函数签名（278/374/237/470/133/138 等会多出/标错参数）。
2. **按 `isDesign` 分流并实现三类测试 harness**：41 道设计题中 34 题是“操作序列+参数矩阵”两行/例，281 是构造参数两行，271/297/341/428/431/449 是单行输入（Codec/Iterator/N 叉树/字符串数组）；不要统一按“每行一个参数”解析 `exampleTestcases`，更不要把 `examples` 与 `jsonExampleTestcases` 按索引直接 zip（38/204/205/365 不对齐）。
3. **自定义结构单独生成**：ListNode 26 题、TreeNode 48 题、Node 系列 10 题、NestedInteger 4 题、Trie 2 题、QuadTree 427；特别注意 138/426/430 不是 ListNode、116/117 不是 TreeNode、427 不是 `list<list<int>>`、271/428/431 的类名需要人工配置（Codec）。
4. **判题比较器按题型配置**：任意顺序 29 题用多重集比较；多解 8 题和随机 8 题需题特判/跳过；浮点 295/480（以及返回浮点的 4/50/478）用容差；`void`/原地 20+ 题检查副作用；交互 API 7 题需要预置桩；Database/Shell 17 题不生成 C++ 断言。
5. **展示与降级策略**：免费 412 题用 `contentHtml`（中文）和 `examples`；会员 88 题无题面/无样例输出，只展示标题/标签/官方链接和可靠签名，不伪造题面/输出；`topics.nameZh` 为 null 时回退 `name`；`hints` 仅英文可选展示；不要把会员题内容或 `data/raw` 全文对外再分发。

## 11. 后续修正记录（lead，2026-12-24）

- 题号 68（文本左右对齐）的题面示例输出在 HTML 转纯文本时被压缩了连续空格（第 5 节“943 个示例”中的该题输出曾因此失真）。`data/problems.json` 中已按题意重新计算并修正该题示例输出；`scripts/generate.py` 的 68 专用适配器也独立按输入计算期望，不依赖该字段。若重新运行 `fetch_data.py`，`html_to_text` 的空白压缩可能再次影响 68 的示例展示，但生成器测试仍正确。
- 本文档其余统计（500 题覆盖、C++ 题数、测试数）不受该修正影响。
