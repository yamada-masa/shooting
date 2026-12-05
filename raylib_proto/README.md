# STG 3本プロトタイプ (RayLib C++)

グラディウス、斑鳩、スターフォックスを意識した別ジャンル3本。
日本語表示とコントローラー対応済み。見た目はコード生成テクスチャ + 軽量シェーダで作っている (外部画像なし)。

## 構成
- `src/jp.hpp` — 日本語フォント (同梱TTF + 使用文字をソースから自動収集して豆腐を防ぐ)
- `src/pad.hpp` — コントローラー + キーボード共通入力
- `src/g1_side.cpp` — ゲーム1: 横スクロールSTG (グラディウス風) `game_side`
- `src/g2_command.cpp` — ゲーム2: 白黒切替STG (斑鳩風) `game_command`
- `src/g3_qte.cpp` — ゲーム3: 3DレールSTG (スターフォックス風) `game_qte`
- `assets/fonts/MPLUSRounded1c-Bold.ttf` — 日本語フォント (OFL)

## ビルドと実行
`build_fresh2` は実際に動作確認済みのビルドディレクトリ。新規ビルドは `build` でも良いが、
このリポジトリには Git 管理外の確認済みバイナリが `build_fresh2` に残っている。
```cmd
cd raylib_proto
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target game_side game_command game_qte
.\build_fresh2\game_side.exe
.\build_fresh2\game_command.exe
.\build_fresh2\game_qte.exe
```

初回は raylib 5.5 を git fetch するので数分かかる。
**実行は raylib_proto フォルダで行うこと** (フォントを `assets/fonts/` から読むため)。

## 操作 (共通)
- 移動: 左スティック / 十字キー / WASD・矢印
- 決定・射撃: パッドA / Z / Enter / Space / クリック
- 特殊: パッドY / C / 左Shift
- 停止: START / P、やり直し: 決定ボタン
- 演出切替: F1 (1パスシェーダのオン・オフ)

## 3本の違い
- ゲーム1 横スクロール: パワーカプセルで SPEED→MISSILE→DOUBLE→LASER→OPTION→BARRIER。3面。
- ゲーム2 白黒切替: 同色弾は吸収して倍率上昇、異色弾は被弾。同色攻撃で敵に大ダメージ。3面。
- ゲーム3 3Dレール: 奥へ自動前進、照準で狙撃、岩と敵弾を回避。3エリア。

## スクショ確認
```cmd
cd raylib_proto
build_fresh2\game_side.exe --shot
build_fresh2\game_command.exe --shot
build_fresh2\game_qte.exe --shot
```
`raylib_proto/shots/` にタイトルとプレイ画面のPNGが出る。動作確認はこれを目視する。
