# 第五次实验　类的继承

[单步调试原图](screenshots/README.md) · [报告第 13–28 页](<report/类的继承_卫金男_2024301051244.pdf#page=13>)

[实验笔记](实验笔记.md) · [报告目录](report/)

课件 07 的 5 个课堂练习和 3 道编程题各有一个解决方案。打开相应 `.sln`，选择 Debug、x64 生成并运行。各题使用程序内的数据，无需键盘输入。实验笔记中列有课件页码、预期结果和建议断点。

## 课堂练习

| 题目 | Visual Studio | 源码 | 运行记录 |
| --- | --- | --- | --- |
| 1　基类默认构造函数 | [单题方案](projects/01_BaseDefault/01_BaseDefault.sln) | [main.cpp](projects/01_BaseDefault/main.cpp) | [输出](projects/01_BaseDefault/output.txt) |
| 2　基类未声明构造函数 | [单题方案](projects/02_ImplicitBase/02_ImplicitBase.sln) | [main.cpp](projects/02_ImplicitBase/main.cpp) | [输出](projects/02_ImplicitBase/output.txt) |
| 3　基类只有带参构造函数 | [单题方案](projects/03_RequiredBase/03_RequiredBase.sln) | [main.cpp](projects/03_RequiredBase/main.cpp) | [输出](projects/03_RequiredBase/output.txt) |
| 4　多继承的构造与析构顺序 | [单题方案](projects/04_BaseOrder/04_BaseOrder.sln) | [main.cpp](projects/04_BaseOrder/main.cpp) | [输出](projects/04_BaseOrder/output.txt) |
| 5　基类与成员对象的构造顺序 | [单题方案](projects/05_MemberOrder/05_MemberOrder.sln) | [main.cpp](projects/05_MemberOrder/main.cpp) | [输出](projects/05_MemberOrder/output.txt) |

## 编程题

| 题目 | Visual Studio | 源码 | 运行记录 |
| --- | --- | --- | --- |
| 7-5　矩形、圆和正方形的面积 | [单题方案](projects/06_7_5_Area/06_7_5_Area.sln) | [main.cpp](projects/06_7_5_Area/main.cpp) · [Shapes.cpp](projects/06_7_5_Area/Shapes.cpp) · [Shapes.h](projects/06_7_5_Area/Shapes.h) | [输出](projects/06_7_5_Area/output.txt) |
| 7-11　非虚成员函数的调用 | [单题方案](projects/07_7_11_Binding/07_7_11_Binding.sln) | [main.cpp](projects/07_7_11_Binding/main.cpp) | [输出](projects/07_7_11_Binding/output.txt) |
| 7-15　多继承下的指针转换与释放 | [单题方案](projects/08_7_15_Pointer/08_7_15_Pointer.sln) | [main.cpp](projects/08_7_15_Pointer/main.cpp) | [输出](projects/08_7_15_Pointer/output.txt) |

## 诊断和调试

- 练习 2 在给 `a` 赋值后才读取它，避免以未初始化的数值作为实验结果。
- 练习 3 默认运行修正版。单独定义 `SHOW_MISSING_BASE_CALL` 编译时，原写法在第 16、17 行触发 C2512，详见[编译诊断](projects/03_RequiredBase/missing_base.txt)。
- 7-15 只运行正确的指针转换。可在第 22 行比较 `&pd->y` 与 `&pb->y`，按 F10 后检查两处的值是否同时从 2 变为 3.5。
