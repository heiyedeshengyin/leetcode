# 181. 超过经理收入的员工 (Employees Earning More Than Their Managers)

- 难度：简单
- 类型：数据库（SQL）
- 链接：https://leetcode.cn/problems/employees-earning-more-than-their-managers/

本题是 数据库（SQL） 题，没有 C++ 算法函数签名，因此本工作区不为它生成可编译的 C++ 模板。
你可以在上面的链接中用 SQL/Shell 完成，或参考对应题解；工作区内保留此说明以维持 1–500 的完整编号。

## 原始题面（来自本地缓存）

表：Employee

+-------------+---------+
| Column Name | Type    |
+-------------+---------+
| id          | int     |
| name        | varchar |
| salary      | int     |
| managerId   | int     |
+-------------+---------+
id 是该表的主键（具有唯一值的列）。
该表的每一行都表示雇员的ID、姓名、工资和经理的ID。

编写解决方案，找出收入比经理高的员工。

以 任意顺序 返回结果表。

结果格式如下所示。

示例 1:

输入:
Employee 表:
+----+-------+--------+-----------+
| id | name  | salary | managerId |
+----+-------+--------+-----------+
| 1  | Joe   | 70000  | 3         |
| 2  | Henry | 80000  | 4         |
| 3  | Sam   | 60000  | Null      |
| 4  | Max   | 90000  | Null      |
+----+-------+--------+-----------+
输出:
+----------+
| Employee |
+----------+
| Joe      |
+----------+
解释: Joe 是唯一挣得比经理多的雇员。
