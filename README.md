# TPM 测油仪固件工程

基于 **GD32F303CCT6A**（LQFP48）的 TPM 测油仪 Keil MDK 工程，外设引脚配置依据项目原理图。

## 硬件概要

| 功能 | 引脚 | 说明 |
|------|------|------|
| MCU | GD32F303CCT6A | 256KB Flash / 48KB SRAM |
| HSE | PD0 / PD1 | 8MHz 外部晶振 |
| LSE | PC14 / PC15 | 32.768kHz RTC 晶振 |
| UART1 | PA2(TX) / PA3(RX) | 115200 |
| UART2 | PA9(TX) / PA10(RX) | 115200 |
| SPI0 | PA5(SCK) / PA6(MISO) / PA7(MOSI) | 主模式 |
| I2C0 | PB6(SCL) / PB7(SDA) | 400kHz，外部 4.7k 上拉 |
| LED | PB11 | 运行指示灯 |
| KEY1/2/3 | PB12 / PB13 / PB14 | 上拉输入 |
| SWD | PA13 / PA14 | 调试下载 |

原理图见 `Docs/schematic.pdf`。

## 目录结构

```
├── MDK-ARM/          # Keil 工程文件
│   └── TPM_OilMeter.uvprojx
├── Firmware/         # GD32F30x 标准外设库 + CMSIS
├── User/             # main、中断、SysTick
├── BSP/              # 板级驱动（LED/按键/UART/SPI/I2C）
├── Application/      # TPM 应用层
└── Docs/             # 原理图等文档
```

## Keil 环境配置

### 1. 安装软件

1. 安装 **Keil MDK-ARM**（建议 V5.29 及以上）
2. 安装兆易创新器件包：**GigaDevice.GD32F30x_DFP**（建议 2.2.x 及以上）
   - 下载地址：https://www.gd32mcu.com/en/download
   - 或在 Keil 中：`Pack Installer` → 搜索 `GD32F30x` → Install

### 2. 打开工程

双击打开：

```
MDK-ARM/TPM_OilMeter.uvprojx
```

首次打开若提示 Pack 版本差异，按 Keil 提示更新或选择已安装的 DFP 版本即可。

### 3. 工程关键配置（已预设）

| 配置项 | 值 |
|--------|-----|
| 器件型号 | GD32F303CC |
| 预编译宏 | `USE_STDPERIPH_DRIVER`, `GD32F30X_HD` |
| 系统时钟 | 120MHz（PLL × HSE 8MHz） |
| 启动文件 | `startup_gd32f30x_hd.s` |
| Flash | 0x08000000, 256KB |
| SRAM | 0x20000000, 48KB |
| 输出 HEX | 已启用 |

### 4. 编译与下载

1. 点击 **Rebuild** 编译工程
2. 连接 SWD 调试器（J-Link / DAP-Link 等）
3. `Options for Target` → **Debug** → 选择对应调试器
4. 点击 **Download** 烧录，或 **Debug** 进入调试

### 5. 验证

上电后：

- PB11 LED 以 1Hz 闪烁
- UART1（PA2/PA3）输出 `TPM Oil Meter Ready`
- 按下 KEY1/2/3 时 UART1 输出对应按键信息

## 系统时钟

`Firmware/CMSIS/GD/GD32F30x/Source/system_gd32f30x.c` 中已启用：

```c
#define __SYSTEM_CLOCK_120M_PLL_HXTAL  (120000000)
```

对应原理图 8MHz HSE 晶振（`HXTAL_VALUE = 8000000`）。

## 后续开发

- 在 `Application/app_tpm.c` 中扩展测油仪业务逻辑
- 在 `BSP/` 中按实际传感器/模组补充驱动
- 传感器通信可复用已初始化的 SPI / I2C / UART 接口
