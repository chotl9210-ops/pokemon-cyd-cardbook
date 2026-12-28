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
- ESP32 CYD, ST7789 240x320, XPT2046 touch, SD card
- `platformio.ini` contains the display pin setup (HSPI, MOSI13 MISO12 SCLK14 CS15 DC2 BL21)
- SD pins: CS5 CLK18 MISO19 MOSI23; touch pins: CS33 CLK25 MISO39 MOSI32 (see defines at top of `src/main.cpp`)

## Build
Open this folder in PlatformIO and Upload. Serial monitor 115200.

## SD card sprites (not included)
Sprites are not included in this repository. Pokemon sprites are copyrighted by Nintendo / Creatures Inc. / GAME FREAK inc., so they are not redistributed here even for free.

To make your own SD card:
1. Download pixel sprites from the PokeAPI sprites repository on GitHub (`sprites/pokemon/{id}.png`, 96x96).
2. Resize to 48x48, convert to RGB565 little-endian `.bin`, using magenta `0xF81F` for transparent pixels. Each file is 4,608 bytes.
3. Put them on the SD card as `/poke/0001.bin` ... `/poke/1025.bin`, forms as `/poke/NNNNfK.bin` (K = form index, see `src/forms.h`).
4. The collection save `/poke/collection.bin` is created automatically.

This is an unofficial fan project, not affiliated with Nintendo, Creatures Inc., GAME FREAK inc., or The Pokemon Company.
