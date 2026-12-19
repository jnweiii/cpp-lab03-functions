# 高级语言程序设计实验作业

姓名：卫金男  
学号：2024301051244  
专业：人工智能专业

**珞珈行 4.0 · 校园配送机器人**　[在线体验](https://notix.cn/campusroute/) · [原题演示](https://notix.cn/campusroute/classic/) · [下载录屏](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v4.0/CampusRoute-4.0-Web-Chrome-1440p60.mp4) · [演示时间表](final/README.md#运行演示)

在武汉大学全景地图中点击「十二景巡演」，沿配送路线看于刚·宋晓楼、老图书馆和九一二操场。要亲自设置路障或跟踪搜索过程，可直接进入「原题演示」。

## 作业目录

按实验课提交次数编排。课件 01、02 合为一次，课件 04、05 合为一次且按群通知只交 05。因此实验 08 放在 week6。

| 目录 | 实验内容 | 报告 |
|---|---|---|
| [week1](week1/README.md) | 课件 01、02　开发环境和简单程序 | [PDF](<week1/report/开发环境使用与C++简单程序设计_卫金男_2024301051244.pdf>) · [Word](<week1/report/开发环境使用与C++简单程序设计_卫金男_2024301051244.docx>) |
| [week2](week2/README.md) | 课件 03　函数与调试 | [PDF](<week2/report/函数的定义、调用与调试_卫金男_2024301051244.pdf>) · [Word](<week2/report/函数的定义、调用与调试_卫金男_2024301051244.docx>) |
| [week3](week3/README.md) | 课件 05　数据的共享与保护，含 5-16 补题 | [PDF](<week3/report/数据的共享与保护_卫金男_2024301051244.pdf>) · [Word](<week3/report/数据的共享与保护_卫金男_2024301051244.docx>) · [5-16 PDF](<week3/report/5-16_编译与链接.pdf>) · [5-16 Word](<week3/report/5-16_编译与链接.docx>) |
| [week4](week4/README.md) | 课件 06　数组、指针和字符串 | [PDF](<week4/report/数组、指针和字符串_卫金男_2024301051244.pdf>) · [Word](<week4/report/数组、指针和字符串_卫金男_2024301051244.docx>) |
| [week5](week5/README.md) | 课件 07　类的继承，5 个课堂练习与 3 道编程题 | [PDF](<week5/report/类的继承_卫金男_2024301051244.pdf>) · [Word](<week5/report/类的继承_卫金男_2024301051244.docx>) |
| [week6](week6/README.md) | 课件 08　多态性，2 个课堂实例与 2 道编程题 | [PDF](<week6/report/多态性_卫金男_2024301051244.pdf>) · [Word](<week6/report/多态性_卫金男_2024301051244.docx>) |
| [final](final/README.md) | 综合实验 11　校园配送机器人寻路 | [在线体验](https://notix.cn/campusroute/) · [原题演示](https://notix.cn/campusroute/classic/) · [下载录屏](https://github.com/jnweiii/cpp-lab03-functions/releases/download/campusroute-demo-v4.0/CampusRoute-4.0-Web-Chrome-1440p60.mp4) · [演示时间表](final/README.md#运行演示) · [PDF](<final/report/校园配送机器人寻路系统_卫金男_2024301051244.pdf>) · [Word](<final/report/校园配送机器人寻路系统_卫金男_2024301051244.docx>) |

## 单步调试

每组图记录同一次运行中断点处和执行一步后的状态。报告附录标出了执行语句，并列出当时的变量值。下表链接可查看未标注的完整原图。

| 主题 | 原图 | 报告页码 |
| --- | --- | --- |
| 继承与构造顺序 | [8 组](week5/screenshots/README.md) | 13–28 |
| 多态与运算符重载 | [4 组](week6/screenshots/README.md) | 8–15 |
| 校园配送机器人 A* 路径回溯 | [1 组](final/screenshots/README.md) | 30 |

## 查看和运行

- 在各项目目录打开 .sln 文件，使用 Visual Studio 的 C++ 桌面开发环境。新项目选择 Debug 和 x64。不同题目分别生成，避免将多个 main 链接进同一程序。
- 共 8 份报告，合计 190 页。请以表中的 PDF 和 Word 为准，各目录下的 `report/pages` 保留了早期版本的逐页图。
- 第三次实验请配合 [5-16 补充报告](week3/report/5-16_编译与链接.pdf) 阅读。5-16 的 A、B、D 三个工程和独立的 diagnostics 项目有意复现错误，预期诊断见各题说明。
- [第七章笔记](week5/实验笔记.md)和[第八章笔记](week6/实验笔记.md)列出了各题的断点和观察值。代码节选及标准输出采用可复制文字。
- [综合实验演示说明](final/README.md)　[路线回放](final/路线回放.html)　[复验记录](final/verification/README.md)

## 前两次实验的运行说明

- `week1`：环境熟悉与 C++ 简单程序设计。共24个独立项目，包括2个环境示例、14个课堂示例和8道编程作业。兔子题放在本周，按教师更正要求使用循环和变量替换。
- `week2`：函数的定义、调用与调试。共12个正常项目和6个单独存放的诊断示例，绝对值重载已按教师要求命名为 `myabs`。

[第一周独立源码](week1/src/) · [第二周独立源码](week2/src/)

### 在 Visual Studio 中运行

1. 分别打开 `week1/VisualStudio项目/第一周_环境与简单程序设计.sln` 或 `week2/VisualStudio项目/函数实验_12题.sln`。
2. 选择 `Debug | x64`，右键需要运行的项目，选择“设为启动项目”。每个项目只有一个 `main`，不要把所有题的源码放进同一个项目生成。
3. 按 `Ctrl+F5` 生成并运行；需要输入的题目，可按该项目 `input.txt` 中的样例手动输入。设置断点后用 `F5` 启动，`F10` 逐过程，`F11` 逐语句进入函数。

项目使用 Visual Studio 2026、MSVC v145（工具版本14.51.36231）、Windows SDK 10.0、C++17 和 UTF-8。仓库不包含个人 `.vcxproj.user` 调试配置。

### 结果文件

`cli_sample_output.txt` 是实际 MSVC 命令行验证时保存的标准输出，不是 Visual Studio 界面截图。若项目附有 `output.txt`，它是另行在 Visual Studio 中运行后保存的标准输出文件；编辑器中打开该文件也不等同于实时控制台画面。输入输出重定向属于个人调试设置，未随项目上传。

第二周的 `diagnostics` 目录是独立反例：其中5个项目预期编译失败，另1个用于观察浮点数转整数的警告。它们不在12题正常程序的总解决方案中。
