# 单步调试记录

在 Visual Studio 中打开对应的单题解决方案，选择 Debug、x64。打开所列源文件，在表中第一处行号按 F9，再用 F5 运行。黄色箭头表示即将执行的语句。按 F10 执行一步，对照第二张图。图中出现的地址随进程改变，应比较同一次运行中各地址的关系。

| 题目 | 文件与行号 | 单步前 | 单步后 |
|---|---|---|---|
| 梯形积分近似值的更新 | Trapzint.cpp，第 27 至 28 行 | [断点](01_Trapz_before.png) | [执行后](01_Trapz_after.png) |
| 基类指针数组与账户对象的对应关系 | main.cpp，第 13 至 14 行 | [断点](02_Accounts_before.png) | [执行后](02_Accounts_after.png) |
| 通过图形指针计算矩形周长 | main.cpp，第 16 至 17 行 | [断点](03_Shape_before.png) | [执行后](03_Shape_after.png) |
| 后缀自增对原对象和引用的影响 | main.cpp，第 10 至 11 行 | [断点](04_Point_before.png) | [执行后](04_Point_after.png) |
