# ボス戦設計（BOSS-2 / BOSS-3）

状態: **提案（設計案）・未実装**  
対象: `TASK_QUEUE.md` の `BOSS-2` / `BOSS-3`  
根拠: `TASK_QUEUE.md`（BOSS-2/BOSS-3行）、`HANDOFF.md` 現状/次タスク文脈、現行コード `raylib_proto/src/g1_side.cpp` の参照名確認  
制約: 本ドキュメントのみ作成。`g1_side.cpp` は変更しない。コミットしない。
> 注記(2026-12-11 DOC-1): 本書は再設計提案。現行実装ではBOSS-1により `ST_BOSS→ST_DISCARD→ST_SHOWDOWN×3`（`kBossRounds=3`, commit `2f9745c`）が実装済み。SHOWDOWN撤去は未実施の提案。

## 1. 結論（BOSS-2）

ボス戦は **`ST_SHOWDOWN` の手札比べ画面にしない**。  
ボス戦中もゲームは **STGとして継続** し、役（陣形）完成は「比較」ではなく **必殺技トリガー** として扱う。

### 勝敗3系統（この3つだけ）

| 系統 | 条件 | 結果 | 扱い |
|---|---|---|---|
| S1 通常勝利 | プレイヤー側の役完成が先 | プレイヤー必殺技発動 → **ボス即撃破** | 主経路 |
| S2 通常敗北 | ボス側の役完成が先 | ボス必殺技発動 → **プレイヤー敗北** | 主経路 |
| S3 例外決着 | 役完成が起きる前にSTGだけで決着 | STG撃破/被撃破で決着 | **例外（稀）** |

決定ルール:
- S1/S2 は役完成の先着で一意に決める（同フレーム到達時の優先順は実装時に固定するが、仕様上は同時発生を想定しない）。
- S3 は例外ルート。通常の攻略導線・演出・説明は S1/S2（役完成→必殺技）を主経路にする。
- 「STGだけで決着」は許容するが、主仕様ではない。通常は役完成で決着させる。

## 2. 現行実装の確認（2026-12-11時点）

`raylib_proto/src/g1_side.cpp` の現行ボス戦は `ST_BOSS` / `ST_DISCARD` / `ST_SHOWDOWN` / `ST_DEBRIEF` の混成。

### 現行状態名（enum）
- `State`（L27）: `ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_DISCARD, ST_SHOWDOWN, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER`

### 現行ボス戦関連変数
- 回戦/結果: `kBossRounds = 3`（L743）, `bossRound/bossWins/bossLosses/bossLoopActive/bossRoundMsg`（L744-748）
- STG撃破フラグ: `bossKo`（L749, `ST_BOSS` でHP0時に true）
- ボスSTG: `bossHP/bossMaxHP/bossActive`（L754付近）, `bossDurNow`（L794）
- 捨て牌: `discardT/discardCursor`（L774付近）
- SHOWDOWN表示: `showWin`（L796）, `showT`（L797）, `endWin`（L1021付近で設定）
- shotフラグ: `shotShow`（L800）, `shotBoss1/shotBoss2/shotBossStg`（L802-803）, `shotDebrief`（L801）

### 現行フロー（BOSS-2と不一致）
- `ST_FLY` タイムアップ（L1151）: `bossLoopActive` なら `ST_DISCARD` へ、通常は `setupDraft()`
- `ST_BOSS` 開始（L1289-1295）: ボス戦初期化（`bossLoopActive=true`, round/win/loss reset, `bossKo=false`, `bossDurNow`設定）
- `ST_BOSS` 中（L1355-1365）: 自弾命中で `bossHP` 減少、`bossHP<=0` で `bossKo=true`（当回戦の比べ有利扱い）
- `ST_BOSS` タイムアップ（L1377）: `ST_DISCARD` へ
- `ST_DISCARD`（L1380-1415）: 捨て1枚→山（`wall`）から1枚引く→ `setupShowdown()` を呼ぶ
- `setupShowdown()`（L971-1026）: `EvalForm(myTiles/bossTiles/allyTiles)` で比較し `showWin/endWin` を決定して `ST_SHOWDOWN` へ
- `ST_SHOWDOWN`（L1416-1451）: `showT` 経過後に次回戦なら `ST_BOSS`、最終なら `ST_DEBRIEF`（勝利）または `ST_GAMEOVER`（敗北）
- `ST_DEBRIEF`（L1454-1474, 描画 L2053-2074）: 勝敗文言表示後、次ステージ/ENDING/GAMEOVERへ

不一致点（撤去理由）:
- 現行は `ST_DISCARD` 後に `setupShowdown()` で手札比較し、`ST_SHOWDOWN` で勝敗表示している。
- BOSS-2 では勝敗は「役完成先着による必殺技」で即決着し、比較画面を挟まない。

## 3. BOSS-2 詳細仕様

### 3.1 基本原則

- ボス戦中もプレイ主体は STG（移動・回避・射撃・敵/弾処理）。
- 麻雀要素（手札・役進捗）は STG と並走する内部進捗であり、勝敗確定は必殺技トリガーで行う。
- `ST_DEBRIEF` は結果表示（勝敗・決め手）に使うが、`ST_SHOWDOWN` のような手札比較UIは使わない。

### 3.2 役完成トリガー（必殺技）

#### S1: プレイヤー役完成（通常勝利）
- 条件: プレイヤーの役完成条件が成立（先着）。
- 発動:
  1. プレイヤー必殺技演出開始
  2. ボスへ必中/確定ダメージ相当を適用
  3. **ボス即撃破**（HP残量に依存しない）
- 結果: 勝利。`ST_DEBRIEF` に遷移して結果表示。

#### S2: ボス役完成（通常敗北）
- 条件: ボスの役完成条件が成立（先着）。
- 発動:
  1. ボス必殺技演出開始
  2. プレイヤーへ必中/確定被弾相当を適用
  3. **プレイヤー敗北**
- 結果: 敗北。`ST_DEBRIEF`（敗北表示）へ遷移し、その後の遷移は既存ルールに従い `ST_GAMEOVER` へつなぐ（現行の敗北時挙動を踏襲）。

#### S3: STGのみ決着（例外）
- 条件: プレイヤー/ボスいずれの役完成も成立する前に STG だけで決着。
- 例:
  - 例外S3a: ボスHPをSTGで削り切る（現行 `bossKo` 相当の状況）
  - 例外S3b: プレイヤーHPが0になる等のSTG被撃破
- 結果: 例外決着として処理するが、表示は `ST_DEBRIEF` に集約する（S1/S2と同じ結果画面枠で「例外決着」を明示）。

### 3.3 状態遷移（BOSS-2目標）

`ST_SHOWDOWN` を除去し、勝敗表示は「必殺技演出 + `ST_DEBRIEF`」へ集約する。

```mermaid
stateDiagram-v2
    [*] --> ST_BOSS
    ST_BOSS --> ST_DISCARD: 役進捗更新タイミング（捨て/引き）
    ST_DISCARD --> ST_BOSS: 役未完成（STG継続）
    ST_DISCARD --> ST_DEBRIEF: S1 プレイヤー役完成（必殺技→ボス即撃破）
    ST_DISCARD --> ST_DEBRIEF: S2 ボス役完成（ボス必殺技→プレイヤー敗北）
    ST_BOSS --> ST_DEBRIEF: S3 例外（STGのみ決着）
    ST_DEBRIEF --> ST_STORY: 勝利かつ次ステージあり
    ST_DEBRIEF --> ST_ENDING: 勝利かつ最終ステージ
    ST_DEBRIEF --> ST_GAMEOVER: 敗北
```

補足（実装時の許容）:
- 必殺技演出のために専用状態を追加する場合は可。ただし **`ST_SHOWDOWN` を復活させない** こと。
- 役進捗更新フェーズとして `ST_DISCARD` は残してよい（現行の捨て1枚→引き1枚操作を活かせる）。

### 3.4 ボス役進捗 / データ設計（実装指針）

`setupShowdown()` の `EvalForm` 比較（点数勝敗）に依存しない。

最低限必要な判定情報:
- `playerRoleReady`（プレイヤー役完成）
- `bossRoleReady`（ボス役完成）
- `battleResult`（`None / PlayerSpecialWin / BossSpecialLose / StgExceptionalWin / StgExceptionalLose` など）

表示情報（STG中またはSTGに重ねるUI）:
- プレイヤー役進捗（狙い役・残り条件）
- ボス役進捗（完成が近い警告）
- ルール表示（先に役完成した側が必殺技）

## 4. BOSS-3 SHOWDOWN撤去計画

### 4.1 撤去対象参照（現行コード実測）

以下は `ST_SHOWDOWN` 撤去時に削除/置換が必要な参照（`rg` 実測ベース、行は目安）。

| 種別 | 現行参照（状態名/関数/変数） | 行（目安） | 撤去・置換方針 |
|---|---|---:|---|
| enum/state | `enum State { ... ST_BOSS, ST_DISCARD, ST_SHOWDOWN, ST_DEBRIEF ... }` | L27 | `ST_SHOWDOWN` を enum から削除 |
| setup関数 | `auto setupShowdown = [&]() { ... }` | L971-1026 | 削除。役完成判定＋必殺技結果確定処理へ置換 |
| discard→showdown呼び出し | `setupShowdown();`（手動捨て確定後） | L1400 | `doDiscard()` 後に役完成判定。未完成なら `ST_BOSS` 継続、完成ならS1/S2結果確定 |
| discard→showdown呼び出し | `setupShowdown();`（shotMode自動捨て） | L1413 | 同上（shotMode分岐も同一ルール） |
| showdownハンドラ | `} else if (st == ST_SHOWDOWN) { ... }` | L1416-1451 | 削除。`showT` 待機・回戦分岐・次 `ST_BOSS` 遷移を廃止し、結果確定後に `ST_DEBRIEF`/`ST_GAMEOVER` へ |
| 背景分岐 | `st == ST_SHOWDOWN || st == ST_ENDING || st == ST_STORY || st == ST_DISCARD || st == ST_DEBRIEF` | L1563 | `ST_SHOWDOWN` 条件を削除 |
| 背景色分岐 | `if (st == ST_SHOWDOWN || st == ST_ENDING) top = ...` | L1579 | `ST_SHOWDOWN` 条件を削除（必要なら `ST_DEBRIEF` 用色を別途定義） |
| draw本体（比較UI） | `if (st == ST_SHOWDOWN) { ... }` | L1957-2051 | 削除。左右手札比較・`showWin` 文言・`要因:布陣勝ち` 等のSHOWDOWN UIを廃止 |
| shot/save分岐 | `if (st == ST_SHOWDOWN && showT > 0.5f) { ... SaveShot(\"g1_boss1/2/showdown.png\") ... }` | L2121-2128 | SHOWDOWN撮影を削除/置換（`ST_BOSS`/必殺技/`ST_DEBRIEF` の撮影に再設計） |
| SHOWDOWN用表示/結果変数 | `showWin`, `showT`, `endWin` | L796-797, L1000-1022, L1417-1425, L1959-2070 | SHOWDOWN専用意味を廃止し、決着種別（S1/S2/S3）ベースの変数へ置換 |

同時に整理が必要な関連参照（SHOWDOWN前提の回戦/比較ロジック）:
- `kBossRounds`（L743）: 現行3回戦比較の定数。即決着仕様に合わせて廃止または再定義
- `bossRound/bossWins/bossLosses/bossLoopActive`（L744-747, L884, L990-1014, L1151, L1289, L1428-1442, L1691, L1696-1698, L1953, L1996）: 現行「3回戦比べ」制御。BOSS-2では必殺技即決着に再設計
- `bossRoundMsg`（L748, L1290, L1431, L1691）: 回戦メッセージ。回戦制廃止時は削除
- `bossKo`（L749, L884, L988, L1289, L1355-1365, L1434, L1697）: 現行は「STG撃破=比べ有利」。BOSS-2では S3 例外決着フラグ/理由として再定義
- `shotShow`（L800, L2126-2127）: SHOWDOWN撮影フラグ。命名/用途を再定義または削除
- `LoseReason(myForm, bossForm)`（L2065）: `ST_DEBRIEF` の敗因表示。SHOWDOWN比較由来の敗因から、S2/S3用の敗因（ボス必殺技/例外STG）へ置換

### 4.2 撤去後の置換フロー（特殊攻撃結果 + debrief表示）

#### 置換フロー（実装順）
1. `setupShowdown()` を削除し、`ST_DISCARD` の確定処理（捨て→引き）後に **役完成判定** を実行する。
2. 判定結果で分岐する。
   - 未完成: `ST_BOSS` に戻してSTG継続（次の役進捗更新まで戦闘）
   - プレイヤー役完成: S1（プレイヤー必殺技）結果をセット
   - ボス役完成: S2（ボス必殺技）結果をセット
3. S1/S2/S3 の結果が確定したら、必殺技演出（または例外決着演出）を再生する。
4. 演出終了後に `ST_DEBRIEF` へ遷移し、勝敗を表示する。
5. `ST_DEBRIEF` から既存の進行ルールで遷移する。
   - 勝利: 次 `ST_STORY`（次ステージ）または `ST_ENDING`
   - 敗北: `ST_GAMEOVER`

#### `ST_DEBRIEF` で表示する内容（SHOWDOWNの代替）
- 勝敗: 勝利 / 敗北
- 決着種別: 必殺技（S1/S2） / 例外STG（S3）
- 決め手:
  - S1: プレイヤー役名 + 「必殺技でボス撃破」
  - S2: ボス役名 + 「ボス必殺技で敗北」
  - S3: 「例外決着（STGのみ）」+ 撃破/被撃破理由
- 次アクション: 次ステージへ / ENDINGへ / GAMEOVERへ

### 4.3 参照ゼロ方針（実装DoD）

`BOSS-3` 実装完了時、`raylib_proto/src/g1_side.cpp` から以下の SHOWDOWN 用途参照が残らないこと。

- `ST_SHOWDOWN`
- `setupShowdown()`
- `ST_SHOWDOWN` 用の handler / draw / background / shot 分岐
- `showWin` / `showT` / `shotShow` の SHOWDOWN 比較UI用途

確認コマンド（実装時）:
- `rg -n "ST_SHOWDOWN|setupShowdown|showWin|showT|shotShow" raylib_proto/src/g1_side.cpp`

（必要に応じて `bossRoundMsg` / `kBossRounds` / `bossWins` / `bossLosses` / `bossKo` も、回戦比較UIを撤去した後の新仕様に合わせて整理する）

## 5. 非目標（このドキュメントではやらない）

- `g1_side.cpp` の実装変更
- `EvalForm` の仕様変更・削除判断（SHOWDOWN撤去後に未使用なら別タスクで整理）
- 演出アセット追加/差し替え
- コミット/ビルド/shot実行
