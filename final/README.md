# 校园配送机器人寻路系统

[单步调试原图](screenshots/README.md) · [报告第 9–10 页](<report/校园配送机器人寻路系统_卫金男_2024301051244.pdf#page=9>)

高级语言程序设计综合实验，第 11 题。只需 Visual Studio 和 C++ 标准库，在本机控制台运行。

- [打开解决方案](CampusRoute/CampusRoute.sln)　选择 Debug、x64，按 Ctrl+F5。解压时请保留整个 CampusRoute 目录。
- [编译方法、存档格式和答辩准备](CampusRoute/README.md)　[复验过程和实际输出](verification/README.md)
- [PDF 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.pdf)　[Word 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.docx)　[高清逐页图](report/pages/)
- [算法对照表](verification/路线对照.png)　[对照表数据](verification/路线对照.csv)　[路线回放](路线回放.html)

## 运行演示

**[下载珞珈行 3.1 高清演示（MP4）](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v3.1/CampusRoute-3.1-demo-1440p.mp4)** · [GitHub 发布页](https://github.com/jnweiii/cpp-lab03-functions/releases/tag/campusroute-demo-v3.1)

视频时长 3 分 53 秒，分辨率 2560 × 1440，30 帧/秒，带中文步骤提示和 10 个章节，无音轨。录制时由脚本操作桌面版的真实界面。保存和重新启动分两次录制，使用同一份存档。

| 时间 | 演示内容 |
|---|---|
| 00:00 | 从宋卿体育馆出发，跟随配送车穿过樱园，观察三种算法的搜索过程。 |
| 01:30 | 把起点和终点改为行政楼和老图书馆，再撤销换站。 |
| 01:45 | 封闭樱花大道第 11 行第 21 列，比较 A*、BFS 和 Dijkstra 给出的绕行路线。 |
| 02:05 | 单步跟踪第 27 次出队时的前驱更新，查看路径坐标。 |
| 02:21 | 保存地图和起终点，退出程序。 |
| 02:29 | 启动新进程，导入存档，确认路线从默认的 34 步恢复为绕行的 74 步。 |
| 02:37 | 测试空地图、障碍绕行、狭长通道、终点不可达和起终点重合。 |
| 03:03 | 验证重名提示，新建地图、添加障碍并删除临时任务。 |
| 03:26 | 运行自动测试，核对校园九个站点之间的 81 组起终点。 |
| 03:38 | 回到樱园地图，跟车查看沿湖绕行路段。 |

视频展示珞珈行 3.1 桌面界面。本目录的 Visual Studio 工程与报告对应控制台版，可对照[控制台版原录屏](CampusRoute-demo.mp4)查看下文的菜单操作。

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
