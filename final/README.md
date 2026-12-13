# 校园配送机器人寻路系统

[单步调试原图](screenshots/README.md) · [报告第 9–10 页](<report/校园配送机器人寻路系统_卫金男_2024301051244.pdf#page=9>)

高级语言程序设计综合实验，第 11 题。

**[打开珞珈行网页版](https://notix.cn/campusroute/)**　·　**[下载 Chrome 演示录像](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v3.1/CampusRoute-3.1-Web-Chrome.mp4)**

在电脑浏览器打开网页，点击左下角的“完整演示”即可看完全程，按 Esc 可退出。也可以自己动手，在“武汉大学 · 樱园”任务中选“路障”，封闭樱花大道第 11 行第 21 列。路线会从 34 步变为 74 步。切换 A*、BFS 和 Dijkstra，对照最短步数和搜索范围。

网页通过 WebAssembly 在浏览器里运行 C++ 寻路算法。手动操作时，“保存”会下载 TXT 文件，“导入”可以重新读取。自动演示使用独立的浏览器存档，刷新页面后读回并复算。

## 源码与报告

本目录的工程和实验报告对应控制台版，本机编译只需要 Visual Studio 和 C++ 标准库。

- [打开解决方案](CampusRoute/CampusRoute.sln)　选择 Debug、x64，按 Ctrl+F5。解压时请保留整个 CampusRoute 目录。
- [编译方法、存档格式和答辩准备](CampusRoute/README.md)　[复验过程和实际输出](verification/README.md)
- [PDF 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.pdf)　[Word 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.docx)　[高清逐页图](report/pages/)
- [算法对照表](verification/路线对照.png)　[对照表数据](verification/路线对照.csv)　[路线回放](路线回放.html)

## 运行演示

**[网页版录屏（MP4）](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v3.1/CampusRoute-3.1-Web-Chrome.mp4)**　·　[在线体验](https://notix.cn/campusroute/)　·　[所有视频](https://github.com/jnweiii/cpp-lab03-functions/releases/tag/campusroute-demo-v3.1)

时长 03:44，2560 × 1440，30 帧/秒，中文步骤提示，无音轨。在 Chrome 中录制了线上站点的“完整演示”，网页自动执行操作并显示指针。视频略去浏览器调试提示和刷新时的加载等待。

| 时间 | 演示内容 |
|---|---|
| 00:00 | 武汉大学樱园 · 校园配送机器人 |
| 00:21 | 对比 A*、BFS 与 Dijkstra 的搜索过程 |
| 00:35 | 校园巡游 · 前方施工与重新规划 |
| 01:29 | 换站并撤销 · 行政楼到老图书馆 |
| 01:42 | 封闭樱花大道 · 34 步改道为 74 步 |
| 01:59 | 单步跟踪前驱更新，检查路径坐标 |
| 02:16 | 保存任务并刷新页面 |
| 02:24 | 读回存档，复算封路后的最短路径 |
| 02:29 | 五类地图 · 空地图、绕行、通道、不可达和起终点重合 |
| 02:54 | 校验重名，创建地图、设置路障并删除测试任务 |
| 03:18 | 运行 C++ 自动测试 |
| 03:23 | 核对九个站点的 81 组起终点 |
| 03:29 | 跟车回放和验证结果 |

### 其他版本

- [桌面版 3.1 录屏（03:53）](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v3.1/CampusRoute-3.1-demo-1440p.mp4)演示了如何在退出程序后重新打开存档。
- [控制台版原录屏](CampusRoute-demo.mp4)对应下文的菜单操作。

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
