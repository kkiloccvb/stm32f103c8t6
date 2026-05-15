# stm32f103c8t6

基于野火 STM32F103C8T6 核心板（初款/单USB）的嵌入式学习记录。

| 项目 | 工具链 |
|------|--------|
| **芯片** | STM32F103C8T6（Cortex-M3, 64KB Flash, 20KB SRAM） |
| **开发板** | 野火 F103C8T6 核心板 初款 |
| **IDE** | Keil5 MDK-ARM |
| **调试器** | ST-Link v2 (SWD) |
| **库** | STM32 Standard Peripherals Library (StdPeriph) |
| **系统时钟** | HSI 8MHz（板载 HSE 8MHz 晶振不起振，暂用内部 RC） |

---

## 目录结构

```
stm32f103c8t6/
├── README.md              ← 本文件
├── 01-点亮LED/            ← 第一个工程：GPIO 输出
│   ├── main.c
│   └── ...
├── notes/                 ← 学习笔记（按主题整理）
└── bugs.md                ← 踩坑记录
```

---

## 学习笔记

### 时钟系统 (RCC)

```
HSI (内部 8MHz RC)  ─┐
                     ├──→ SYSCLK ──→ AHB ──┬── APB1 (≤36MHz, 低速外设)
HSE (外部 8MHz 晶振)─┘                     └── APB2 (≤72MHz, GPIOx/USART1/SPI1/ADC1)
                     │
                   PLL (倍频器, 最高 ×9 = 72MHz)
```

- **HSI** — High-Speed Internal，精度 ±1%，受温度影响，但 100% 起振
- **HSE** — High-Speed External，精度 ±20ppm，稳定，但依赖外部晶振
- **PLL** — Phase-Locked Loop，锁相环，将输入频率倍频后供给 SYSCLK
- **AHB / APB1 / APB2** — 三级总线，不同外设挂在不同总线上
- **时钟门控** — STM32 上电后所有外设时钟默认关闭，需手动 `RCC_xxxPeriphClockCmd(ENABLE)` 开启

### GPIO

与 89C52 关键区别：STM32 的 GPIO 需要先开时钟（RCC），再配置模式/速度，最后操作电平。

| 模式 | CNF[1:0] | MODE[1:0] | 说明 |
|------|----------|-----------|------|
| 浮空输入 | 01 | 00 | 复位默认状态 |
| 推挽输出 | 00 | 11 | 驱动能力强，GPIO_Mode_Out_PP |
| 开漏输出 | 01 | 11 | 需外接上拉电阻 |

---

## 踩坑记录

### 1. Keil4 无法开发 STM32

Keil4 (C51) 只认 8051 内核。STM32 是 ARM Cortex-M3，必须用 Keil MDK (Keil5)。

### 2. 烧录成功但不运行 — 程序卡在 SystemInit()

`system_stm32f10x.c` 中的 `SetSysClockTo72()` 开启 HSE 并等待 PLL 锁定。廉价 Blue Pill / 野火板子的外部 8MHz 晶振不稳定 → PLL 锁不住 → `while(PLLRDY==0)` 死循环 → main() 永远执行不到。

**解决**：注释掉 `#define SYSCLK_FREQ_72MHz`，使用内部 HSI 8MHz。

### 3. LED 亮不了 — GPIO 时钟未开

`RCC_APB2PeriphClockCmd()` 虽已调用，但程序在调用前就卡死了。通过 Keil5 硬件调试 → Peripherals → System Viewer → RCC → APB2ENR 发现 bit4 (IOPCEN) = 0。

### 4. LED 不在 PC13 上

野火初款核心板的用户 LED 连接在 **GPIOA** 而非 PC13（标准 Blue Pill 的接法）。通过调试器手动将所有 GPIO 全部配置为推挽输出并拉低定位到 GPIOA。具体引脚号待确认。

---

## 进度

| # | 工程 | 状态 | 日期 |
|---|------|------|------|
| 01 | 点亮 LED（GPIO 输出） | 🟡 已烧录，待确认 GPIOA 具体引脚 | 2026-05-15 |

---

## 学习资源

- [RM0008] STM32F103xx Reference Manual — 所有外设寄存器的权威文档
- [DS5319] STM32F103x8/xB Datasheet — 电气特性、引脚定义
- 《STM32库开发实战指南》 — 基于标准外设库
- [野火大学堂](http://t.cn/AiBxjH7O) — 野火官方资料下载客户端
- [野火初款原理图](https://pan.baidu.com/s/13gVFqsTrItBf3kEt--j7qA?pwd=sqe6) — 提取码 sqe6
