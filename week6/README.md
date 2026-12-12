# 第六次实验　多态性

[单步调试原图](screenshots/README.md) · [报告第 8–15 页](<report/多态性_卫金男_2024301051244.pdf#page=8>)

[实验笔记](实验笔记.md) · [报告目录](report/)

课件 08 包含两个课堂案例和两道编程题。每个项目可独立打开，选择 Debug、x64 生成并运行。银行账户案例需要输入命令，其他三个项目使用程序内数据。

## 课堂练习

| 题目 | Visual Studio | 源码 | 运行记录 |
| --- | --- | --- | --- |
| 1　变步长梯形积分 | [单题方案](projects/01_Trapz/01_Trapz.sln) | [main.cpp](projects/01_Trapz/main.cpp) · [Trapzint.cpp](projects/01_Trapz/Trapzint.cpp) · [Trapzint.h](projects/01_Trapz/Trapzint.h) | [输出](projects/01_Trapz/output.txt) |
| 2　个人银行账户 | [单题方案](projects/02_Accounts/02_Accounts.sln) | [main.cpp](projects/02_Accounts/main.cpp) · [account.cpp](projects/02_Accounts/account.cpp) · [account.h](projects/02_Accounts/account.h) · [accumulator.h](projects/02_Accounts/accumulator.h) · [date.cpp](projects/02_Accounts/date.cpp) · [date.h](projects/02_Accounts/date.h) | [输出](projects/02_Accounts/output.txt) |

## 编程题

| 题目 | Visual Studio | 源码 | 运行记录 |
| --- | --- | --- | --- |
| 8-6　抽象图形类的面积与周长 | [单题方案](projects/03_Shape/03_Shape.sln) | [main.cpp](projects/03_Shape/main.cpp) · [Shape.cpp](projects/03_Shape/Shape.cpp) · [Shape.h](projects/03_Shape/Shape.h) | [输出](projects/03_Shape/output.txt) |
| 8-7　点的前缀和后缀自增、自减 | [单题方案](projects/04_Point/04_Point.sln) | [main.cpp](projects/04_Point/main.cpp) · [Point.cpp](projects/04_Point/Point.cpp) · [Point.h](projects/04_Point/Point.h) | [输出](projects/04_Point/output.txt) |

## 银行账户的两组输入

在 Visual Studio 启动账户项目时，调试参数会自动读取 `input.txt`。要切换样例，可在生成项目后进入 `projects/02_Accounts` 目录，用 Windows 命令提示符（cmd）分别执行下列命令。每次都从初始账户状态开始，结果直接显示在控制台。

```bat
build\02_Accounts.exe < input.txt
build\02_Accounts.exe < cases.txt
```

| 用途 | 命令文件 | 对应记录 |
| --- | --- | --- |
| 常规业务 | [input.txt](projects/02_Accounts/input.txt) | [output.txt](projects/02_Accounts/output.txt) |
| 日期、账户、金额、余额和额度异常，随后进行正常存取 | [cases.txt](projects/02_Accounts/cases.txt) | [cases-output.txt](projects/02_Accounts/cases-output.txt) |

第二组可核对程序遇到错误后能否继续执行。最后一笔存款和取款各为 10.50，三个账户的余额均回到 0.00，信用账户可用额度为 10000.00。
