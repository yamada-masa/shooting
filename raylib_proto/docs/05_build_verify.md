# 05 構成とビルドと確認方法

## 構成

- `src/overdrive.cpp` 本命1本。状態機械と描画を集約
- `src/jp.hpp` 日本語フォント共通
- `src/pad.hpp` コントローラーとキーボード共通入力
- `src/g1_side.cpp` 参考資料。横スクロールの見た目
- `src/g2_command.cpp` 参考資料。白黒と吸収の見た目
- `src/g3_qte.cpp` 参考資料。3Dレールの描画とフォグ
- `assets/fonts/MPLUSRounded1c-Bold.ttf` 日本語フォント

## ビルド

本命だけ作る。確認済み配置に合わせる。

```cmd
cd raylib_proto
cmake -S . -B build_fresh2 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_fresh2 --target game_overdrive
.\build_fresh2\game_overdrive.exe
```

実行は `raylib_proto` フォルダで行う。
フォントを `assets/fonts/` から読むため。

## 操作

- 開始と決定：パッドA、Z、Enter、Space、クリック
- 選択：左右。スティック、十字、矢印、AD
- 特殊表示なし。停止：START、P
- やり直し：結末画面で決定
- 演出切替：F1

キーボードだけで最後まで遊べる。

## 確認方法

`--shot` で4枚を保存して目視する。

```cmd
cd raylib_proto
build_fresh2\game_overdrive.exe --shot
```

保存先は `raylib_proto/shots/`。
`od_title.png` と `od_cutin.png` と `od_action.png` と `od_ending.png`。
文字化け、真っ黒、英語残りがないか見る。

## コミット前点検

- ビルドが通る
- 4枚の絵が壊れていない
- 日本語が豆腐になっていない
- コントローラーなしでも進む
- `build*/` と `shots/` と `*.exe` を入れない
