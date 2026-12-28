# Pokemon CYD Card Book

English | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | [ภาษาไทย](README.th.md)

![Screen](docs/screen.png)
![Missing](docs/screen-miss.png)
![Forms](docs/screen-form.png)

A handy card-collection Pokedex for Pokemon players: check which cards you own and which you are still missing, right on a small desk display.

Standalone ESP32 CYD (Cheap Yellow Display) firmware for recording a Pokemon card collection. Number only, no Chinese names, no photo functions.

## Features
- 1,025 Pokemon + 356 forms (regional and other forms; no Mega Evolution, no Gigantamax)
- 9 per page grid with sprite cache, only loads a new page when it changes
- MISS button: show only cards you do not own yet
- FORM button: show only the 356 forms
- GEN button: jump to the first Pokemon of the next generation
- Detail page: NORMAL / SHINY quantity +/-, form switching
- Collection saved on SD card as `/poke/collection.bin`

## Hardware
- ESP32 CYD 2.8 inch (ESP32-2432S028R), ST7789 240x320, XPT2046 touch, SD card
- `platformio.ini` contains the display pin setup (HSPI, MOSI13 MISO12 SCLK14 CS15 DC2 BL21)
- SD pins: CS5 CLK18 MISO19 MOSI23; touch pins: CS33 CLK25 MISO39 MOSI32 (see defines at top of `src/main.cpp`)

## Download and flash (step by step)
1. Click the green **Code** button on GitHub, then **Download ZIP**, and unzip it.
2. Install [VS Code](https://code.visualstudio.com/) and the **PlatformIO IDE** extension.
3. In PlatformIO, choose **Open Project** and select the unzipped folder (the one containing `platformio.ini`).
4. Connect the CYD 2.8 inch board to your computer with a USB cable.
5. Click the PlatformIO **Upload** button (right-arrow icon) and wait until it says SUCCESS.
6. Make the SD card (next section), insert it into the CYD, and power it on.

Serial monitor baud rate: 115200.

## SD card sprites (not included)
Sprites are not included in this repository. Pokemon sprites are copyrighted by Nintendo / Creatures Inc. / GAME FREAK inc., so they are not redistributed here even for free.

To make your own SD card, run the included script (needs Python 3):
```
pip install Pillow
python tools/make_sd_card.py
```
It downloads the pixel sprites from PokeAPI, converts them to 48x48 RGB565 `.bin` files in `sd/poke/`, then you copy the whole `poke` folder to the root of a FAT32 SD card. The collection save `/poke/collection.bin` is created automatically on first use.

This is an unofficial fan project, not affiliated with Nintendo, Creatures Inc., GAME FREAK inc., or The Pokemon Company.
