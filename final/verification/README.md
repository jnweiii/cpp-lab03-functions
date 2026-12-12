# 寻路系统复验记录

复验时创建空目录，只复制 `CampusRoute` 中的 4 个 .cpp、2 个 .h、解决方案、项目文件和 data 下的 4 个文本文件。按 [inputs.sha256](inputs.sha256) 中的 SHA-256 核对全部 12 份输入，没有复制编译产物或存档。用 Visual Studio 的 MSBuild 以 Debug、x64 重新生成，见 [build.txt](build.txt)。编译日志中的项目根路径已换成相对路径。

以下命令在上述**测试副本**的根目录用 cmd 执行。每次均重新启动程序，测试输入通过文件或标准输入传入，因此程序的标准输出中不回显按键。下表中的斜线表示换行，最后一行也要回车。

| 测试 | 命令或输入 | 输出 |
| --- | --- | --- |
| 自检 | `build\CampusRoute.exe --test` | [test.txt](test.txt) |
| 封闭通道 | `build\CampusRoute.exe --demo` | [demo.txt](demo.txt) |
| 无存档时选择重载 | 9 / 0 | [missing_save.txt](missing_save.txt) |
| 障碍切换、新建、改目的地、保存、删除后重载 | `build\CampusRoute.exe < data\demo.txt` | [interactive.txt](interactive.txt) 和 [该次存档](campus.txt) |
| 退出再开，载入并查询 | `build\CampusRoute.exe < data\reload.txt` | [reload.txt](reload.txt) |
| 非法输入和重名 | `build\CampusRoute.exe < data\invalid.txt` | [invalid.txt](invalid.txt) |
| 将六张初始图覆盖写入原存档再重载 | 8 / y / 9 / 0 | [replace_save.txt](replace_save.txt) |
| 拒绝错误存档，仍可查询原任务 | 换成下方错误存档后输入 9 / 3 / detour / 0 | [damaged_save.txt](damaged_save.txt) |
| 空任务集、新建同点任务、保存再重载 | 将存档改为单行 `CAMPUS1 0`，输入 9 / 7 / 2 / a 1 1 / 1 1 1 1 / 8 / y / 9 / 0 | [empty_save.txt](empty_save.txt) |

九次运行的退出码均为 0。交互项另检查了对应的提示和任务结果。例如，`detour` 中的缺口由 (5,4) 移到 (3,4) 后，重启载入得到的路线长度为 6。错误存档故意把四步路线写成三步，复算后应拒绝它。

```text
CAMPUS1 1
bad 2 3 1 1 1 3
.#.
...
RESULT 3 5 0 3 4 5 2
```

## 首轮自检发现的错误

[初次自检](initial_tunnel_check.txt) 在窄道处返回 1。最初的人工预期值是 20。把地图拆成三段横向通道，每段都跨越 7 个格子，计 6 步，另有两次从一行通道下移到下一行通道，每次 2 步，合计 22 步。三种算法均走满通道中的 23 个格子。修正了测试预期值，搜索逻辑保持原样，重新复制到空目录后得到上表结果。
