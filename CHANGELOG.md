# Changelog

本项目的所有重要变更均记录在此文件。

格式参考 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)，版本号遵循 [语义化版本](https://semver.org/lang/zh-CN/)。

## [Unreleased]

### Removed

- 移除 `requirements.txt`：本工程为 Keil 嵌入式 C 项目，无 Python 依赖，工具链版本统一记录在 `docs/BUILD.md`。

## [1.0.0] - 2026-12-10

### Added

- 初始公开版本：STM32F103C8T6 双路红外循迹小车
- 四状态循迹决策逻辑与 10 ms 采样
- TIM4 PWM 差速驱动、LED 指示、按键与 OLED 驱动代码
- `README.md`、`docs/BUILD.md`、`requirements.txt`、`CHANGELOG.md`、`.gitignore`

### Changed

- 仓库按公开开源仓库规范整理，源码功能未改动

### Removed

- 本地构建产物（`Objects/`、`Listings/`、`DebugConfig/`）
- IDE 个人配置与运行日志（`.vscode/`、`*.uvguix.*`、`*.uvoptx`）
