# 单步调试记录

在 Visual Studio 中打开对应的单题解决方案，选择 Debug、x64。打开所列源文件，在表中第一处行号按 F9，再用 F5 运行。黄色箭头表示即将执行的语句。按 F10 执行一步，对照第二张图。图中出现的地址随进程改变，应比较同一次运行中各地址的关系。

| 题目 | 文件与行号 | 单步前 | 单步后 |
|---|---|---|---|
| 派生类参数与基类默认值 | main.cpp，第 28 至 29 行 | [断点](01_BaseDefault_before.png) | [执行后](01_BaseDefault_after.png) |
| 为第二个对象显式赋值 | main.cpp，第 35 至 36 行 | [断点](02_ImplicitBase_before.png) | [执行后](02_ImplicitBase_after.png) |
| 向基类构造函数传参 | main.cpp，第 35 至 36 行 | [断点](03_RequiredBase_before.png) | [执行后](03_RequiredBase_after.png) |
| 按类名调用两个基类的同名函数 | main.cpp，第 31 至 32 行 | [断点](04_BaseOrder_before.png) | [执行后](04_BaseOrder_after.png) |
| 基类和成员对象的构造次序 | main.cpp，第 31 至 32 行 | [断点](05_MemberOrder_before.png) | [执行后](05_MemberOrder_after.png) |
| 正方形复用矩形的宽与高 | main.cpp，第 9 至 10 行 | [断点](06_7_5_Area_before.png) | [执行后](06_7_5_Area_after.png) |
| 同一对象的两种指针类型 | main.cpp，第 18 至 20 行 | [断点](07_7_11_Binding_before.png) | [执行后](07_7_11_Binding_after.png) |
| 通过基类指针修改同一成员 | main.cpp，第 22 至 23 行 | [断点](08_7_15_Pointer_before.png) | [执行后](08_7_15_Pointer_after.png) |
