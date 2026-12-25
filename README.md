# c51 — STC89C52RC 课程实验与课程设计

微机原理及其应用课程作业仓库：基于 STC-Pad F-01 实验板与 F-10 ADC0809 模块，使用 Keil C51 编写、stcgal 烧录的 8 个实验源码与记录，另附课程设计“基于51单片机的电压窗口监测报警系统”的概念文档。

## 目录结构

```
.
├── labs/                     # 8 个实验：源码、hex、烧录日志各归其位
│   ├── lab01_led/            # 实验一 流水灯
│   ├── lab02_03_display/     # 实验二、三 数码管“2018”与学号滚动
│   ├── lab04_calc/           # 实验四 简易计算器
│   ├── lab05_interrupt/      # 实验五 外部中断三问
│   ├── lab06_timer/          # 实验六 定时/计数器
│   ├── lab07_uart/           # 实验七 串口通讯
│   └── lab08_adc/            # 实验八 ADC 模数转换
├── probe/                    # 早期找口/极性/外设探测程序及日志
├── tools/                    # uart_assist.py 备用串口助手、probe_model.py 握手探测
├── docs/
│   ├── HANDOFF.md            # 交接要点、硬件实测结论、烧录踩坑
│   └── course_design.md      # 课程设计概念文档
├── build.sh                  # 编译与烧录脚本
├── 课设/                     # 课程设计原始材料（本地保存，不入库）
├── LICENSE
└── README.md
```

## 硬件

- 主控板：STC-Pad F-01 VER 1.4（中国计量大学），STC89C52RC，11.0592 MHz，12T
- 下载：板载 CH340 → COM9；冷启动握手 2400 波特，烧录时拨板子电源开关（勿拔 USB，RST 无效）
- 数码管：6 位共阳，段码/位码共用 P0，P2.5=段锁存 LE，P2.4=位锁存 LE
- LED：8 颗红色，P0 拉低点亮；按键：K1~K6 → P3.2~P3.7
- ADC 模块（实验八）：F-10 板载 ADC0809，数据 D0~D7 接 P0；P0.0~P0.2 经 74HC373 锁存为 A/B/C；
  P2.7 与 WR/RD 经或非门产生 ALE/START、OE；EOC 经反相接 INT0；VREF+=+5V，齿轮电位器滑臂接 IN7

## 实验一览

| 实验 | 目录 | 内容 | 状态 |
|---|---|---|---|
| 1 流水灯 | `labs/lab01_led/` | P0 8 颗 LED 逐位左移循环 | 已验收 |
| 2 数码管 “2018” | `labs/lab02_03_display/` | 6 位动态扫描，1/4 占空比提亮版 | 已验收（源码已被滚动版覆盖） |
| 3 学号滚动 | `labs/lab02_03_display/` | 6 位窗口滑过 10 位学号，1.2 s/屏 + 末尾全灭 0.8 s；源码为占位号 2024000000 | 已验收 |
| 4 简易计算器 | `labs/lab04_calc/` | F-09 4×4 键盘 + 6 位数码管，int 加减（烧录日志未归档） | 已验收 |
| 5 外部中断 | `labs/lab05_interrupt/` | ①INT0 翻转+防抖 ②K1 亮/K2 灭 ③先亮再 10 s 延时与 IP 四种优先级 | ①②已验收；③中止 |
| 6 定时/计数器 | `labs/lab06_timer/` | T0 时间片让 LED1~4 按 500ms/1s/2s/5s 闪烁，T1 计 K4 次数显示 LED5~8 | 已验收（实测误差 ≤1.1%） |
| 7 串口通讯 | `labs/lab07_uart/` | T1 方式 2 产生波特率，中断收发，空格结尾字符串逆序回送 | 9600 档已验收；其余五档未归档实测 |
| 8 ADC 模数转换 | `labs/lab08_adc/` | xdata 0x7FFF 选 ADC0809 CH7，EOC→INT0 中断读取，“VOL: x.xx V”串口回传 | 已烧录（2026-12-25） |

各实验目录内，`.c` 为源码，`.hex` 为 Keil 生成的固件，`flash_*.txt` 为 stcgal 烧录日志。

## 编译与烧录

```bash
./build.sh labs/lab08_adc/adc_lab.c          # 仅编译 -> labs/lab08_adc/adc_lab.hex
./build.sh labs/lab08_adc/adc_lab.c --burn   # 编译后进入烧录等待，届时拨板子电源开关
```

- 工具链：Keil C51 V9.52（`D:\Keil`，Eval 版限 2KB 代码）+ stcgal 1.10（`python -m stcgal -P stc89 -p COM9`）
- 编译中间产物在源码同目录生成，脚本结束自动清理，只保留 `.hex`
- 烧录前先关闭串口助手释放 COM9；stcgal 偶发在 `Switching to 115200 baud` 报错，原样重试即可
- 串口助手：AiCube-ISP v6.97D（`D:\tools\AiCube-ISP-v6.97D\AiCube-ISP-v6.97D.exe`），右侧「CDC/HID-串口助手」页；备用 `tools/uart_assist.py`

## 课程设计

课程作品“基于51单片机的电压窗口监测报警系统”：ADC0832 采集 0~5 V 电压，6 位共阳数码管显示实测值，两按键设置上下限，越限后声光报警；主控为自画 STC89C52RC 核心板。功能语义与规则见 [docs/course_design.md](docs/course_design.md)。

计划书、核心板 Gerber、参考资料等原始材料保存在本地 `课设/`，不纳入版本库；各实验报告 docx 保存在桌面，同样不在仓库内。

## 文档

- [docs/HANDOFF.md](docs/HANDOFF.md)：硬件实测结论与否证、烧录/工具链的坑、各实验细节与交接要点
- [docs/course_design.md](docs/course_design.md)：课程设计概念文档

## 许可

[MIT](LICENSE)
