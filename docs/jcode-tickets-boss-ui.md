# jcode tickets: BOSS-4混入撤去 + UI重なり解消

> 注意（BOSS-4共通）: WTに未コミット実装済みの可能性がある。WT既存差分の確認を先に行い、済んでいれば不足分のみ実施すること（grepで現状確認し、既存差分を巻き戻さない）。
> 共通: `raylib_proto/src/g1_side.cpp` のみ。1件50行以内。成功条件の shot は `shots/` 既存名を使う。

### BOSS4-0: WT既存差分の有無確認
検索: `bool showEnt =` / `bullets.clear()` / `endDiscardCycle`
やる: 編集せず現状を分類（未済/済み箇所3点）し、不足分だけ次チケットへ申し送る。背景差替は触らない。
成功条件: build OK / test-forms ALL OK / shotなし（確認のみ・コード変更なしのためshot画面名なし）
根拠: 確認のみ・コード変更なしのためshot対象の画面遷移がなく、例外としてshotを新規に要求しない。
失敗時: 検索0件なら BLOCKED（現行コードと仕様メモの不一致を報告）
依存: なし

### BOSS4-1: showEntをホワイトリスト化（麻雀画面へ実体を出さない）
検索: `bool showEnt =`
やる: ブラックリストなら `bool showEnt = (st == ST_FLY || st == ST_ACTION || st == ST_BOSS);` ＋BOSS-4コメントへ置換。既にその形なら確認のみで無編集。描画ループは消さない。
成功条件: build OK / test-forms ALL OK / shot g1_discard1 / g1_special
失敗時: ST_BOSS で艦・弾が消える場合は差分を戻し BLOCKED
依存: BOSS4-0

### BOSS4-2: 遷移境界で bullets/caps/enemies をclear
検索: `st = ST_DISCARD;` / `st = ST_SPECIAL;` / `endDiscardCycle`
やる: BOSS→DISCARD・DISCARD→BOSS復帰・resolveBattle→SPECIAL の3境界で `bullets.clear(); caps.clear(); enemies.clear();` を揃える。既にある境界は残し、欠けた分（特に enemies）だけ追加。ボス本体ガード `st == ST_BOSS && bossActive` は不変更。
成功条件: build OK / test-forms ALL OK / shot g1_discard2 / g1_draft / g1_bossstg
失敗時: 復帰後ST_BOSSで弾幕が出なければ該当境界の追加を戻し BLOCKED
依存: BOSS4-1

### UI3-1: ST_DRAFT 常時ガイド行＋牌横ラベル
検索: `ST_DRAFT` のヒント行 `FL` 描画周辺 / `全体リロード`
やる: ガイドを画面下部専用レーンへ1行固定:「←→↑↓/十字・スティック: 移動 | A/Z・決定: 選択・確定 | B/X: 解除 | B/X: 全体リロード（残りN/なし）」。カーソル牌の外側に「決定で選択/解除/確定」ラベル（牌上に被せない）。帯線の下に置かない。
成功条件: build OK / test-forms ALL OK / shot g1_draft
失敗時: ラベルが牌に被る配置しかできない場合はガイド行のみ入れラベルは保留へ回し継続
依存: BOSS4-2

### UI3-2: ST_DISCARD 常時ガイド行＋捨てるラベル
検索: `ST_DISCARD` の `決定で捨てる` プロンプト行周辺
やる: 既存プロンプトを下部ガイドレーンへ移し「←→/十字・スティック: 移動 | A/Z・決定: 捨てる | B/X: なし（戻る操作なし）」に置換。カーソル牌の外側へ「決定で捨てる」。見出し4行は帯内に固定間隔で収める。
成功条件: build OK / test-forms ALL OK / shot g1_discard1 / g1_discard2
失敗時: 盤面が帯からはみ出す場合は盤面位置を変更せずガイドのみ移して継続
依存: UI3-1

### UI3-3: ST_STORY / ST_DEBRIEF 決定行を帯外下部へ
検索: `決定で次へ`
やる: 両画面の決定行＋ページ番号を帯線の外、下部ガイドレーンへ統一（「A/Z・決定: 次へ」）。本文帯の高さ・顔グラ帯は変更しない。
成功条件: build OK / test-forms ALL OK / shot g1_story2 / g1_debrief
失敗時: 帯外に置くと本文と重なる場合は DEBRIEF のみ先行し STORY は保留へ
依存: UI3-2

### UI-RETREAT-1: ST_DRAFT/DISCARD 帯の退避（優先度高）
検索: `TexDarkPanel(0,90` / `DrawChipTile` の候補牌描画周辺
やる: HUD帯(0-60)・ゲージ帯(61-92)にカードを入れない。麻雀画面では共通HUDの手札ミニチュアを描かない。候補牌3行目と下部パネル・陣形行の近接を、行間/開始yの小調整で解消（盤面ロジック不変更）。
成功条件: build OK / test-forms ALL OK / shot g1_draft / g1_discard1
失敗時: 1280x720に収まらない場合は盤面縮小をせず保留へ回す
依存: UI3-2

### UI-RETREAT-2: ST_BOSS帯とゲージ帯の分離
検索: `TexSolid(0,96` のボス帯描画周辺 / ゲージ文字列 `SPEED`
やる: ボス帯テキスト3行をゲージ帯(61-92)と重ならない位置へ下げる（帯開始yを93以降に）。HPバー・ボス本体位置は変更しない。
成功条件: build OK / test-forms ALL OK / shot g1_bossstg
失敗時: ボス本体と帯が重なる場合は帯のみ下げて本体は不変更とし継続
依存: UI3-3

## 保留（列挙のみ・次回以降）
- O-03/O-04/O-05: DRAFT下段パネル・陣形行・手札の細部近接（RETREAT-1で未解消分）
- O-11: ST_STORY中央帯と左右キャラ帯の近接（本文再配置は保留）
- O-15: ST_BOSS本体画像と帯テキストの衝突（本体移動は保留）
- 背景全面描画を麻雀画面で止める任意ガード（§2-4、既定は現状維持）
- 牌横ラベルのカーソル追従微調整（UI3-1で固定配置に fallback した分）

## TEST追補（spec §12.4 未実装2件・task-queue-audit §4 根拠）

### TEST-1: reg-stage1-wall 本番側badStage1検証をtest-formsへ追加
検索: `check("reg-chiitoitsu-none"` / `badStage1`
やる: `--test-forms` の `check(` 呼出列末尾へ、Stage1モードで200回 `drawWall` を抽選し全牌が数牌かつ数字2〜8であることを検証するcheckを1件追加する。本番側 `drawWall` / `badStage1` の既存実装は変更しない。
成功条件: build OK / test-forms ALL OK（件数が14→15）/ shot不要（CLIのみ）
失敗時: 200回中に1・9・指令が混入する、または再抽選が無限ループする場合は差分を戻し BLOCKED
依存: なし

### TEST-2: reg-ai-seed 同一シード再現の検証をtest-formsへ追加
検索: `std::mt19937 rng(12345)`
やる: 同一シード（`rng(12345)`）で抽選を2回行い、結果（ボス取得列）が一致することを検証するcheckを1件追加する。
成功条件: build OK / test-forms ALL OK（件数が15→16）/ shot不要（CLIのみ）
失敗時: 同一シード2回で取得列が不一致の場合は差分を戻し BLOCKED
依存: TEST-1
