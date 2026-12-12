# BREAK THROUGH // OVERDRIVE（仮）

強奪ドラフト型STG × 麻雀ロジックのプロトタイプ。RayLib（C++）製。
画面に出すのは14枚の作戦チップと陣形だけ。麻雀の面子・役は裏の判定にのみ使う。

## ゲーム概要

- 横スクロールSTG。移動と回避が主体で、弾は自動で撃つ。
- 敵撃破・生存・回収で**布陣片ゲージ**が貯まり、20でドラフトが発火する（1ステージ上限6回）。
- ドラフトは9枚（3×3）から2枚を強奪。残りはボス・第三勢力・味方が取り、1枚は流れる。
- 初期2枚＋最大6回×2枚＝14枚。その陣形でボスと編成比べを行う。
- 表記は紅・蒼・碧の作戦チップと指令チップ。裏で麻雀の面子・対子・役を判定する。
- 被弾1回、または補給ゲージ0でゲームオーバー。
- 全3ステージで1周約5〜7分。結末は Ending S → A → C → B の優先順で判定する。
- 物語・ライバル台詞の正本は `docs/drama/short-story.md`。

## ビルド手順

必要環境: CMake、Ninja、C++コンパイラ。raylib 5.5 は初回configure時に取得される。

```cmd
cmake -S raylib_proto -B raylib_proto/build_fresh2 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build raylib_proto/build_fresh2 --target game_side
copy /y raylib_proto\build_fresh2\game_side.exe shooting.exe
```

ROMは必ずプロジェクト直下の `shooting.exe` を正とする。実行もプロジェクト直下で行う。

```cmd
shooting.exe
```

## 実行オプション

| オプション | 内容 |
| --- | --- |
| なし | 通常起動。TITLEから手動で進行する。 |
| `--shot` | 自動進行でスクリーンショットを `shots/` に保存する（約50秒）。 |
| `--test-forms` | 陣形判定のテストのみ実行する。 |
| `--auto [N] [--seed S]` | AIが自動で通しプレイし、勝率・Ending分布・平均クリア時間・死因分布を測定する（デモ・確認用）。 |

## 入力

| 操作 | キーボード | ゲームパッド |
| --- | --- | --- |
| 移動 | WASD / 矢印 | 左スティック / 十字キー |
| 決定 | Z / Enter / Space / 左クリック | A / START |
| キャンセル | X / Esc | B |
| 特殊 | C / Shift | Y |
| ポーズ | P | START |

## 画面の流れ

```text
TITLE → STORY → FLY → DRAFT →（確定後1秒演出）→ FLY …
                              │（上限6回）
                              ↓
                            BOSS → DEBRIEF → 次STORY / ENDING
                                              ↘ GAMEOVER（被弾 / 補給0）
```

- **TITLE:** 開始。クリア後はENDING通算表示と図鑑項に接続する。
- **STORY:** 各ステージ導入。リナ／ライバルの会話を3ページで表示する。
- **FLY:** 約14秒の横スクロールSTG。敵撃破で布陣片ゲージが貯まる。
- **DRAFT:** 布陣片ゲージ20で発火。9枚から2枚を選び、確定後1秒の連携演出を挟む。
- **BOSS:** ボス専用STGと捨て1枚／引き1枚を交互に行い、役完成・ボスHP0・被弾で決着する。SHOWDOWNの手札比べ画面は使わない。
- **DEBRIEF:** 勝敗・陣形名・決め手を表示。勝利なら次STORY、最終ステージならENDINGへ。
- **GAMEOVER:** 被弾1回または補給0で到達。同ステージ最初から再挑戦できる。

## アセット配置

```text
raylib_proto/assets/
  img/    背景・ロゴ・顔グラフィック・チップ・ボス画像
  se/     se_bomb / se_decide / se_draft / se_laser / se_showdown
  bgm/    bgm_stage_5min.ogg（通し1曲を優先）
  fonts/  MPLUSRounded1c-Bold.ttf
```

読み込みは `raylib_proto/assets/...` と `assets/...` の両方を候補にする。
画像・音声が欠損している場合は、コード生成テクスチャ／無音へフォールバックする。
BGMは通し1曲（`bgm_stage_5min.ogg`）を正とし、短尺版は予備として残す。

## ドキュメント索引

- `design.md` — 企画・設計の現行正本（改訂版5、2026-12-12）。
- `docs/spec-jam-v0.1.md` — ジャム版仕様の最上位正本。
- `docs/design-vs-cycle.md` — VSライク・サイクル再設計（提案）。
- `docs/design-weapon-growth.md` — 武器成長・34種の永続武装・背後敵（提案）。
- `docs/design-boss-battle.md` — ボス戦設計（提案）。
- `docs/drama/` — `short-story.md`（物語・台詞の正本）、`stage1.json`〜`stage3.json`、`scenario.md`（割当対応表）。
- `skills/` — ビルド・shot・検証・アセット生成などの手順書。
- `HANDOFF.md` / `TASK_QUEUE.md` — 実装状況と残タスク。
