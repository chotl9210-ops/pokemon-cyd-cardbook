# Pokemon CYD 卡簿

方便寶可夢玩家收藏卡牌的圖鑑：在小小的桌面顯示器上，隨時查看擁有哪些卡、還缺哪些卡。

獨立的 ESP32 CYD（Cheap Yellow Display）韌體，用來記錄寶可夢卡牌收藏。只顯示編號，沒有中文名稱，沒有拍照功能。

[English](README.md) | 繁體中文 | [日本語](README.ja.md) | [한국어](README.ko.md) | [ภาษาไทย](README.th.md)

![畫面](docs/screen.png)
![缺少的卡](docs/screen-miss.png)
![形態](docs/screen-form.png)

## 功能
- 1,025 隻寶可夢 + 356 種形態（地區形態及其他形態；不含超級進化、極巨化）
- 每頁 9 隻，附圖像快取，只在換頁時載入新圖
- MISS 按鈕：只顯示尚未擁有的卡
- FORM 按鈕：只顯示 356 種形態
- GEN 按鈕：跳到下一世代的第一隻
- 詳情頁：NORMAL / SHINY 數量加減、形態切換
- 收藏記錄存放在 SD 卡 `/poke/collection.bin`

## 硬體
- ESP32 CYD、ST7789 240x320、XPT2046 觸控、SD 卡
- `platformio.ini` 內含螢幕接腳設定
- SD 接腳：CS5 CLK18 MISO19 MOSI23；觸控接腳：CS33 CLK25 MISO39 MOSI32

## 編譯
用 PlatformIO 開啟此資料夾並 Upload。Serial monitor 115200。

## SD 卡圖像（不包含在本 repo）
本 repo 不包含寶可夢圖像。寶可夢圖像版權屬於任天堂／Creatures Inc.／GAME FREAK inc.，即使免費也不會在此散佈。

自行製作 SD 卡：
1. 從 GitHub 的 PokeAPI sprites repo 下載點陣圖（`sprites/pokemon/{id}.png`，96x96）。
2. 縮小至 48x48，轉換為 RGB565 little-endian `.bin`，透明像素用洋紅色 `0xF81F`，每個檔案 4,608 bytes。
3. 放入 SD 卡 `/poke/0001.bin` … `/poke/1025.bin`，形態為 `/poke/NNNNfK.bin`（對照 `src/forms.h`）。
4. 收藏記錄 `/poke/collection.bin` 會自動建立。

本專案為非官方粉絲作品，與任天堂、Creatures Inc.、GAME FREAK inc. 及寶可夢公司無關。
