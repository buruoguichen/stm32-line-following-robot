# STM32F103C8T6 红外循迹小车 | Infrared Line-Following Robot

基于 STM32F103C8T6 的双路红外循迹小车。使用两路 TCRT5000 红外传感器检测黑线，通过 TIM4 PWM + 差速控制两个直流减速电机，实现直行与左右转向。工程为裸机（Bare-metal）C 程序，基于 STM32F10x 标准外设库 V3.5.0，使用 Keil MDK 构建。

## 功能特性

- 双路红外传感器循迹，10 ms 采样周期
- TIM4 两路 PWM（约 20 kHz）差速驱动左右电机
- 四状态循迹决策（直行 / 左修正 / 右修正 / 双黑直行）
- LED1 约 1 s 周期翻转作为运行指示
- 附带按键、OLED 驱动（当前未在主程序中使用，见下文说明）
- 全部依赖源码随仓库提供，无需额外下载第三方库

## 硬件平台

| 部件 | 型号 / 说明 |
|---|---|
| 主控 | STM32F103C8T6（Cortex-M3，72 MHz，64 KB Flash / 20 KB SRAM） |
| 循迹传感器 | TCRT5000 红外循迹模块 × 2 |
| 电机驱动 | L298N 或 TB6612FNG 双 H 桥 |
| 执行器 | TT 直流减速电机 × 2 + 万向轮 |
| 调试 | ST-Link V2（SWD） |
| 电源 | 7.4 V 电池（电机独立供电） |

### 引脚分配

| 功能 | 引脚 | 说明 |
|---|---|---|
| 左红外传感器 | PB13 | 上拉输入，黑线输出高电平 |
| 右红外传感器 | PB12 | 上拉输入，黑线输出高电平 |
| 左电机 PWM（ENA） | PB6 | TIM4_CH1 |
| 左电机方向 IN1 / IN2 | PB7 / PB5 | 普通推挽输出 |
| 右电机 PWM（ENB） | PB8 | TIM4_CH3 |
| 右电机方向 IN3 / IN4 | PB9 / PB1 | 普通推挽输出 |
| LED1 | PA1 | 低电平点亮 |
| LED2 | PA2 | 低电平点亮（主程序未使用） |
| 按键 | PA15 | 上拉输入，按下为低电平（主程序未使用） |
| OLED SCL / SDA | PB8 / PB9 | 软件 I2C，**未加入编译**，与 PWM 引脚冲突 |

> 注意：`robot_Init()` 会先初始化 PWM，再将 PB7/PB9 等引脚重新配置为 GPIO 方向脚，因此最终只有 PB6、PB8 输出 PWM。
>
> `Hardware/OLED.c` 使用 PB8/PB9 软件模拟 I2C，与电机 PWM 占用的引脚冲突，因此未加入 `Project.uvprojx` 编译分组。如需使用 OLED，请改用其他空闲引脚。

完整的接线表、电源设计与组装步骤见 [docs/HARDWARE.md](docs/HARDWARE.md)。

## 仓库结构

```text
.
├── User/                  # 应用入口与库配置
│   ├── main.c             # 循迹主逻辑
│   ├── stm32f10x_it.c/.h  # 中断服务函数
│   └── stm32f10x_conf.h   # 标准外设库配置
├── Hardware/              # 板级驱动
│   ├── Irtracking.c/.h    # 红外循迹输入
│   ├── PWM.c/.h           # TIM4 PWM 输出
│   ├── robot.c/.h         # 电机方向与差速控制
│   ├── LED.c/.h           # LED 指示
│   ├── Key.c/.h           # 按键（未在主程序中使用）
│   └── OLED.c/.h          # OLED 驱动（未加入编译）
├── System/                # SysTick 延时
├── Start/                 # 启动文件、CMSIS、系统时钟、器件头文件
├── Library/               # STM32F10x 标准外设库 V3.5.0
├── docs/
│   ├── HARDWARE.md        # 硬件设计与接线文档
│   ├── BUILD.md           # 构建与烧录指南
│   └── images/            # 图片目录（待补充）
├── Project.uvprojx        # Keil MDK 工程文件
├── keilkill.bat           # 清理 Keil 构建中间文件
├── requirements.txt       # 工具链版本说明（无 pip 依赖）
├── CHANGELOG.md
├── LICENSE
└── .gitignore
```

`Objects/`、`Listings/`、`DebugConfig/`、`.vscode/`、`*.uvoptx`、`*.uvguix.*` 均为本机生成文件，已在 `.gitignore` 中排除。

## 开发环境

- **Keil MDK-ARM 5.x**
- **ARM Compiler 6（armclang）**：工程配置为 V6.19
- **器件包**：`Keil.STM32F1xx_DFP` 2.4.1
- **STM32F10x 标准外设库** V3.5.0（已随仓库提供）
- 工程宏定义：`USE_STDPERIPH_DRIVER`

本工程无 Python 或其他包管理器依赖，`requirements.txt` 仅记录工具链版本。详细安装与构建步骤见 [docs/BUILD.md](docs/BUILD.md)。

## 快速开始

1. 安装 Keil MDK-ARM 5.x、ARM Compiler 6 与 `Keil.STM32F1xx_DFP` 器件包。
2. 打开根目录下的 `Project.uvprojx`。
3. 在 *Options for Target → Target* 中确认编译器为 **ARM Compiler 6**。
4. 按 `F7` 编译工程。
5. 编译成功后生成 `Objects/Project.hex`（该目录不会提交到仓库）。

## 烧录与部署

1. 使用 ST-Link V2 连接目标板：`SWDIO → PA13`、`SWCLK → PA14`、`GND → GND`、`3V3 → 3V3`。
2. 在 *Options for Target → Debug* 中选择 **ST-Link Debugger**。
3. 在 *Options for Target → Utilities* 中选择 *Use Target Driver for Flash Programming*，并选择 **ST-Link**。
4. 按 `F8` 下载固件，或使用 ST-Link Utility / STM32CubeProgrammer 烧录 `Project.hex`。
5. 断开调试器，使用电池为电机驱动和主控供电后运行。

> 电机必须由独立电源供电；所有模块需共地。首次克隆仓库后，调试器设置会被重置（`Project.uvoptx` 不入库），按上述步骤重新选择一次即可。

## 运行示例

程序每 10 ms 读取一次左右红外传感器（黑线 = 1），并输出两轮速度（0–100）：

| 左传感器 PB13 | 右传感器 PB12 | 判定 | 左轮速度 | 右轮速度 |
|:---:|:---:|---|---:|---:|
| 0 | 0 | 双白，居中直行 | 80 | 80 |
| 1 | 0 | 黑线偏左，左修正 | 70 | 100 |
| 0 | 1 | 黑线偏右，右修正 | 100 | 70 |
| 1 | 1 | 双黑，直行 | 80 | 80 |

速度宏定义位于 [User/main.c](User/main.c) 顶部（`CRUISE_SPEED`、`TURN_SPEED`、`INNER_SPEED`），可按赛道情况调整。

## 常见问题

- **传感器逻辑相反**：不同厂家的红外模块输出极性可能相反。若小车反向循迹，请先用万用表确认黑线时的输出电平，必要时调整 `User/main.c` 中的判断逻辑。
- **电机转向相反**：对调对应电机的 IN1/IN2 或 IN3/IN4 接线，或修改 `Hardware/robot.c` 中的方向控制。
- **OLED 无法使用**：OLED 驱动默认占用 PB8/PB9，与电机 PWM 冲突，且未加入编译。请改接空闲引脚后再加入工程。
- **如何清理构建产物**：在工程根目录运行 `keilkill.bat`，可删除 `.o/.d/.crf/.axf/.map/.lst` 等中间文件。
- **不要提交 `Objects/` 或 `.vscode/`**：构建日志可能包含本机编译器许可证信息，IDE 配置可能包含本地路径。这些文件已在 `.gitignore` 中排除。

## 文档

- [硬件设计与接线](docs/HARDWARE.md)
- [构建与烧录指南](docs/BUILD.md)
- [更新日志](CHANGELOG.md)

## 许可证

本项目基于 [MIT License](LICENSE) 开源。STM32F10x 标准外设库与 CMSIS 代码版权归 STMicroelectronics / ARM 所有，遵循其各自的许可证。
