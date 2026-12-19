# 校园配送机器人寻路系统

[单步调试原图](screenshots/README.md) · [报告第 30 页](<report/校园配送机器人寻路系统_卫金男_2024301051244.pdf#page=30>)

高级语言程序设计综合实验，第 11 题。

**[在线体验珞珈行 4.0](https://notix.cn/campusroute/)**　·　[原题演示](https://notix.cn/campusroute/classic/)　·　[下载完整录屏](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v4.0/CampusRoute-4.0-Web-Chrome-1440p60.mp4)　·　[演示时间表](#运行演示)

### 在浏览器中体验

1. **看校园配送。** 打开全景地图，点击右上角的「十二景巡演」。配送车从武汉大学牌楼出发，在于刚·宋晓楼和东门停靠，经过樱园、九一二操场和凌波门。巡演中可以暂停、跳到指定地点，也可以按 Esc 退出。
2. **试一次封路。** 回到「配送规划」，点击「试一处封路」，观察改道前后的路线与步数。切换 A*、BFS 和 Dijkstra，比较三种算法找到的最短路径。
3. **复现第 11 题。** 点击「原题演示」，在「武汉大学 · 樱园」任务中选择「路障」，封闭樱花大道第 11 行第 21 列。路线从 34 步变为 74 步。可以逐步查看搜索过程，也可以点击「完整演示」自动回放操作。

网页通过 WebAssembly 在浏览器里运行 C++ 寻路算法。原题演示保留 30 行、40 列的网格上限，按上下左右四个方向移动，每步代价为 1。手动操作时，「保存」会下载 TXT 文件，「导入」可以读回地图和起终点。自动演示使用独立的浏览器存档，刷新页面后读回并复算。

## 源码与报告

本目录提供控制台工程，可用 Visual Studio 和 C++ 标准库编译。35 页报告还介绍了校园全景、原题演示和单步调试。附录 C 中的途经站优化在本地扩展中验证，线上 4.0 按选定的站序配送。

- [打开解决方案](CampusRoute/CampusRoute.sln)　选择 Debug、x64，按 Ctrl+F5。解压时请保留整个 CampusRoute 目录。
- [编译方法、存档格式和答辩准备](CampusRoute/README.md)　[复验过程和实际输出](verification/README.md)
- [PDF 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.pdf)　[Word 报告](report/校园配送机器人寻路系统_卫金男_2024301051244.docx)　[旧版报告逐页图](report/pages/)
- [算法对照表](verification/路线对照.png)　[对照表数据](verification/路线对照.csv)　[路线回放](路线回放.html)

## 运行演示

**[下载 4.0 完整录屏（MP4，约 654 MB）](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v4.0/CampusRoute-4.0-Web-Chrome-1440p60.mp4)**　·　[GitHub 发布页](https://github.com/jnweiii/cpp-lab03-functions/releases/tag/campusroute-demo-v4.0)　·　[在线体验](https://notix.cn/campusroute/)　·　[原题演示](https://notix.cn/campusroute/classic/)

全片 4 分 54.9 秒，2560 × 1440，60 帧/秒，无音轨，内含 31 个章节。录屏在本机 Chrome 中自动操作，地址栏显示本地预览地址。画面按演示时间轴采集后恢复正常速度，保留标签页、书签和地址栏，剪去了浏览器调试提示条。

| 时间 | 演示内容 |
| --- | --- |
| 00:00 | 规划配送路线，试封道路，对照三种算法并撤销路障 |
| 00:18 | 武汉大学牌楼，开始十二景巡演 |
| 00:38 | 于刚·宋晓楼，00:47 转到东门 |
| 01:01 | 落英湖畔与万林艺术博物馆 |
| 01:20 | 樱花大道、老斋舍和老图书馆 |
| 01:45 | 九一二操场与运动场边 |
| 02:02 | 湖滨路封闭，重新规划路线 |
| 02:22 | 凌波门栈桥与珞珈山水塔 |
| 02:50 | 原题演示，切换站点并撤销 |
| 03:01 | 封闭樱花大道，原路线 34 步，改道后 74 步 |
| 03:12 | 对照 BFS 和 Dijkstra，逐步跟踪前驱与坐标 |
| 03:32 | 保存地图和起终点，刷新页面后读回 |
| 03:45 | 测试空地图、绕行、狭长通道、不可达和起终点重合 |
| 04:08 | 检查重名，创建地图，添加路障并删除临时任务 |
| 04:31 | C++ 自动验证与 9 个站点的 81 组起终点测试 |
| 04:41 | 跟车回放与验证结果 |

### 历史录屏

- [网页版 3.1 录屏（03:44）](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v3.1/CampusRoute-3.1-Web-Chrome.mp4)展示樱园路线与原有操作流程。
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
