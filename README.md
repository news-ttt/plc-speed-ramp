# plc-speed-ramp

用于 PLC 用户库接入演示的微型 C 语言速度渐变算法。只有一个函数，无第三方依赖、动态内存、文件操作或内部状态。源码兼容 C99 和 C++11，采用 MIT 许可证。

## 接口

```c
#include "speed_ramp.h"
int32_t speed_ramp_step(int32_t current, int32_t target, int32_t max_step);
```

三个参数与返回值均为有符号 32 位整数，对应 PLC `DINT`。

- `current`：当前速度。
- `target`：目标速度，可以为负，支持反向。
- `max_step`：每次调用允许的最大变化量。零或负数时保持当前速度。
- 返回下一次速度，不会越过目标。调用方保存返回值，下一周期再传入。

例如每周期调用一次，初始速度为 0，目标为 100，步长为 5：

```text
0 → 5 → 10 → … → 95 → 100 → 100
```

将目标改为 0 后，每次减少 5；将目标改为 -100，可连续减速并反向。步长是“每次调用的变化量”，不是“每秒的加速度”；相同参数下，任务周期越短，实际变化越快。

## 本地验证

在仓库根目录使用 GCC 或 Clang：

```sh
mkdir -p build
cc -std=c99 -Wall -Wextra -Werror -I. speed_ramp.c tests/test_speed_ramp.c -o build/test_speed_ramp
./build/test_speed_ramp
```

期望输出 `speed_ramp: all tests passed`。测试覆盖渐变序列、减速、反向、到达目标、非正步长、32 位极值，以及小范围穷举边界。

## Wasom IDE 演示提示词

分两次发送：先建工程，待创建完成并打开后，在新工程中发送第二条，避免只完成建工程就结束。

**第一条：**

> 创建并打开名为 SpeedRampDemo 的 PLC 工程，不连接真实 PLC。

**第二条：**

> 在当前 SpeedRampDemo 工程中，通过源码获取工具从 https://github.com/news-ttt/plc-speed-ramp 获取最新提交，阅读 README 和许可证，只导入 speed_ramp.c、speed_ramp.h，并保留许可证和来源记录。创建 C/C++ 用户库 RampCore，添加返回 DINT 的函数 RampStep，输入 Current、Target、MaxStep 均为 DINT，原生实现调用 speed_ramp_step，不要另写一份算法。创建 ST 用户库 RampLogic，添加功能块 FB_RampControl：输入 Enable 为 BOOL、Target 和 MaxStep 为 DINT，输出 Speed 为 DINT，初始为 0；每周期调用 RampCore.RampStep 并保存返回值，Enable 为 FALSE 时将目标设为 0，按同一步长减速。建立所需库依赖。创建 LD 主程序 Main，周期调用 FB_RampControl，初始 Enable 为 FALSE、Target 为 100、MaxStep 为 5，将 Main 加入 100 ms 周期任务。先完成实际实现，再按依赖顺序编译用户库和工程；依据真实诊断修正，不以创建空库代替完成。不创建 CFC，不连接真实 PLC。

只需导入根目录的 `.c`、`.h`；`tests/` 用于验证算法，不导入 PLC 用户库。

### 录屏检查点

1. 展示获取的源码、许可证、来源记录以及 LD 主程序 → ST 功能块 → C 函数的调用关系。
2. 确认两份用户库和工程编译通过。
3. 如使用离线仿真，Enable 置 TRUE 后 Speed 每 100 ms 增加 5，约 2 秒达到 100；置 FALSE 后平滑回到 0。离线仿真能力及周期配置需在 IDE 中另行验证，编译成功不代表运行验证通过。

这是设定值渐变演示，不包含真实轴控制、急停或安全功能；Enable 关闭表示按步长减速。
