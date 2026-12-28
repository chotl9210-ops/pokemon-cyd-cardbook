# Pokemon CYD カードブック

ポケモンプレイヤーのための便利なカードコレクション図鑑：小さな卓上ディスプレイで、持っているカードと足りないカードをすぐに確認できます。

ポケモンカードのコレクションを記録するための、ESP32 CYD（Cheap Yellow Display）専用ファームウェアです。番号のみ表示、写真機能はありません。

[English](README.md) | [繁體中文](README.zh-TW.md) | 日本語 | [한국어](README.ko.md) | [ภาษาไทย](README.th.md)

![画面](docs/screen.png)
![未所持](docs/screen-miss.png)
![フォルム](docs/screen-form.png)

## 機能
- ポケモン1,025匹 + フォルム356種（リージョンフォルム等。メガシンカ・キョダイマックスは含みません）
- 1ページ9匹、スプライトキャッシュ付き。ページが変わるときだけ読み込みます
- MISSボタン：未所持のカードだけ表示
- FORMボタン：356種のフォルムだけ表示
- GENボタン：次の世代の最初のポケモンへジャンプ
- 詳細ページ：NORMAL / SHINY の数量増減、フォルム切り替え
- コレクションはSDカードの `/poke/collection.bin` に保存

## ハードウェア
- ESP32 CYD、ST7789 240x320、XPT2046タッチ、SDカード
- `platformio.ini` にディスプレイのピン設定があります
- SDピン：CS5 CLK18 MISO19 MOSI23、タッチピン：CS33 CLK25 MISO39 MOSI32

## ビルド
PlatformIOでこのフォルダを開いてUploadしてください。Serial monitorは115200です。

## SDカードの画像（このリポジトリには含まれません）
ポケモンの画像は任天堂／クリーチャーズ／ゲームフリークの著作物です。無料でもここでは配布しません。

自分でSDカードを作る方法：
1. GitHubのPokeAPI spritesリポジトリからドット絵（`sprites/pokemon/{id}.png`、96x96）をダウンロード
2. 48x48に縮小し、RGB565 little-endianの `.bin` に変換。透明ピクセルはマゼンタ `0xF81F`、各ファイル4,608 bytes
3. SDカードの `/poke/0001.bin` … `/poke/1025.bin` に配置。フォルムは `/poke/NNNNfK.bin`（`src/forms.h` 参照）
4. 保存ファイル `/poke/collection.bin` は自動で作成されます

本プロジェクトは非公式のファン作品であり、任天堂、クリーチャーズ、ゲームフリーク、ポケモンとは関係ありません。
