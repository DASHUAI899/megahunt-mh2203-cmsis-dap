# Megahunt DAP LINK

[English](README.md) · **简体中文**

将 **MH2203CBT6** 开发板用作 CMSIS-DAP v1 调试器和 USB 转串口工具。只需一根 USB 数据线连接电脑，就能通过 SWD 给目标板下载程序、设置断点，同时查看串口日志。

**固件 v2.2.4** · [下载 HEX](OBJ/CMSIS_DAP_LINK.hex?raw=true) · [目标板接线](#目标板接线) · [Keil 工程](USER/DAP_LINK.uvprojx)

## 功能与规格

| 项目 | 说明 |
| --- | --- |
| 调试器主控 | Megahunt MH2203CBT6，128 KiB Flash，32 KiB SRAM |
| 时钟 | 8 MHz 外部晶振，系统时钟 216 MHz，USB 时钟 48 MHz |
| USB 全速复合设备 | CMSIS-DAP v1 调试接口（HID）和 CDC ACM 虚拟串口 |
| SWD 调试 | 默认 1 MHz，可由调试软件调整。配合 Keil 可下载程序、设置断点、单步执行、查看寄存器和内存 |
| 硬件复位 | NRST 开漏输出，支持硬件复位和复位下连接 |
| 串口桥接 | USART1 双向收发，DMA 循环接收，默认 115200 8N1 |

调试接口仅支持 SWD，不支持 JTAG 或 SWO 跟踪。调试器不提供目标电压检测或电平转换。

## 首次烧录调试器

如果调试器已烧录固件，直接查看[目标板接线](#目标板接线)。

1. 准备带 8 MHz 外部晶振的 MH2203CBT6 板，USB D− 接 PA11，D+ 接 PA12。
2. 用 J-Link 等外部下载器连接 **MH2203CBT6 自身的 SWD 编程接口**。PB13 和 PB14 用于连接外部目标板。
3. 在烧录工具中选择 **MH2203CBT6**，写入 [CMSIS_DAP_LINK.hex](OBJ/CMSIS_DAP_LINK.hex) 并校验。固件起始地址为 `0x08000000`，未预留 Bootloader 空间。
4. 断开外部下载器，给调试器重新上电，再用 USB 数据线连接电脑。

## 目标板接线

断电后按下表接线。目标板需独立供电，两块板必须共地，并确认信号电平兼容。使用 SWD 至少需要连接 PB13、PB14 和 GND。建议同时连接 PB12，便于硬件复位。

| 调试器引脚 | 方向 | 目标板引脚 | 用途 |
| --- | :---: | --- | --- |
| PB13 | → | SWCLK | 调试时钟 |
| PB14 | ↔ | SWDIO | 调试数据 |
| PB12 | → | NRST | 硬件复位，低电平有效 |
| PA10 / USART1_RX | ← | UART_TX | 接收目标板日志 |
| PA9 / USART1_TX | → | UART_RX | 向目标板发送命令 |
| GND | — | GND | 共地 |

## 在 Windows 中识别调试器

无需连接目标板即可检查 USB。打开设备管理器，在**人体学输入设备**下查找 HID 设备，在**端口（COM 和 LPT）**下查找 **USB 串行设备 (COMx)**，记下实际 COM 号。

Windows 可能显示通用名称。可在设备的 **属性 → 详细信息 → 硬件 ID** 中核对 `VID_C251&PID_F001`。HID 接口带有 `MI_00`，串口接口带有 `MI_01`。USB 产品名为 `Megahunt DAP LINK CMSIS-DAP`。

## 使用 Keil µVision 调试目标板

1. 打开**目标板的应用工程**，确认所选器件与目标板芯片一致。
2. 打开 **Options for Target → Debug**，在 **Use** 中选择 **CMSIS-DAP Debugger**，点击 **Settings**。
3. 选择调试器，将 **Port** 设为 **SW**，**Max Clock** 先选 **1 MHz**。左侧应显示调试器序列号，右侧 **SW Device** 应显示目标芯片的调试端口 ID。
4. 在 **Flash Download** 中选择目标芯片对应的 Flash 下载算法，在 **Utilities** 中启用 **Use Debug Driver**。
5. 编译目标应用，按 **F8** 下载，再按 **Ctrl + F5** 进入调试。

## 使用虚拟串口

只接收日志时连接 PA10 和 GND，发送命令时再连接 PA9。在串口终端打开调试器对应的 COM 口，关闭硬件流控，确保波特率、校验和停止位与目标板一致。默认配置为 **115200 波特、8 位数据、无校验、1 位停止位**。复位目标板即可观察启动日志。

如需做回环测试，先断开目标板的 TX 和 RX，再短接调试器的 PA9 与 PA10。关闭终端本地回显，发送文字后应收到相同内容。测试结束后移除短接线，再接回目标板。

## 常见问题

| 现象 | 排查方法 |
| --- | --- |
| 插入后既没有 HID，也没有 COM 口 | 检查 USB 数据线、调试器供电、晶振、USB 接线和固件烧录结果。 |
| 有 COM 口，Keil 提示 `No Debug Unit Device found` | 检查 HID 接口，关闭其他调试软件，重新插拔 USB，再打开 Keil 的调试器设置。 |
| 有调试器序列号，SW Device 列表为空 | 检查目标板供电、共地、SWCLK 和 SWDIO。降低 SWD 时钟，已接 NRST 时可尝试 **Connect under Reset**。 |
| 能读到目标 ID，下载失败 | 核对目标芯片型号、Flash 下载算法和应用程序地址。 |
| 串口无数据或乱码 | 核对 COM 号、TX/RX 交叉接线和串口参数，必要时做回环测试。 |

## 从源码编译

使用预编译 HEX 无需搭建编译环境。如需自行编译，请将本工程放入 [MH22xx 开发套件](https://github.com/DASHUAI899/megahunt-mh22xx-mcu-documentation/tree/master/SDK%20RELEASE) 的 `ModuleDemo/<工程目录>` 下。工程依赖相对于本文件的 `../../Libraries` 目录。

使用 Keil µVision、ARM Compiler 5.06 update 7 和 [Megahunt.MH22xx_DFP 2.0.0 器件包](https://github.com/DASHUAI899/megahunt-mh22xx-mcu-documentation/tree/master/Pack)。打开 [DAP_LINK.uvprojx](USER/DAP_LINK.uvprojx)，选择 `CMSIS_DAP_LINK` 并执行 **Rebuild**。输出文件为 `OBJ/CMSIS_DAP_LINK.hex`。

## 许可证

[木兰宽松许可证，第 2 版](LICENSE)。第三方组件遵循各自的许可证。
