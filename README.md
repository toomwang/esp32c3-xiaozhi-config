# ESP32-C3 接小智 AI 系统配置

> 一套为 **ESP32-C3 裸板 + 分立 I2S 麦克风/功放 + ST7789 SPI 屏** 定制的小智 AI（xiaozhi-esp32）适配固件与完整配置资料。
>
> 基于小智官方开源项目 `78/xiaozhi-esp32` v2.6.0 二次开发，自定义板型，**不烧 eFuse**，适配 **4MB Flash**。已在实机点亮屏幕、连通 WiFi 与官方服务器、完成激活流程。

---

## 一、这是什么

小智官方没有 ESP32-C3 + INMP441/MAX98357A 分立模块的现成固件（官方 C3 板型全部用 ES8311 编解码芯片，或 esp-hi 的 ADC 麦克风 + PDM 功放）。本项目自己写了一个 C3 板型适配，把分立 I2S 方案移植到 C3 上：

- **音频**：`NoAudioCodecDuplex` 模式，INMP441 数字麦 + MAX98357A 数字功放**共享一组 BCLK/WS**（省引脚）
- **屏幕**：ST7789 SPI 彩屏，显示文字 + emoji 表情
- **引脚**：全部使用 C3 安全 GPIO，避开 Flash 脚（GPIO12–17）和 strapping 脚，**不烧 eFuse**
- **Flash**：定制 4MB 分区表（官方 C3 默认按 16MB 编译，装不下）

固件编译自官方源码，默认接入官方服务端 `xiaozhi.me`，注册账号即可激活使用。

### 固件版本说明

| 固件 | 采样率 | 唤醒词 | 用途 |
|---|---|---|---|
| `xiaozhi_c3-inmp441-max98357a-st7789_4MB_16k_zh.bin` | **16kHz** | **你好小智（中文）** | ✅ **当前推荐**：中文唤醒 + 稳定（实测 minimal sram 66KB、0 重启），日常使用烧这个 |
| `xiaozhi_c3-inmp441-max98357a-st7789_4MB.bin` | 16kHz | Hi ESP（英文） | 早期英文版，MAX98357A 直连方案 |
| `xiaozhi_c3-inmp441-max98357a-st7789_4MB_48k.bin` | 48kHz | 你好小智（中文） | ⚠️ **实验产物，不可日常使用**：在 C3 上会因内存耗尽频繁重启，仅为 PCM5102 方案验证编译 |

> **重要（2026-12-12 实测）**：中文唤醒词「你好小智」（`wn9s_nihaoxiaozhi`）与采样率无关，唤醒引擎固定跑 16kHz，所以可以做到「16kHz + 中文唤醒」的稳定组合——即当前推荐的 `4MB_16k_zh.bin`。48kHz 固件会因双工下同时跑输入/输出两个重采样器吃光内存（minimal sram 仅剩 4.8KB）而频繁重启，不可日常使用。PCM5102 扩展建议改用 ESP32-S3。详见 `docs/故障排查.md` 第 9 条和 `docs/大功率音频扩展方案.md` 第五节。

---

## 二、适用硬件

| 部件 | 型号 / 规格 | 备注 |
|---|---|---|
| 主控 | ESP32-C3 开发板（USB-串口芯片 CH343 等） | **必须 4MB 或以上 Flash**；本固件按 4MB 分区编译 |
| 屏幕 | 1.54" ST7789 SPI TFT，240×240 | 8 脚：GND/VCC/SCL/SDA/RST/DC/CS/BL；SCL=SCK，SDA=MOSI |
| 麦克风 | INMP441（I2S 数字麦） | 尚未接入时固件照常启动，只是无语音输入 |
| 功放 | MAX98357A（I2S 功放） | GAIN/SD 悬空即可 |
| 喇叭 | 8Ω 1~2W | 接功放 OUT 端子，两根线都不要接 GND（BTL 输出） |
| 按键 | 轻触按键 | BOOT 对话/配网键，接 GPIO9 |
| 供电 | 3.3V | I2S 屏按实物，若背光不亮 BL 可试 5V |

> C3 的 USB-JTAG 占 GPIO18/19，下载口用板上 Type-C；Flash 占 GPIO12-17，这些脚不要接线。

## 完整接线表

**GPIO 分配（Duplex 共享时钟，8 个安全脚）**

| 信号 | ESP32-C3 GPIO | 板上物理脚 |
|---|---|---|
| I2S BCLK（麦/功放共用） | GPIO4 | 脚 28 |
| I2S WS/LRC（麦/功放共用） | GPIO5 | 脚 27 |
| INMP441 SD → 主控 DIN | GPIO3 | 脚 20 |
| 主控 DOUT → MAX98357A DIN | GPIO1 | 脚 3 |
| LCD SCK | GPIO6 | 脚 22 |
| LCD MOSI | GPIO7 | 脚 23 |
| LCD DC | GPIO10 | 脚 21 |
| LCD CS | GPIO0 | 脚 2 |
| BOOT 按键 | GPIO9 | 脚 30 |
| 3.3V | — | 脚 13/18/26 |
| GND | — | 脚 1/7/14/17/25/32 |

**音频三根线必须齐全**：DIN / BCLK / LRC。缺 LRC（帧时钟）会导致功放持续白噪声（本项目踩过的坑）。

**屏幕**：CS 由固件经 GPIO0 主动拉低（修复黑屏）；RST、BL 接 3.3V 常开。

> 物理脚号来自本项目所用 C3 开发板的丝印，若你的板布局不同，以 GPIO 编号为准。

---

## 三、功能说明

- 语音对话（接 INMP441 后）：唤醒词「你好小智」，ASR + LLM + TTS 全链路，走官方服务端
- 屏幕显示：文字、emoji 表情、配网二维码、激活码、状态提示（LVGL + SpiLcdDisplay，静态 emoji）
- WiFi 配网：热点配网（默认），连不上旧 WiFi 自动回退配网模式
- 设备激活：屏幕显示 6 位激活码，在 xiaozhi.me 控制台绑定
- 按键：启动阶段单击 BOOT 进配网；正常运行单击切换对话状态
- OTA：连官方服务端，可在线升级
- 无 eFuse：不烧 `VDD_SPI_AS_GPIO`，随时可刷回其他固件

---

## 四、使用说明

### 1. 烧录固件

```bash
esptool --chip esp32c3 --port COM5 --baud 921600 write_flash 0x0 firmware/xiaozhi_c3-inmp441-max98357a-st7789_4MB.bin
```

端口按实际改（Windows 设备管理器看 COM 口）。首次烧录建议先 `erase_flash`。

### 2. 配网

- 首次上电 / 连不上旧 WiFi：约 60 秒后自动开热点 `Xiaozhi-XXXX`
- 或开机瞬间按一下 BOOT 键（GPIO9）主动进配网
- 手机连热点 → 浏览器打开 `http://192.168.4.1` → 选 2.4G WiFi 填密码 → 保存重启
- 配网页打不开就关掉手机移动数据

### 3. 激活设备

1. 浏览器打开 `xiaozhi.me` → 控制台 → 登录/注册
2. 点「添加设备」，输入屏幕显示的 **6 位激活码**
3. 选「开源版」→ 开始使用 → 提示绑定成功
4. 设备重启进入待机，即可对话

### 4. 看串口日志

波特率 **115200**（不是 921600）。

---

## 五、故障排查

| 现象 | 原因 / 解决 |
|---|---|
| 有背光黑屏 | CS 悬空或接错；固件已把 CS 改为 GPIO0 软件控制，确认 CS 接 GPIO0（物理脚2） |
| 喇叭持续白噪声 | I2S 三根线缺一根，尤其 **LRC** 必须接（GPIO5）；缺帧时钟功放会放大乱数据 |
| 开机"砰"一声 | MAX98357A 上电通病，1 秒内消失属正常 |
| 声音想调小 | GAIN 脚档位（上电采样一次）；不同模块接法不同，**以模块丝印为准**，别照搬 |
| 烧录提示 Flash 装不下 | 本固件按 4MB 分区编译，需 4MB 或以上 Flash；16MB 板要用 16MB 版固件 |
| 连不上服务器 | 2.4G WiFi；确认已激活绑定；OTA 地址默认 xiaozhi.me |
| 屏幕显示错位 | 分辨率按 240×240 编译，若你的屏规格不同需改 `config.h` 的 `DISPLAY_WIDTH/HEIGHT` 重编 |

---

## 六、目录结构

```
ESP32-C3接小智系统配置/
├── README.md                      本说明
├── firmware/                      编译好的 4MB 固件（可直接烧录）
│   ├── xiaozhi_c3-inmp441-max98357a-st7789_4MB_16k_zh.bin  16kHz 中文版（推荐，日常用）
│   ├── xiaozhi_c3-inmp441-max98357a-st7789_4MB.bin          16kHz 英文版（旧版）
│   └── xiaozhi_c3-inmp441-max98357a-st7789_4MB_48k.bin      48kHz 实验版（会重启，勿日常用）
├── source/
│   ├── board/                     自定义板型三件套（config.h/config.json/board.cc）
│   └── build-config/              4MB 分区表 + GitHub Actions 编译 workflow
├── docs/                          详细文档（接线、硬件、功能、使用、排障、大功率扩展方案）
└── wiring/                        接线图（SVG）
```

## 七、编译自己的版本

源码基于 `78/xiaozhi-esp32` v2.6.0，自定义板型 `c3-inmp441-max98357a-st7789`。本地需 ESP-IDF 6.1+，或用仓库里的 GitHub Actions workflow 云端编译。关键修改点：

1. 板型目录 `main/boards/c3-inmp441-max98357a-st7789/`（三件套）
2. `main/Kconfig.projbuild` 注册 `BOARD_TYPE_C3_INMP441_MAX98357A_ST7789`
3. `main/CMakeLists.txt` 增加 `elseif` 指向该 BOARD_DIR
4. 分区表 `partitions/v2/4m_c3_custom.csv`

详见 `docs/编译说明.md`。

---

## 许可与致谢

固件基于小智 AI 开源项目（MIT），版权归原作者及贡献者所有。本项目仅提供板型适配配置与文档。服务端 xiaozhi.me 由官方运营。

- 小智项目：https://github.com/78/xiaozhi-esp32
- 官方文档：https://xiaozhi.dev/
