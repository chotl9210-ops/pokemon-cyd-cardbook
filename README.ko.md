# Pokemon CYD 카드북

포켓몬 플레이어를 위한 편리한 카드 컬렉션 도감: 작은 탁상 디스플레이에서 보유한 카드와 부족한 카드를 바로 확인할 수 있습니다.

포켓몬 카드 컬렉션을 기록하기 위한 ESP32 CYD(Cheap Yellow Display) 전용 펌웨어입니다. 번호만 표시하며 사진 기능은 없습니다.

[English](README.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | 한국어 | [ภาษาไทย](README.th.md)

![화면](docs/screen.png)
![미보유](docs/screen-miss.png)
![폼](docs/screen-form.png)

## 기능
- 포켓몬 1,025마리 + 폼 356종(리전 폼 등. 메가진화·거다이맥스 제외)
- 페이지당 9마리, 스프라이트 캐시 적용. 페이지가 바뀔 때만 새로 불러옵니다
- MISS 버튼: 아직 없는 카드만 표시
- FORM 버튼: 356종 폼만 표시
- GEN 버튼: 다음 세대 첫 포켓몬으로 이동
- 상세 페이지: NORMAL / SHINY 수량 증감, 폼 전환
- 컬렉션은 SD 카드 `/poke/collection.bin`에 저장

## 하드웨어
- ESP32 CYD, ST7789 240x320, XPT2046 터치, SD 카드
- `platformio.ini`에 디스플레이 핀 설정이 있습니다
- SD 핀: CS5 CLK18 MISO19 MOSI23, 터치 핀: CS33 CLK25 MISO39 MOSI32

## 빌드
PlatformIO로 이 폴더를 열고 Upload하세요. Serial monitor는 115200입니다.

## SD 카드 이미지(이 저장소에 포함되지 않음)
포켓몬 이미지는 닌텐도/크리처스/게임프리크의 저작물입니다. 무료라도 여기서 배포하지 않습니다.

직접 SD 카드 만들기:
1. GitHub PokeAPI sprites 저장소에서 도트 이미지(`sprites/pokemon/{id}.png`, 96x96) 다운로드
2. 48x48로 축소하고 RGB565 little-endian `.bin`으로 변환. 투명 픽셀은 마젠타 `0xF81F`, 파일당 4,608 bytes
3. SD 카드 `/poke/0001.bin` … `/poke/1025.bin`에 배치. 폼은 `/poke/NNNNfK.bin`(`src/forms.h` 참조)
4. 저장 파일 `/poke/collection.bin`은 자동 생성됩니다

이 프로젝트는 비공식 팬 작품이며 닌텐도, 크리처스, 게임프리크, 포켓몬컴퍼니와 관련이 없습니다.
