# 构建与烧录指南

本文档说明如何安装工具链、编译本工程并将固件烧录到 STM32F103C8T6。

## 1. 工具链与版本

| 工具 | 版本 / 说明 |
|---|---|
| Keil MDK-ARM (uVision) | 5.x（工程创建于 5.37 环境） |
| ARM Compiler 6 (armclang) | 工程配置为 V6.19（`pCCUsed=6190000::V6.19::ARMCLANG`） |
| 器件支持包 | `Keil.STM32F1xx_DFP` 2.4.1 |
| STM32F10x 标准外设库 | V3.5.0，已包含在 `Library/` 与 `Start/` 中 |
| 下载/调试器 | ST-Link V2（SWD） |
| 可选烧录工具 | STM32CubeProgrammer 或 ST-Link Utility |

工程宏定义：`USE_STDPERIPH_DRIVER`；头文件搜索路径：`.\Start;.\Library;.\User;.\System;.\Hardware`；输出目录：`.\Objects\`。

## 2. 安装步骤

1. 安装 Keil MDK-ARM 5.x，并确保已安装 **ARM Compiler 6**（`Options for Target → Target → ARM Compiler` 下拉框中可见）。
2. 通过 Pack Installer 安装 **Keil.STM32F1xx_DFP** 2.4.1（或兼容版本）。
3. 安装 ST-Link 驱动（随 STM32CubeProgrammer 或 ST-Link Utility 提供）。
4. 无需安装任何 Python 包或其他依赖。

## 3. 编译

1. 打开根目录的 `Project.uvprojx`。
2. 在 *Options for Target → Target* 中确认：
   - 编译器选择 **ARM Compiler 6**
   - 器件为 **STM32F103C8**
   - 勾选 *Create HEX File*（工程已默认开启）
3. 按 `F7`（Build）或 *Project → Rebuild all target files* 编译。
4. 编译成功后可在 `Objects/` 下找到：
   - `Project.axf`：调试用 ELF 文件
   - `Project.hex`：可烧录的 Intel HEX 文件

`Objects/`、`Listings/`、`DebugConfig/`、`*.uvoptx`、`*.uvguix.*` 均为本地生成文件，已在 `.gitignore` 中排除，不应提交到仓库。

## 4. 烧录

### 方式 A：Keil 内下载

1. 使用 ST-Link V2 连接目标板：

   | ST-Link | STM32 |
   |---|---|
   | SWDIO | PA13 |
   | SWCLK | PA14 |
   | GND | GND |
   | 3V3 | 3V3（可选，目标板已独立供电时可只接 GND） |

2. *Options for Target → Debug* 选择 **ST-Link Debugger**，点击 *Settings* 确认能识别到芯片。
3. *Options for Target → Utilities* 选择 *Use Target Driver for Flash Programming*，并选择 **ST-Link**。
4. 按 `F8`（Download）烧录。
5. 复位或重新上电运行。

### 方式 B：外部工具烧录

使用 STM32CubeProgrammer 或 ST-Link Utility 打开 `Objects/Project.hex`，连接 ST-Link 后写入。

> `Project.uvoptx` 存放调试器个人设置，不纳入仓库。首次打开工程时需按上述步骤重新选择一次 ST-Link。

## 5. 清理构建产物

在工程根目录双击或命令行运行 `keilkill.bat`，会递归删除 `.o/.d/.crf/.axf/.map/.lst/.htm` 等中间文件（不会删除 `.hex`）。

## 6. 常见问题

| 现象 | 可能原因 | 处理 |
|---|---|---|
| 打开工程提示缺少器件 | 未安装 STM32F1xx DFP | 用 Pack Installer 安装 |
| 编译报错 `__asm` / 语法不兼容 | 使用了 ARM Compiler 5 | 切换到 ARM Compiler 6 |
| 无法识别 ST-Link | 驱动未装或调试器未选 | 安装驱动，Debug 页选择 ST-Link Debugger |
| 烧录后电机不转 | 电机电源未接或未共地 | 使用独立电池供电并确保 GND 共地 |
| 小车循迹方向相反 | 红外模块输出极性不同 | 调整 `User/main.c` 中的判断逻辑 |
| 编译日志含许可证信息 | Keil 构建日志记录本机授权 | 不要提交或分享 `Objects/` 目录，该目录已被 `.gitignore` 排除 |
