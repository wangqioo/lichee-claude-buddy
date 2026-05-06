# lichee-claude-buddy

Claude Desktop Buddy 移植到 **立创ESP32-S3开发板** 的版本。

通过蓝牙 BLE 与 Claude Desktop (macOS/Windows) 连接，将 Claude AI 的工作状态实时显示在开发板的 320x240 LCD 屏幕上，包括：

- 18 种 ASCII 桌面宠物（带动画）
- GIF 自定义角色支持（通过拖拽上传）
- 会话状态监控（运行中/等待审批/空闲）
- 传感器交互（摇晃 = 眩晕，面朝下 = 打盹）

## 硬件要求

- **立创ESP32-S3开发板** (ESP32-S3-WROOM-1, 16MB Flash, 8MB PSRAM)
- 2.8寸 LCD (320x240, ST7789)
- QMI8658 六轴姿态传感器
- USB Type-C 供电/烧录

## 编译

```bash
# 安装 ESP-IDF v5.2+ 并设置环境
. ~/esp-idf/export.sh

# 进入项目目录
cd lichee-claude-buddy

# 设定目标芯片
idf.py set-target esp32s3

# 编译
idf.py build

# 烧录并监视
idf.py -p /dev/ttyUSB0 flash monitor
```

## 配对 Claude Desktop

1. 在 Claude Desktop 中：**Help → Troubleshooting → Enable Developer Mode**
2. **Developer → Open Hardware Buddy…**
3. 点击 **Connect**，选择设备名 `Claude-XXXX`
4. macOS 会要求蓝牙权限，允许即可

## 操作

| 操作 | 效果 |
|------|------|
| 短按 BOOT 键 | 切换演示模式 ON/OFF |
| 长按 BOOT 键 (>1s) | 切换到下一个宠物 |
| 摇晃设备 | 触发眩晕动画 |
| 面朝下放置 | 进入打盹模式 |

## 项目结构

```
lichee-claude-buddy/
├── CMakeLists.txt          # 顶层 CMake
├── sdkconfig.defaults      # ESP-IDF 默认配置
├── partitions.csv          # 分区表
├── main/
│   ├── CMakeLists.txt
│   ├── main.cpp            # 入口 + FreeRTOS 任务
│   ├── display.h/c         # LCD 显示驱动 (ST7789 SPI)
│   ├── ble_bridge.h/c      # BLE Nordic UART Service
│   ├── data.h/c            # Claude 协议 JSON 解析
│   ├── stats.h/c           # NVS 统计存储
│   ├── buttons.h/c         # BOOT 键处理
│   ├── esp32_s3_szp.h/c    # 立创 BSP 驱动
│   ├── buddy.h/cpp         # ASCII 宠物系统
│   ├── buddy_common.h      # 宠物通用宏
│   ├── character.h/cpp     # GIF 角色渲染
│   └── buddies/            # 18 种 ASCII 宠物
│       ├── blob.cpp, axolotl.cpp, ...
│       └── turtle.cpp
└── characters/             # GIF 角色包（可选）
```

## 与原版的差异

| 项目 | M5StickC Plus 原版 | 立创ESP32-S3 移植版 |
|------|-------------------|-------------------|
| 屏幕 | 135×240 | **320×240** (更大) |
| 框架 | Arduino/PlatformIO | ESP-IDF/CMake |
| BLE | Arduino BLE | Bluedroid GATT |
| 文件系统 | LittleFS | SPIFFS |
| 按键 | 3个物理键 | 1个 BOOT 键 |
| 触摸屏 | 无 | FT5x06 (未启用) |
| 音频 | 蜂鸣器 | ES8311 DAC (未启用) |
| 传感器 | MPU6886 | QMI8658 |

## 后续计划

- [ ] 触摸屏交互（虚拟按键替代物理键）
- [ ] GIF 角色完整支持
- [ ] 音频蜂鸣（ES8311）
- [ ] 电池/供电状态显示
- [ ] 完整菜单系统
