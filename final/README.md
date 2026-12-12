# 校园配送机器人寻路系统

[单步调试原图](screenshots/README.md) · [报告第 9–10 页](<report/校园配送机器人寻路系统_卫金男_2024301051244.pdf#page=9>)

高级语言程序设计综合实验，第 11 题。只需 Visual Studio 和 C++ 标准库，在本机控制台运行。

- [打开解决方案](CampusRoute/CampusRoute.sln)　选择 Debug、x64，按 Ctrl+F5。解压时请保留整个 CampusRoute 目录。
- [编译方法、存档格式和答辩准备](CampusRoute/README.md)　[复验过程和实际输出](verification/README.md)
- [PDF 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.pdf)　[Word 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.docx)　[高清逐页图](report/pages/)
- [算法对照表](verification/路线对照.png)　[对照表数据](verification/路线对照.csv)　[路线回放](路线回放.html)

## 用一个任务演示改道

1. 在菜单选 3，输入 detour。沿南侧通道绕行十步。
2. 选 5，输入 5 4。南门关闭，终点不可达。
3. 选 5，输入 3 4。中门打开，直行六步。
4. 选 8，输入 y 并退出。启动新进程，选 9 再查 detour，核对新路线仍为六步。

程序从项目目录读取 data/cases.txt。生成后，在该目录的命令提示符里分别执行以下两条命令，即可重放验证与自动演示。

~~~bat
build\CampusRoute.exe --test
build\CampusRoute.exe --demo
~~~

路线回放使用程序保存的实际坐标，可以逐格查看。它只用于解说，搜索、编辑和存档均在 C++ 程序里完成。
