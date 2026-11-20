# c51 — STC89C52RC 实验板工程

## 硬件

- 核心板：STC-Pad F-01 VER 1.4（中国计量大学），STC89C52RC，11.0592 MHz，12T
- 下载：板载 CH340 → Windows 设备 COM9；**烧录靠冷启动**（拨板子电源开关，勿拔 USB，RST 无效）
- 数码管：6 位共阳，P0 段码总线，P2.5=段锁存 LE，P2.4=位锁存 LE；段码表见源码
- LED：8 颗红色，P0 拉低点亮
- 按键：K1~K6 → P3.2~P3.7；蜂鸣器、三色 LED 在板载 F-01 模块上（PB 区）

## 目录

```
src/     作业源码（main.c=数码管滚动学号；liushui.c=流水灯；calc.c=矩阵键盘计算器；
         int0_toggle.c/int0_int1.c/int0_int1_delay.c=实验五外部中断三问）
tests/   找口/极性/外设测试程序（烧过实板验证）
tools/   probe_model.py：STC 握手探测（2400 波特，发 0x7F 流等芯片自报）
logs/    历次烧录与探测输出
build/   仅保留 .hex 成品（中间产物已清理）
HANDOFF.md  交接状态与待办
```

## 编译与烧录

```bash
./build.sh src/main.c          # 仅编译，产物 build/main.hex
./build.sh src/main.c --burn   # 编译并进入烧录等待，届时拨板子电源开关
```

工具链：Keil C51 V9.52（D:\Keil，Eval 版限 2KB 代码）+ stcgal 1.10（`python -m stcgal -P stc89 -p COM9`，握手 2400 波特）。

## 已验收实验

1. 流水灯（P0，低电平点亮，逐位左移循环）
2. 数码管静态 "2018"（动态扫描，1/4 占空比提亮版）
3. 学号滚动显示（6 位窗口滑过 10 位学号，1.2s/屏，左滑方向；源码内为示例占位号）
4. 简易计算器（F-09 4×4 键盘 + 6 位数码管，int 加减；实板验证通过）
5. 外部中断（实验五）：INT0 单键翻转含软件防抖、K1 点亮/K2 熄灭、10 s 长延时与优先级嵌套
   （int0_int1_delay.c 改 IP 一行切换 低低/低高/高低/高高 四种配置；前两问已烧录，第三问已编译待实板记录）
