# STG 3本プロトタイプ (RayLib C++)

グラディウス、斑鳩、スターフォックスを意識した別ジャンル3本。
日本語表示とコントローラー対応済み。見た目は `assets/` の結線済み画像（img / se / bgm）とコード生成テクスチャで作っている。

## 構成
- `src/jp.hpp` — 日本語フォント (同梱TTF + 使用文字をソースから自動収集して豆腐を防ぐ)
- `src/pad.hpp` — コントローラー + キーボード共通入力
- `src/screen.hpp` / `src/screen.cpp` — 論理1280x720描画を1920x1080窓へ拡大表示する共通画面 (RES-FHD-1 Option B)
- `src/g1_side.cpp` — ゲーム1: 横スクロールSTG (グラディウス風) `game_side`
- `src/g2_command.cpp` — ゲーム2: 白黒切替STG (斑鳩風) `game_command`
- `src/g3_qte.cpp` — ゲーム3: 3DレールSTG (スターフォックス風) `game_qte`
- `assets/fonts/MPLUSRounded1c-Bold.ttf` — 日本語フォント (OFL)
- `assets/img/` `assets/se/` `assets/bgm/` — 結線済みのアセット画像・SE・BGM

## ビルドと実行
現行のビルドディレクトリは `build/` のみ。旧 `build_fresh2/` は退避済みで参照しない。
`game_side` は POST_BUILD でプロジェクト直下の `shooting.exe` へコピーされる（手動copy不要）。

```cmd
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target game_side game_command game_qte
..\shooting.exe
build\game_command.exe
build\game_qte.exe
```

初回は raylib 5.5 を git fetch するので数分かかる。
実行時のカレントディレクトリには依存しない。フォント・アセット・ドラマJSONは exe 相対で解決される（`jp.hpp` の `ExeDir()`、`assets.cpp` / `drama.cpp` の exe 相対候補）。ただし配布はフォルダ一式とする。exe 単体では `assets/` と `docs/drama/` が無く、画像・音声・ドラマはフォールバックまたは無音に落ちる。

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
..\shooting.exe --shot
build\game_command.exe --shot
build\game_qte.exe --shot
```
カレントディレクトリの `shots/` にPNGが出る。ゲーム1の台帳は13面（`g1_title` / `g1_story` / `g1_story2` / `g1_story3` / `g1_debrief` / `g1_draft` / `g1_action` / `g1_bossstg` / `g1_discard1` / `g1_discard2` / `g1_special` / `g1_ending` / `g1_gameover`）。うち `g1_gameover` は保存経路のみ実装済みで現行の追跡12枚には未生成。動作確認はこれを目視する。
