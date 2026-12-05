# STG 3本プロトタイプ (RayLib C++ / 箱だけ)

グラディウス、斑鳩、スターフォックスを意識した別ジャンル3本。
アセットなし、RTX4060配慮 (箱と丸だけ)。日本語表示とコントローラー対応済み。

## 構成
- `src/jp.hpp` — 日本語フォント共通 (Windows搭載フォントを利用)
- `src/pad.hpp` — コントローラー + キーボード共通入力
- `src/g1_side.cpp` — ゲーム1: 横スクロールSTG (グラディウス風) `game_side`
- `src/g2_command.cpp` — ゲーム2: 白黒切替STG (斑鳩風) `game_command`
- `src/g3_qte.cpp` — ゲーム3: 3DレールSTG (スターフォックス風) `game_qte`
- 旧プロト (`src/main.cpp`, `cine.cpp`, `card.cpp`) は参考用に残してある

## ビルド (Windows + MinGW + Ninja)
```cmd
cd raylib_proto
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target game_side game_command game_qte
.\build\game_side.exe
.\build\game_command.exe
.\build\game_qte.exe
```

初回は raylib 5.5 を git fetch するので数分かかる。

## 操作 (共通)
- 移動: 左スティック / 十字キー / WASD・矢印
- 決定・射撃: パッドA / Z / Enter / Space / クリック
- 特殊: パッドY / C / 左Shift (横:強化、斑鳩:白黒切替、3D:回避ダッシュ)
- 停止: START / P、やり直し: 決定ボタン

## 3本の違い
- ゲーム1 横スクロール: パワーカプセルで SPEED→MISSILE→DOUBLE→LASER→OPTION→BARRIER。3面構成。
- ゲーム2 白黒切替: 同色弾は吸収して倍率上昇、異色弾は回避。同色攻撃で敵に大ダメージ。3面構成。
- ゲーム3 3Dレール: 奥へ自動前進、照準で狙撃、岩と敵弾を回避。距離で3エリア突破。

## 面白さ検証
旧 `docs/fun_review.md` の5軸は旧プロト用。新3本は「別ゲームとして触って楽しいか」で見る。
