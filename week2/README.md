# 第二次实验　函数的定义、调用与调试

[总解决方案](VisualStudio项目/函数实验_12题.sln) · [报告目录](report/) · [Word](report/函数的定义、调用与调试_卫金男_2024301051244.docx) · [PDF](report/函数的定义、调用与调试_卫金男_2024301051244.pdf)

课件 03 的 12 个常规项目与 6 个诊断示例分开展示。打开总解决方案后可逐题设置启动项目。需要输入时按表中 `input.txt` 的顺序提供数据，横线表示没有额外的样例数据。

## 课堂练习

| 题目 | Visual Studio | 源码 | 样例输入 |
| --- | --- | --- | --- |
| 1　阶乘函数 | [单题方案](VisualStudio项目/01_factorial/01_factorial.sln) | [查看源码](src/课堂练习/01_factorial/main.cpp) | — |
| 2　引用传参交换变量 | [单题方案](VisualStudio项目/02_swap_reference/02_swap_reference.sln) | [查看源码](src/课堂练习/02_swap_reference/main.cpp) | [input.txt](VisualStudio项目/02_swap_reference/input.txt) |
| 3　绝对值函数重载 myabs | [单题方案](VisualStudio项目/03_abs_overload/03_abs_overload.sln) | [查看源码](src/课堂练习/03_abs_overload/main.cpp) | — |
| 4　不同参数个数的 Add 函数重载 | [单题方案](VisualStudio项目/04_add_overload/04_add_overload.sln) | [查看源码](src/课堂练习/04_add_overload/main.cpp) | — |
| 5　求和函数的默认参数 | [单题方案](VisualStudio项目/05_default_sum/05_default_sum.sln) | [查看源码](src/课堂练习/05_default_sum/main.cpp) | — |
| 6　内联函数求最大值 | [单题方案](VisualStudio项目/06_inline_max/06_inline_max.sln) | [查看源码](src/课堂练习/06_inline_max/main.cpp) | [input.txt](VisualStudio项目/06_inline_max/input.txt) |
| 7　内联函数计算圆面积 | [单题方案](VisualStudio项目/07_inline_circle/07_inline_circle.sln) | [查看源码](src/课堂练习/07_inline_circle/main.cpp) | — |

第三题按课堂更正统一使用 `myabs`，避免与同名库函数冲突。

## 教材与补充练习

| 题目 | Visual Studio | 源码 | 样例输入 |
| --- | --- | --- | --- |
| 3-07　整数相除 | [单题方案](VisualStudio项目/08_3_07_divide/08_3_07_divide.sln) | [查看源码](src/教材与补充/3-07_整数相除.cpp) | [input.txt](VisualStudio项目/08_3_07_divide/input.txt) |
| 3-09　判断质数 | [单题方案](VisualStudio项目/09_3_09_prime/09_3_09_prime.sln) | [查看源码](src/教材与补充/3-09_判断质数.cpp) | [input.txt](VisualStudio项目/09_3_09_prime/input.txt) |
| 3-10　最大公约数和最小公倍数 | [单题方案](VisualStudio项目/10_3_10_gcd_lcm/10_3_10_gcd_lcm.sln) | [查看源码](src/教材与补充/3-10_最大公约数和最小公倍数.cpp) | [input.txt](VisualStudio项目/10_3_10_gcd_lcm/input.txt) |
| 3-13　递归斐波那契 | [单题方案](VisualStudio项目/11_3_13_fibonacci/11_3_13_fibonacci.sln) | [查看源码](src/教材与补充/3-13_递归斐波那契.cpp) | [input.txt](VisualStudio项目/11_3_13_fibonacci/input.txt) |
| 3-15　递归重载求幂 | [单题方案](VisualStudio项目/12_3_15_power/12_3_15_power.sln) | [查看源码](src/教材与补充/3-15_递归重载求幂.cpp) | [input.txt](VisualStudio项目/12_3_15_power/input.txt) |

## 单独查看的诊断示例

[诊断解决方案](VisualStudio项目/diagnostics/诊断反例_含预期编译错误.sln) 中有 5 个故意保留的语法或调用错误，建议分别生成各项目。第 4 项用于观察隐式转换，允许编译时可能出现精度损失警告。

| 示例 | Visual Studio | 应观察的现象 |
| --- | --- | --- |
| [1　给阶乘传字符串](VisualStudio项目/diagnostics/01_fact_string/main.cpp) | [单题方案](VisualStudio项目/diagnostics/01_fact_string/01_fact_string.sln) | 字符串无法作为整数实参 |
| [2　省略阶乘参数](VisualStudio项目/diagnostics/02_fact_missing/main.cpp) | [单题方案](VisualStudio项目/diagnostics/02_fact_missing/02_fact_missing.sln) | 缺少必填参数 |
| [3　给阶乘多传实参](VisualStudio项目/diagnostics/03_fact_extra/main.cpp) | [单题方案](VisualStudio项目/diagnostics/03_fact_extra/03_fact_extra.sln) | 参数个数过多 |
| [4　给阶乘传入 3.14](VisualStudio项目/diagnostics/04_fact_double/main.cpp) | [单题方案](VisualStudio项目/diagnostics/04_fact_double/04_fact_double.sln) | 传入的值转换为整数 3，结果为 6 |
| [5　默认参数后还有必填参数](VisualStudio项目/diagnostics/05_default_not_trailing/main.cpp) | [单题方案](VisualStudio项目/diagnostics/05_default_not_trailing/05_default_not_trailing.sln) | 后续形参缺少默认值 |
| [6　跳过中间实参](VisualStudio项目/diagnostics/06_default_middle_omitted/main.cpp) | [单题方案](VisualStudio项目/diagnostics/06_default_middle_omitted/06_default_middle_omitted.sln) | `Init(, 20)` 语法错误 |
