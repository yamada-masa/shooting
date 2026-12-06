> 占有: Claude文書整備 ／ 可: 本注記の更新 ／ 不可: `raylib_proto/src/g1_side.cpp` 読取編集・ビルド/shot実行・クレデンシャル転記
> superseded(2026-12-06・部分): g2/g3ターゲット・12枚保存は旧い。現行: targetは `game_side` のみ、shots直下5枚（g1_title/draft/action/showdown/story）、直下 `shooting.exe` を正、中間exe・story・progress動画はコミット対象外。g1節の手順自体は有効。

# 05 構成とビルドと確認方法

## 構成

- `src/g1_side.cpp` 横スクロール×OVERDRIVE試作 `game_side`
- `src/g2_command.cpp` 白黒切替×OVERDRIVE試作 `game_command`
- `src/g3_qte.cpp` 3Dレール×OVERDRIVE試作 `game_qte`
- `src/jp.hpp` 日本語フォント共通
- `src/pad.hpp` コントローラーとキーボード共通入力
- `assets/fonts/MPLUSRounded1c-Bold.ttf` 日本語フォント

## ビルド

3本とも同じ骨格で作る。確認済み配置に合わせる。

```cmd
cd raylib_proto
cmake -S . -B build_fresh2 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_fresh2 --target game_side game_command game_qte
.\build_fresh2\game_side.exe
.\build_fresh2\game_command.exe
.\build_fresh2\game_qte.exe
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

`--shot` で各4枚ずつ保存して目視する。

```cmd
cd raylib_proto
build_fresh2\game_side.exe --shot
build_fresh2\game_command.exe --shot
build_fresh2\game_qte.exe --shot
```

保存先は `raylib_proto/shots/`。
`g1_title/cutin/action/ending.png` と `g2_*` と `g3_*` の計12枚。
文字化け、真っ黒、英語残りがないか見る。

## コミット前点検

- ビルドが通る
- 4枚の絵が壊れていない
- 日本語が豆腐になっていない
- コントローラーなしでも進む
- `build*/` と `shots/` と `*.exe` を入れない
