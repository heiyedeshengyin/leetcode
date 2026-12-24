# 192. 统计词频 (Word Frequency)

- 难度：中等
- 类型：Shell
- 链接：https://leetcode.cn/problems/word-frequency/

本题是 Shell 题，没有 C++ 算法函数签名，因此本工作区不为它生成可编译的 C++ 模板。
你可以在上面的链接中用 SQL/Shell 完成，或参考对应题解；工作区内保留此说明以维持 1–500 的完整编号。

## 原始题面（来自本地缓存）

写一个 bash 脚本以统计一个文本文件 words.txt 中每个单词出现的频率。

为了简单起见，你可以假设：

	- words.txt只包括小写字母和 ' ' 。

	- 每个单词只由小写字母组成。

	- 单词间由一个或多个空格字符分隔。

示例:

假设 words.txt 内容如下：

the day is sunny the the
the sunny is is

你的脚本应当输出（以词频降序排列）：

the 4
is 3
sunny 2
day 1

说明:

	- 不要担心词频相同的单词的排序问题，每个单词出现的频率都是唯一的。

	- 你可以使用一行 Unix pipes 实现吗？
