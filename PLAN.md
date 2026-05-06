# lichee-claude-buddy 移植计划

> 将 claude-desktop-buddy 从 M5StickC Plus (Arduino/PlatformIO) 移植到立创ESP32-S3 (ESP-IDF)

**目标:** 最小可行版本 — BLE连接 + 宠物动画显示（ASCII+GIF），交互功能后续迭代

**架构:** ESP-IDF + Bluedroid BLE + 直接SPI操作ST7789 LCD + QMI8658姿态传感器

---

## 项目结构

```
lichee-claude-buddy/
├── CMakeLists.txt
├── sdkconfig.defaults
├── partitions.csv
├── main/
│   ├── CMakeLists.txt
│   ├── main.cpp              # 入口，FreeRTOS任务
│   ├── esp32_s3_szp.h        # BSP头文件（从例程复制）
│   ├── esp32_s3_szp.c        # BSP实现
│   ├── buddy.h / buddy.cpp   # ASCII宠物渲染（从原作适配）
│   ├── buddies/              # 18个宠物文件（从原作复制）
│   │   ├── blob.cpp ... turtle.cpp
│   ├── character.h / character.cpp  # GIF解码渲染（从原作适配）
│   ├── ble_bridge.h / ble_bridge.c  # BLE Nordic UART（完全重写）
│   ├── data.h / data.cpp     # JSON协议解析（从原作适配）
│   ├── display.c             # LCD绘制原语（替代TFT_eSprite）
│   ├── stats.h / stats.c     # NVS统计存储（从原作适配）
│   └── buttons.h / buttons.c # 按键+触摸处理
├── components/
│   └── (依赖自动管理: ArduinoJson, AnimatedGIF, LVGL)
└── characters/               # GIF角色包（可选）
    └── bufo/
```

## 移植工作分解

### Phase 1: 项目骨架 + BSP集成
- [ ] 创建ESP-IDF项目结构
- [ ] 集成立创BSP驱动
- [ ] 配置sdkconfig (PSRAM, SPIRAM, BLE, 分区表)
- [ ] LCD初始化 + 测试显示OK
- [ ] QMI8658传感器初始化
- [ ] 确认SPIFFS挂载正常

### Phase 2: 显示子系统
- [ ] 实现display.c: 替代TFT_eSprite的绘制函数
  - fillSprite, drawString, drawLine, fillRect等
  - 使用320x240全屏渲染
  - 双缓冲或直接绘制
- [ ] 移植buddy渲染系统（18个ASCII宠物，7种状态各7帧动画）
- [ ] 移植GIF解码渲染（AnimatedGIF库适配ESP-IDF）
- [ ] 宠物状态机 (SLEEP/IDLE/BUSY/ATTENTION/CELEBRATE/DIZZY/HEART)

### Phase 3: BLE通信
- [ ] Bluedroid GATT Server初始化
- [ ] Nordic UART Service实现 (TX/RX特征)
- [ ] JSON行协议接收/发送
- [ ] 心跳快照解析
- [ ] 配对和安全连接支持

### Phase 4: 数据层
- [ ] JSON协议解析 (data.h/data.cpp)
- [ ] NVS统计存储 (stats.h/stats.cpp)
- [ ] 时间同步处理

### Phase 5: 主循环整合
- [ ] main.cpp: FreeRTOS任务架构
  - UI渲染任务 (60fps)
  - BLE数据处理任务
  - 传感器轮询任务
- [ ] 状态派生逻辑 (derive函数)
- [ ] 屏幕休眠/唤醒

## 关键改编点

1. **屏幕差异**: 320x240 vs 135x240
   - 宠物居中绘制，左右多余空间显示状态信息
   - 或宠物放大绘制填满屏幕

2. **交互简化**: 仅BOOT键 + 触摸
   - 短按BOOT: 唤醒/切换模式
   - 长按BOOT: 进入演示模式
   - 触摸: 保留但MVP不实现复杂交互

3. **无独立LED**: 用屏幕背光闪烁替代审批提醒

4. **蜂鸣→音频**: 简单蜂鸣用PWM；后续可用ES8311播WAV

5. **文件系统**: LittleFS → SPIFFS，GIF角色存储路径适配

## 编译和烧录

```bash
cd lichee-claude-buddy
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## 依赖组件

```
espressif/arduinojson @ ^7.0.0
espressif/esp_lcd
espressif/esp_lcd_touch_ft5x06
espressif/esp_codec_dev
```
