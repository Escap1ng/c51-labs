# 交接要点（2026-11-13）

只记录从代码和 README 里看不出来的事实与结论。

## 硬件实测结论（含已否证的猜测）

- 数码管：P0 段码总线 + 两片 74HC573，P2.4 = 位锁存 LE，P2.5 = 段锁存 LE。曾按 TX-1C 习惯猜 P2.6/P2.7，实测全灭，已否证。
- 8 颗 LED 在 P0（低电平点亮），不在 P1；P1 全部留给键盘。
- F-09 4×4 键盘接 P1：P1.0~P1.3 = 行（上→下），P1.4~P1.7 = 列（左→右）；J4 选 INT0(P3.2)，J1~J3 选 P1。程序用轮询扫描，INT0 不参与逻辑。
- 亮度上限：1/6 占空比 + 5.1K 段电阻决定，软件无法再提亮；唯一办法是减少同时扫描的位数（曾用 1/4 占空比显示 "2018"）。

## 烧录与工具链的坑

- 冷启动握手必须 2400 波特（115200 始终无响应）；RST 无效，必须拨板子电源开关；USB 不能拔，CH340 兼供板子电源。
- Keil C51 Eval 限 2KB code；命令行 BL51 不能带 "TO ... ABS" 关键字，直接 `BL51 xxx.obj`；C51 生成的 OBJ/LST 落在源文件目录，由 build.sh 搬回 build/。
- stcgal 偶发卡在 `Switching to 115200 baud`，原样重试或重插 USB 即可；串口 `PermissionError(13)` 是 USB 重新枚举，重开端口。
- 本机环境：COM9；Keil 在 D:\Keil；Python 3.14；pyserial / stcgal 已装；控制台是 GBK，脚本打印非 ASCII 会崩。

## 当前状态

- 板内固件 = `build/uart_lab.hex`（实验七 串口通讯，9600 轮，2026-12-04 烧录；源码以他桌面 `思政/实验7_串口通讯/main.c` 为准收进 `src/uart_lab.c`）。
- 实验五③ `int0_int1_delay` 四轮实测中止（2026-12-04 误烧一轮低/低后被覆盖）。
- 计算器（`src/calc.c`）此前实板验证通过（键盘、显示、加减、负数），固件已被覆盖。
- 学号滚动固件已被覆盖；`src/main.c` 与 `build/main.hex` 是脱敏占位号 2024000000。
- 实验报告 docx 不在本工程目录。

## 2026-11-20 实验五（中断系统）

- 三问源码：`src/int0_toggle.c`（INT0 翻转+防抖）、`src/int0_int1.c`（K1 亮/K2 灭）、`src/int0_int1_delay.c`（先点亮再 10 s 延时；IP 一行切换四种优先级：0x00 低低 / 0x04 低高 / 0x01 高低 / 0x05 高高）。
- 烧录：第一、二问已烧（`logs/flash_int0_toggle.txt`、`logs/flash_int0_int1.txt`）；第二问有实板照片佐证（K1 按后全亮、K2 按后全灭）。
- 第三问只编译未烧（当前文件内为低/低 0x00），四种配置的实板现象尚未记录；报告表格中的现象为理论预期，需实烧后核对。
- 板厂 Keil 例程 `docs/demo` 已删除，README 目录说明已同步。

## 2026-11-27 实验六（定时/计数器）

- 源码 `src/timer_lab.c`：T0 方式 1 定时 10ms（初值 0xDC00）置时间片标志，主循环翻转 LED1~LED4（周期 500ms/1s/2s/5s，亮灭各半）；T1 计数方式 2（TH1=TL1=0xFF）每个 P3.5 下降沿中断一次计按键，20ms 屏蔽窗防抖，次数%4 查表点亮 LED5~LED8。按键是 **K4**。
- **坑**：TMOD 高半字节方式 2 的编码是 M1M0=10 即 0x60（整值 0x61）；误写 0x50 是方式 1、不自动重装，只有第一个脉冲能中断，表现为"按键没反应"。首版因此返工重烧一次。
- 实测（秒表累积法）：T=505.5/1002/2000/5000ms，e=+1.1%/+0.2%/0%/0%；系统误差约 +0.3% 来自中断响应+软件重装初值。
- 报告 docx 在桌面（实验6报告.docx），工程内不存报告；着色清单等过程文档已按他要求删除。

## 2026-12-04 实验七（串口通讯）

- 题目：定时器1方式2作波特率（1200/4800/9600/19200/38400/57600），中断收发；收 ≤30 byte、0x20 结尾字符串，逆序回发（末尾补空格）；晶振 11.0592MHz。
- 源码 `src/uart_lab.c` = 他桌面 `思政/实验7_串口通讯/main.c` 原样收进；每轮只改 `#define BAUD` 一行重编重烧。9600 轮已烧（`logs/flash_uart_lab_9600_v2.txt`）；38400 档 RELOAD=0xFE 实际 28800（-25%），预期通讯失败，即思考题答案。
- 官方串口助手 = AiCube-ISP v6.97D（STC 官方、STC-ISP 后继）：`D:\tools\AiCube-ISP-v6.97D\AiCube-ISP-v6.97D.exe`，包来自 `https://www.stcaimcu.com/data/download/Tools/AiCube-ISP-v6.97D.zip`（旧站 stcmcudata /STCISP/ 路径已 404）。串口助手在右侧「CDC/HID-串口助手」页；实测 COM9@9600 发 `abcdefg ` 收 `gfedcba `（收发计数 8/8）。
- 自制备用助手 `tools/uart_assist.py`（pyserial+tkinter），自检 `logs/assist_selftest.txt` ok=True。
- 报告 docx 在桌面（实验7报告.docx），程序清单栏尚空。
