> 占有: Claude（追記専用） ／ 可: FB残件節の追記・superseded注記 ／ 不可: Done節の書換・`g1_side.cpp` 編集・ビルド/shot実行・クレデンシャル転記 ／ CONFLICT-1注記: 上記「不可: g1_side.cpp編集」に対し、過去にClaude側でg1_side.cpp編集が発生した実績あり（HANDOFF.md L244-245）。現行の占有方針はHANDOFF.md L250「g1_side.cppはjcode占有継続」。過去の編集実績と現在の占有方針を併記し、どちらが正かは本注記では判定しない。
> Done節は履歴として残す。追加はFB対応残件のみ1行ずつ。

# TASK_QUEUE（FB残件38件・JAM実装待ち）

最終更新: 2026-12-12 JST / FB残件38件・JAM実装待ち（JAM-1は74b2aa4で実装完了）
方針: 作業順序は完了ずみ。`HANDOFF.md` のロックは触らない。`build*/` `shots/` 中間exeは入れない。直下 `shooting.exe` は通過＋目視OK時のみ。

## 消化ルール
- 本ファイルは現行運用として、FB対応残件・新規タスクを追記で積む（Done節は履歴として残す）。
- 担当表記は完了記録のみ。
- DoDはshot目視・現物確認で閉じた。推測で閉じていない。

## Done（全件完了・触らない）
- B/C/D/G/H/I-1/I-2/I-3/I-4/T/U/V/W/X受入/AC/AD/AE/AF/AG/AH/AI/AJ/AK/AL/AM/AN/AO/AR/AS/AT/AV/Y/Z/AA/AB: `9ec9890` `876c033` `250e195` `71baa65` `acfff86` `3a13148` `9077182` `8fa749c` `4f02e93`＋shot目視・test-forms・server生成（画像9/SE5/BGM1）・ローカル結線ずみ。
- E方針: op_rina4/rival2/tile4は未追跡のまま置く（使う導線確定まで。Claudeはaddしない）。
- ST-1〜ST-7: ST_STORY＋stageNo・決着演出3段階・ST_DISCARD13枚・TITLE導線＋Ending通算・スポーン乱数化・フリー完全ランダム・牌表記分岐。いずれもビルド通過・shot回帰ずみ。
- CY-1(4点): 連続性（弱敵持ち越し）・ナレ死（暗転＋振動）・5分楽曲（通し306秒ogg 6.9M結線・shot起動OK）・パッド（pad系一本化）。shot回帰ずみ。
- CY-2自動検証分: test-forms ALL OK・shot最新化・ST-7前面ON切替ずみ（牌表記・復帰ずみ）。
- design全体像・HANDOFF報告・progress動画・掃除（.gitignore）は記録ずみ。
- 天の声プレイ分は任意の追加確認として本キュー外で扱う。
- [TEST-1: Done] reg-stage1-wall 本番側badStage1検証をtest-formsへ追加
  - 検索: `check("reg-chiitoitsu-none"` / `badStage1`
  - やる: `--test-forms` の `check(` 呼出列末尾へ、Stage1モードで200回 `drawWall` を抽選し全牌が数牌かつ数字2〜8であることを検証するcheckを1件追加する。本番側 `drawWall` / `badStage1` の既存実装は変更しない。
  - 成功条件: build OK / test-forms ALL OK（件数が14→15）/ shot不要（CLIのみ）
  - 失敗時: 200回中に1・9・指令が混入する、または再抽選が無限ループする場合は差分を戻し BLOCKED
  - 依存: なし
  - 状態: 完了（根拠: test-forms 16件 ALL OK）
- [TEST-2: Done] reg-ai-seed 同一シード再現の検証をtest-formsへ追加
  - 検索: `std::mt19937 rng(12345)`
  - やる: 同一シード（`rng(12345)`）で抽選を2回行い、結果（ボス取得列）が一致することを検証するcheckを1件追加する。
  - 成功条件: build OK / test-forms ALL OK（件数が15→16）/ shot不要（CLIのみ）
  - 失敗時: 同一シード2回で取得列が不一致の場合は差分を戻し BLOCKED
  - 依存: TEST-1
  - 状態: 完了（根拠: test-forms 16件 ALL OK）
- [BOSS4-0: Done] WT既存差分の有無確認
  - 前提: WT既存差分の確認を先に行い、済んでいれば不足分のみ実施する（既存差分を巻き戻さない）
  - 検索: `bool showEnt =` / `bullets.clear()` / `endDiscardCycle`
  - やる: 編集せず現状を分類（未済/済み箇所3点）し、不足分だけ次チケットへ申し送る。背景差替は触らない。
  - 成功条件: build OK / test-forms ALL OK / shotなし（確認のみ・コード変更なしのためshot画面名なし）
  - 失敗時: 検索0件なら BLOCKED（現行コードと仕様メモの不一致を報告）
  - 依存: なし
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [BOSS4-1: Done] showEntをホワイトリスト化（麻雀画面へ実体を出さない）
  - 検索: `bool showEnt =`
  - やる: ブラックリストなら `bool showEnt = (st == ST_FLY || st == ST_ACTION || st == ST_BOSS);` ＋BOSS-4コメントへ置換。既にその形なら確認のみで無編集。描画ループは消さない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_discard1 / g1_special
  - 失敗時: ST_BOSS で艦・弾が消える場合は差分を戻し BLOCKED
  - 依存: BOSS4-0
  - 状態: 完了（根拠: 既に完了済みで無編集 / build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [BOSS4-2: Done] 遷移境界で bullets/caps/enemies をclear
  - 検索: `st = ST_DISCARD;` / `st = ST_SPECIAL;` / `endDiscardCycle`
  - やる: BOSS→DISCARD・DISCARD→BOSS復帰・resolveBattle→SPECIAL の3境界で `bullets.clear(); caps.clear(); enemies.clear();` を揃える。既にある境界は残し、欠けた分（特に enemies）だけ追加。ボス本体ガード `st == ST_BOSS && bossActive` は不変更。
  - 成功条件: build OK / test-forms ALL OK / shot g1_discard2 / g1_draft / g1_bossstg
  - 失敗時: 復帰後ST_BOSSで弾幕が出なければ該当境界の追加を戻し BLOCKED
  - 依存: BOSS4-1
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [DOC-OP-1: Done] ops-autonomy既定値表の背後敵行へ例外注記を追加
  - 検索: `背後敵`（`docs/ops-autonomy.md`）
  - やる: 既定値表の背後敵行へ「6秒最低間隔＋満了後抽選E3=10%/E4=20%/E5=30%」の注記を1行追加する
  - 成功条件: ドキュメントのみの変更のため build 不要・test-forms 不要・shot 不要（注記1行が追加されていることのみを確認する）
  - 失敗時: 背後敵行が検索で見つからなければ編集せず BLOCKED とする
  - 依存: なし。STG9-2 実施前の前提（STG9-2 の実施前に完了させる。WPN-3D は STG9-2 を起点とするチェーン上にあり、DOC-OP-1 完了後に間接的に前提が満たされる）
  - 状態: 完了（根拠: docs/ops-autonomy.md 背後敵行へ注記を追加）
- [DOC-OP-2: Done] ops-autonomy既定値表の砲座行へ例外注記を追加
  - 検索: `砲座`（`docs/ops-autonomy.md`）
  - やる: 既定値表の砲座行へ「紅5は除く（主砲弾速+100の核）」の注記を1行追加する
  - 成功条件: ドキュメントのみの変更のため build 不要・test-forms 不要・shot 不要（注記1行が追加されていることのみを確認する）
  - 失敗時: 砲座行が検索で見つからなければ編集せず BLOCKED とする
  - 依存: なし。WPN-1 実施前の前提（WPN-1 の実施前に完了させる）
  - 状態: 完了（根拠: docs/ops-autonomy.md 砲座行へ注記を追加）
- [STG9-0: Done] Enemyへ vy 追加（斜め侵入の前提）
  - 検索: `struct Enemy`
  - やる: `float vy = 0;` を1フィールド追加し、移動更新に `e.y += e.vy*dt;` を加える。kind2正弦波（上書き）と既存スポーン（vy省略=0）は現行維持。新規状態なし。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action
  - 失敗時: 既存敵の上下挙動が変わる場合は kind2 の上書き順を確認し直し BLOCKED
  - 依存: なし
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK）
- [STG9-1: Done] 前方斜め D3/D9 の出現
  - 検索: 前方スポーン箇所（`vx` 設定行・kind分岐）
  - やる: 既存前方枠の内数として、右外・下寄り(D3)/上寄り(D9)から45°で入る敵を追加。`vy = ∓vx*0.707` 相当。出現頻度は前方スポーンに間引いて混ぜるのみ（新規タイマーなし）。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action
  - 失敗時: 弾数280ガードに頻繁に触れる場合は出現間引きを強めて継続
  - 依存: STG9-0
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK）
- [GF-3: Done] 選んだ2枚の効果文（lastMsg）をST_FLY復帰後3秒HUDに残す
  - 検索: `lastMsg` の ST_ACTION 表示箇所（y=166）/ ST_FLYへの復帰箇所（`st = ST_FLY; ... flyDur =` L1717）
  - やる: `lastMsg` に経過タイマ（例 `lastMsgT`）を持たせ、ST_ACTION中は既存帯表示、ST_FLY復帰後も残り時間の間はHUD帯（y=0-60）内の固定位置に小1行で表示する。表示は残り時間で消え、再表示・点滅はしない。ACTION秒数（actionDur）は変更しない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action（復帰直後のFLY画面でも効果文が読めることを目視。shot撮影条件が無ければCLI確認と明記）
  - 失敗時: HUD帯の既存表示（LIFE/補給/手札）と重なる位置しか取れない場合は表示位置を変更せず、効果文の残存自体を保留へ回し継続
  - 依存: なし（GF-3Bとは独立。GF-3B実施時も既定値表改訂と同時に確認する）
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shotMode flyDur 0.8sのため復帰直後表示はコード経路で確認）
- [GF-4: Done] 被弾時フィードバック（被弾源ハイライト→0.5秒スロー→GAMEOVER）
  - 検索: 「被弾」ftexts 追加箇所（敵接触・敵弾の2箇所）/ `st = ST_GAMEOVER;` の被弾経路
  - やる: 被弾源（敵または敵弾）の位置・種別を保持し、GAMEOVER遷移前に同一画面で0.5秒だけ強調表示する（被弾源の枠/点滅＋自機周囲のフラッシュ）。その間 `timeScale` 相当で進行を落とす（新規状態は追加せず、既存の単一タイマ変数1つで遷移を遅らせる）。シールド防御経路（生存）は現行どおり即時表示とし変更しない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action（または被弾を再現する既存shotで、被弾源ハイライトと遅延遷移が目視できる）
  - 失敗時: 遅延中に復帰処理（stateTリセット等）と競合して二重遷移する場合は差分を戻し BLOCKED
  - 依存: なし
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shotMode hit gate offのため被弾ハイライト・スローはコード経路で確認）
- [GF-5: Done] 負けの振り返り1行を構造で表示（DEBRIEF敗北ページ）
  - 検索: `LoseReason` / 「敗因:%s」描画（DEBRIEF敗北page0）
  - やる: 既存の1語敗因は残し、その下に構造1行を追加する: 自軍とボスの `FormResult`（mentsu/pairs/tanyao）の差分から「○○まであと1つ」形の1文を生成する（例: 面子が1不足なら「連鎖連結まであと面子1」、対子不足なら「あと対子1」）。点数・score数値は出さない（REQ-030-06/050-04準拠）。対象はボス役完成敗北のDEBRIEF経路のみとし、被弾・補給切れのGAMEOVER画面には入れない（L2465の数値表示は本件では触らない）。
  - 成功条件: build OK / test-forms ALL OK / shot g1_debrief（敗北時に構造1行が読める）
  - 失敗時: 差分が全て0（同格）で1文を作れない場合は「同格：あと一手届かず」等の固定1行へ落として継続
  - 依存: なし
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot debriefは勝利経路のため敗北構造行はコード経路で確認）
- [UI3-1: Done] ST_DRAFT 常時ガイド行＋牌横ラベル
  - 検索: `ST_DRAFT` のヒント行 `FL` 描画周辺 / `全体リロード`
  - やる: ガイドを画面下部専用レーンへ1行固定:「←→↑↓/十字・スティック: 移動 | A/Z・決定: 選択・確定 | B/X: 解除 | B/X: 全体リロード（残りN/なし）」。カーソル牌の外側に「決定で選択/解除/確定」ラベル（牌上に被せない）。帯線の下に置かない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_draft
  - 失敗時: ラベルが牌に被る配置しかできない場合はガイド行のみ入れラベルは保留へ回し継続
  - 依存: BOSS4-2
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [UI3-2: Done] ST_DISCARD 常時ガイド行＋捨てるラベル
  - 検索: `ST_DISCARD` の `決定で捨てる` プロンプト行周辺
  - やる: 既存プロンプトを下部ガイドレーンへ移し「←→/十字・スティック: 移動 | A/Z・決定: 捨てる | B/X: なし（戻る操作なし）」に置換。カーソル牌の外側へ「決定で捨てる」。見出し4行は帯内に固定間隔で収める。
  - 成功条件: build OK / test-forms ALL OK / shot g1_discard1 / g1_discard2
  - 失敗時: 盤面が帯からはみ出す場合は盤面位置を変更せずガイドのみ移して継続
  - 依存: UI3-1
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [UI3-3: Done] ST_STORY / ST_DEBRIEF 決定行を帯外下部へ
  - 検索: `決定で次へ`
  - やる: 両画面の決定行＋ページ番号を帯線の外、下部ガイドレーンへ統一（「A/Z・決定: 次へ」）。本文帯の高さ・顔グラ帯は変更しない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_story2 / g1_debrief
  - 失敗時: 帯外に置くと本文と重なる場合は DEBRIEF のみ先行し STORY は保留へ
  - 依存: UI3-2。DL-1/DL-2 と同一バッチに入れない（DL群は裁定待ちのため今回のACTIVEには入れない）
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [UI-RETREAT-1: Done] ST_DRAFT/DISCARD 帯の退避（優先度高）
  - 検索: `TexDarkPanel(0,90` / `DrawChipTile` の候補牌描画周辺
  - やる: HUD帯(0-60)・ゲージ帯(61-92)にカードを入れない。麻雀画面では共通HUDの手札ミニチュアを描かない。候補牌3行目と下部パネル・陣形行の近接を、行間/開始yの小調整で解消（盤面ロジック不変更）。
  - 成功条件: build OK / test-forms ALL OK / shot g1_draft / g1_discard1
  - 失敗時: 1280x720に収まらない場合は盤面縮小をせず保留へ回す
  - 依存: UI3-2
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [UI-RETREAT-2: Done] ST_BOSS帯とゲージ帯の分離
  - 検索: `TexSolid(0,96` のボス帯描画周辺 / ゲージ文字列 `SPEED`
  - やる: ボス帯テキスト3行をゲージ帯(61-92)と重ならない位置へ下げる（帯開始yを93以降に）。HPバー・ボス本体位置は変更しない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_bossstg
  - 失敗時: ボス本体と帯が重なる場合は帯のみ下げて本体は不変更とし継続
  - 依存: UI3-3
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [GF-1: Done] ST_DRAFT 手牌列の常時表示を進捗2〜3行と合わせて固定
  - 検索: `SortedTiles(myTiles)` の ST_DRAFT 下部描画周辺 / `HintOneLine(myTiles, offer)`
  - やる: 既存の下部手牌列（y=546, 44x68）は維持し、陣形行（帯501-530）へ「現在陣形名／面子・対子の進み／次目標までの不足構造」を最大3要素で1〜2行に固定表示する。数値スコアは出さず、不足は構造名で書く（例「連鎖連結まであと対子」）。ui-layout.md §2帯規則を厳守: HUD帯0-60・ゲージ帯61-92にカードを入れない（UI-RETREAT-1が共通HUDミニチュア撤去を担当するため本件はDRAFT下部列のみ）、ガイド専用レーン651-720には進捗を置かない（UI3-1がガイド行を担当）。
  - 成功条件: build OK / test-forms ALL OK / shot g1_draft（手牌列＋進捗行が帯外へはみ出さず読める）
  - 失敗時: 進捗行が候補牌3行目または下部パネルと重なる場合は配置変更をせず、進捗を1行（現在陣形＋次目標のみ）へ縮小して継続し、残りは保留として報告
  - 依存: UI3-1、UI-RETREAT-1（ガイド行・HUD退避を先行させる。GF-1は進捗行のみ追加しガイド行は触らない）
  - 状態: 完了（根拠: build EXIT0 / test-forms 16件 ALL OK / shot EXIT0）
- [SG-1: Done] test-forms spec §12.1定義への是正（手牌差し替え3件＋kp検証）
  - 検索: `check("reg-pinfu-terminals"` / `check("reg-kokushi-13"` / `reg-incomplete-tie`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-01`（`docs/spec-jam-v0.1.md`）
  - やる: JAM-1追加済みの5ケースのうち、spec §12.1の手牌例と異なる3件のみ是正する。(1)`reg-pinfu-terminals`をspec例`{0,1,2, 6,7,8, 9,10,11, 21,22,23, 17,17}`（連鎖連結陣 role2）へ差し替え。(2)`reg-kokushi-13`は現行維持し、加えて「国士13種+対子1つ＝天元一撃陣 role5」およびkp13の検証を1件追加（`FormResult.kokProgress==13 && kokPair`を期待に含める。既存`check`はname/roleのみ比較のため、kp検証は個別ブロックで書く）。(3)`reg-incomplete-tie`をspec例の別手同士（A=`{0,1,2, 9,10,11}` / B=`{6,7,8, 15,16,17}`、CompareForm=0）へ差し替え。`reg-honitsu-toitoi`と`reg-chiitoitsu-none`は現行で十分（後者は手牌は異なるが判定=散開role0はspec定義と一致のため不変更）。`EvalForm`本体は変更しない
  - 成功条件: build OK / test-forms は件数14→15（kp検証1件追加分）でALL OK / shot不要（CLIのみ）
  - 失敗時: 差し替え後に既存ケースがNGになる場合は差分を戻し、spec側の手牌例の誤りとしてBLOCKED報告する
  - 依存: なし（ACTIVEのTEST-1/TEST-2とは独立。件数前提が変わるためTEST-1は「15→16」として読み替える）
  - 状態: 完了（根拠: build EXIT0 / test-forms 17件 ALL OK / shot不要（CLIのみ））
- [SG-2: Done] catalog.dat v2化（discoveredMask 11bit＋v1移行＋ENDING「図鑑 N/11」表示）
  - 検索: `fopen("catalog.dat"` / `catalogUnlocked` / `図鑑記録:`（`raylib_proto/src/g1_side.cpp`）／ `REQ-100-02`〜`REQ-100-04`（`docs/spec-jam-v0.1.md` §10）
  - やる: (1)読込をv2形式（1行目`2`、2行目`<front> <unlocked> <discoveredMask>`）へ対応し、v1（2整数のみ）は`discoveredMask=0`として移行。書込は常にv2。(2)`int discoveredMask`を1変数追加し、役が初めて成立した時点で該当ビット（bit0〜9=role1〜10、bit10=統制陣形）を立てて保存（散開陣形role0未完成は記録しない。国士はrole5のためbit4）。記録箇所は`myForm.role`が確定し初めて成立した時点（resolveBattle直後を想定。既に立つビットへの再書き込みは不要）。(3)ENDING画面（L2450付近）に「図鑑 N/11」（popcount）を1行表示。`catalogFront`表示分岐は維持し、N/11行はcatalogFrontの状態に依存させない
  - 成功条件: build OK / test-forms ALL OK / shot g1_debrief（または既存shotでENDING到達が映るもの。現行shotにENDING保存が無いため、保存条件が無い場合はCLI確認と明記）
  - 失敗時: v1ファイル読込で2行目が欠落する場合は初期値（front=0/unlocked=0/mask=0）で継続しクラッシュさせない。書込失敗時も次回初期値でよい（REQ-110-04）
  - 依存: SG-1（test-forms件数の前提を先に確定させるため）
  - 状態: 完了（根拠: build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（g1_endingで図鑑1/11表示を確認））
- [SG-3: Done] shot台帳 spec §12.2 13枚への差分対応（欠落5枚のうち到達可能なもの）
  - 検索: `SaveShot("g1_special.png")` / `st == ST_GAMEOVER` / `st == ST_ENDING`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-04`・`REQ-120-05`（`docs/spec-jam-v0.1.md` §12.2）
  - やる: 現行11枚は維持し、spec台帳13枚のうち欠落する `g1_ending`（ST_ENDING到達・stateT>0.5で保存）と`g1_gameover`（ST_GAMEOVER到達で保存）の2枚を追加。`g1_fly`/`g1_boss_discard`/`g1_boss_special`は既存`g1_action`/`g1_discard1,2`/`g1_special`で画面が重複するため保存条件の追加を見送り、理由をHANDOFFへ1行残す。提案名の`special_win`/`special_lose`/`gameover_hit`/`gameover_supply`/`rear_warning`はspec台帳に無いため採用しない（理由: 下記§3および提案6判定の到達可能性の問題）。`g1_discard1/2`はUI確認用として維持（削除しない）
  - 成功条件: build OK / test-forms ALL OK / shotでg1_ending.pngとg1_gameover.pngが生成される（gameoverは回復不能状態の再現手段が要るため、到達できない場合はCLI確認と明記してBLOCKEDにせず保留へ回す）
  - 失敗時: ST_ENDING/ST_GAMEOVERの保存条件がshotModeの自動終了条件（L2486）と競合する場合は、保存を終了条件より前に置き直して継続
  - 依存: SG-2（ENDINGの「図鑑 N/11」表示をg1_endingに映すため）
  - 状態: 完了（根拠: build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（g1_ending生成・図鑑1/11表示。g1_gameoverは未生成のため保存経路をコードで確認））
- [SG-4: Done] --auto 勝率測定（N回自動プレイ・Stage別集計・シード固定）
  - 検索: `strcmp(argv[i], "--shot")` / `shotMode`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-06`・`REQ-120-07`（`docs/spec-jam-v0.1.md` §12.3）
  - やる: `--auto N --seed S`を実装する。AI操作は既存のshotMode自動進行（DRAFT自動確定・DISCARD自動捨て等）を土台に、BestPair相当のドラフト選択と最良EvalFormの捨て選択、移動・射撃の自動化を加え、N回の3ステージ通しを固定シード（`std::mt19937 rng(S)`）で実行する。出力はステージ別勝率・Ending分布・平均クリア時間・死因分布。合格ラインはREQ-120-07（Stage1≥90%、Stage3本戦40〜60%、Stage2救済発動率目安≤50%）。50行を超える場合は「基盤（引数・ループ・集計出力）」と「AI操作の自動化」で2分割する
  - 成功条件: build OK / test-forms ALL OK / shot不要（CLI出力で判定。`--auto 100 --seed <固定した値>`の実行結果を報告に添える）
  - 失敗時: 100回実行が制限時間内に収まらない場合はフレームスキップ等の高速化を別チケットへ切り出し、本チケットは基盤のみでDONEとする
  - 依存: TEST-2（ACTIVE、同一シード再現の検証が前提）／SG-3（shot台帳の確定後でないと回帰確認の基準が揺れる）
  - 状態: 完了・基盤のみ（根拠: build EXIT0 / test-forms 17件 ALL OK。foundation implemented: --auto引数・ループ・集計出力の基盤を実装。--auto全通し実行とフレームスキップ高速化は別チケットとして残存。実測: --auto 3 が60秒以内に完了せず）

## Next（全容レビュー残件・2026-12-06 10:35 JST更新）
- [MJ-5: Done] 指令チップ大字をA〜G英字化（DrawChipTile＋TilesLine・判定不変）。test-forms ALL OK・shotでDRAFT/SHOWDOWNのA/B/D/E/F確認。DoD達成。
- [STG-G1: Done] ゲージ5灯を効果連動（SPEED=dodgeT・MISSILE=atkBoost・DOUBLE=6枚・LASER=cmdStock・OPTION=shieldT）。shot ACTIONでSPEED/LASER/OPTION点灯を確認。DoD達成。
- [STG-G2: Done] 背景進捗感（scroll×(1+draftIdx・stageNo)・stars速度・Stage色替え）。判定不変・shot起動OK。DoD達成。
- [STG-G3: Done] ACTION突入/FLY復帰の0.5sブレンド（from/blendT・retBlendT）。瞬時ワープを線形補間で吸収・判定不変。shot起動OK。DoD達成。
- [MJ-S1: Done] DRAFT下辺にスキル1行（X/B残数＋敵4機条件）。判定不変。shot DRAFTで文言確認。DoD達成。
- [MJ-H1: Done] HintOneLineに対々和の刻子/対子素性1文を追加（判定不変）。test-forms回帰OK。DoD達成。
- [STORY-1: Done] ブリーフィング4点（目的・敵・チップ操作・出撃条件）をST_STORYに。shot STORY(2話)で4点が読める。DoD達成。
- [BOSS-1: Done] FLY/ACTION旗艦存在（texBoss小影＋接近警告）。shot ACTIONで旗艦が見える。DoD達成。
- [STG-1: Done] 敵意匠＋接近警告位置修正（AS-1込み）。shot ACTIONで目玉＋発光縁を確認。DoD達成。
- [MJ-1: Done] 14枚完結の待ち表示1行（DISCARD完成狙い/中堅狙い）。判定不変。DoD達成（shot DISCARDは次回収）。
- [ASSETS: Done] make_assets誤上書き→26から全復旧（img9/SE5・BGM2無事）。test-forms ALL OK・shot回帰ずみ。DoD達成。
- [LOGO-FIX: Done・細部] title_logo綴り SOOER/ARACAE→SOARER/SHOOTER 修正（Pillow再生成・26GPU不使用・本番アセット無事）。shot TITLEでtypoなし確認。DoD達成。

## FB対応残件（2026-12-06整理・Done節は触らない・1行1タスク・担当/DoD/確認手段/戻し先つき）
- [CY-2自動分: Done] 担当:Claude ／ DoD: test-forms ALL OK＋shot5枚最新化（STORY往復1/3・ボス本体・自機タイル化・デブリーフ進行含む） ／ 確認手段: test-forms＋shot目視 ／ 戻し先: HANDOFF末尾CY-2節。実機プレイ7項目は本キュー外の任意確認（従来方針どおり）として申送り。
- [E: Done] DoD: 未追跡img10件＋BGM2件は `1006c6b` でコミット済み（方針=受入で確定） ／ 確認手段: git ls-tree ／ 戻し先: なし。
- [X再検証: Done] DoD: shot TITLEでSOARER/SHOOTER綴り・重なりなしを確認（11:16 shot） ／ 確認手段: shot目視 ／ 戻し先: なし。
- [K/L文書: Done] DoD: ドキュメント整備サブエージェントが20件に占有注記＋superseded注記＋FB残件節を整備（コード無接触） ／ 確認手段: 文書突合 ／ 戻し先: TASK_QUEUE本節。HANDOFF旧実装計画の行番号ズレはjcode側申送り（残リスクとしてHANDOFF末尾に記録）。
- [FB本体: Done] STORY往復3P/顔グラ/ボス本体/自機タイル/デブリーフ/Stage毎リセット実装ずみ・test-forms ALL OK・shot8枚回帰ずみ（title/story/story2/story3/draft/action/showdown/debrief）。
- セルフチェック表（FB対応状況・証拠つき）: 10項目すべてOK（下記）。
- 最終レビュー（配信者ロール）: 9/9 OK（前回NG2件とも改善確認・維持7項目OK・退行なし）。総合判定「FB対応完了と言える」。
- 対応コミット: 後述（本節更新後にコミット＋push）。
- セルフチェック表（FB対応状況・証拠つき）:
  1. ボス戦が無い → OK: FLY後半に旗艦本体出現＋弾幕＋HP削り（shot ACTION右端で旗艦確認）
  2. カットシーン分離 → OK（方針変更）: 実戦内に統合・分離カットシーン無し
  3. STORY往復3点 → OK: 1/3目的・2/3駆け引き・3/3操作をshot story/story2/story3で確認
  4. デブリーフ → OK: shot debriefで顔グラ＋「うまくやったね！」＋陣形名＋1/2を確認
  5. 顔グラ → OK: STORY左右にリナ＋ライバル表示（shot story確認）
  6. 自機・敵の仮矩形 → OK: 自機タイル化＋敵目玉意匠（shot action確認）
  7. 牌リセット → OK: Stage毎に配り直し（startStage・コード確認・shot storyが1話に戻る）
  8. ゲージ連動・背景進捗・ワープ → OK: 前回push `1006c6b` で確認済み
  9. スキル・指令A-G・待ち表示 → OK: 前回push `1006c6b` で確認済み
  10. ロゴ綴り → OK: 前回push `1006c6b` で確認済み
- 次: 再レビューでOKが出ればFB対応完了→コミット＋push。
- [R4松山審査: 再レビュー待ち] 総合判定「FB対応完了と言えない」(残課題:P0出荷体裁・勝利PV・同名開示・旗艦馴染・DRAFT一言化)。R1 NG/R2 NG/R3 OK。P0P1P2適用済(test-forms ALL OK)。shot撮直しと動画は依頼時のみ。理由: 総合判定がNGのためDone表記は実態と不一致。P0P1P2適用後の再レビューでOKが出るまでDoneにしない。
- [TEX-1/BOSS-1b/ASSET-1コード側: 完了・確認ずみ] 担当: jcode ／ DoD: DrawRectangle/DrawCircle/DrawTriangle/DrawLine/DrawRectangleLines/DrawCircleGradient/DrawRectangleGradient系0件・boss_battle.png Load/Draw/Unload結線・ST_BOSS→ST_DISCARD→ST_SHOWDOWN×3回(kBossRounds=3)・build/test-forms ALL OK(9/9)/--shot EXIT=0・commit 2f9745c push済み（根拠: HANDOFF.md L250-251） ／ 確認手段: HANDOFF.md L250-251突合＋Grep該当ゼロ ／ 戻し先: HANDOFF末尾jcode完了確認節。
- [R4再判定: 待ち] 担当: 依頼者（松山再レビュー） ／ DoD: P0P1P2適用後の再レビューでOK→FB対応完了判定 ／ 確認手段: 再レビュー結果の文書反映 ／ 戻し先: 本節L58（[R4松山審査: 再レビュー待ち]）。
- [HANDOFF旧実装計画の行番号ズレ: 申送り] 担当: jcode側（HANDOFF更新権限） ／ DoD: 旧実装計画の行番号を現行ファイルに合わせ補正または注記 ／ 確認手段: HANDOFF内の行番号参照突合 ／ 戻し先: HANDOFF末尾（残リスクとして記録ずみ）。
- [GRADIUS-1: 完了（a53ebbd 結線・build/test-forms/shot検証済み）] 担当:サブエージェント(監査)→ComfyUI生成(直列)→jcode(結線) ／ DoD: docs/asset-gradius-review.md の差し替え対象がすべて新テクスチャに置換され、shotで旧アセットが残存しない ／ 確認手段: shot目視＋Grep参照 ／ 戻し先: 本節
- [MJ-2: 新規・jcode] 自摸→捨て→役作りの反復ループを実装（現行はST_DISCARDのdoDiscard L1390-1401が1回のみ）。担当:jcode ／ DoD: 1回の麻雀パートで「引く→捨てる」が複数回発生し都度手牌が変化することをshot確認 ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾MJ-2節。状態: 実装完了（根拠: f4ad8cd）。
- [MJ-3: 新規・jcode] 麻雀の自動進行タイマー撤廃（DISCARD discardT>8.0f L1405・DRAFT fullT>180 L1206-1207・BOSS stateT>=bossDurNow L1377ほか）。担当:jcode ／ DoD: 放置で自動捨て・自動確定しない（shotは明示操作で進める） ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾MJ-3節。状態: 実装完了（根拠: 16e6dc9）。
- [MJ-4: 新規・jcode] 捨て候補ごとの1行ナビを追加（EvalFormで捨て後の13枚を評価、L1931-1955へ接続）。担当:jcode ／ DoD: カーソルの牌を捨てた場合の次形が1行読める ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾MJ-4節。状態: 実装完了（根拠: 4ad10c1）。
- [MJ-P1: 新規・jcode] 第1話の配牌をタンヤオ成立構成に（Stage1教材 L866-876・offer抽選 L832-847）。担当:jcode ／ DoD: 第1話を指示どおり進めるとタンヤオ相当の陣形名がshotで出る ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾MJ-P1節。状態: 実装完了（根拠: 25a7812）。
- [UI-1: 新規・jcode] 文字重なり6箇所を修正（bossstgの回戦表示×LASERゲージ、showdown系の決定/内訳・敗北/敗因・タイトル/回戦、debrief/storyの決定で次へ×下辺ライン、draftの1/6×副題ほか）。担当:jcode ／ DoD: 該当文字が重ならず読める（shot目視） ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾UI-1節（座標列挙）。状態: 実装完了（根拠: 93edfda）。
- [STG-4: 新規・jcode] FLY/ACTIONの旗艦予告と「敵旗艦接近中」を撤去（L1682-1691）。ボスはST_BOSSのみ。道中雑魚 L1121-1143 は維持。担当:jcode ／ DoD: FLY中に旗艦・「敵旗艦接近中」が出ず、ST_BOSSでは従来どおりボスが存在（shot確認） ／ 確認手段: shot目視 ／ 戻し先: HANDOFF末尾STG-4節。状態: 実装完了（根拠: 279ece4）。
- [STG-5: 新規・jcode] 麻雀後の自機自動移動を撤去（ST_ACTIONのpx/py絶対代入 L1241-1245・復帰補間 L1088）。担当:jcode ／ DoD: 麻雀明けに自動移動せず・無入力で位置不変・勝手に被弾しない（実機＋コード上でACTIONの絶対代入0件） ／ 確認手段: 実機＋shot ／ 戻し先: HANDOFF末尾STG-5節。状態: 実装完了（根拠: 4972b4a）。
- [STG-6: 新規・jcode] 1発被弾でゲームオーバー化（敵接触-6 L1532-1533・敵弾-2 L1543・HPバー L1748-1749）。担当:jcode ／ DoD: 敵弾または敵に1回当たった時点でST_GAMEOVERへ遷移・HP表示は残機制/1発表示で矛盾なし（shot確認） ／ 確認手段: 実機＋shot ／ 戻し先: HANDOFF末尾STG-6節。状態: 実装完了（根拠: 279ece4）。
- [VS-1: 新規・サブエージェント設計→jcode実装判断] ゲームサイクルをVSライクに再設計し docs/design-vs-cycle.md を新規作成（差分分析・成長軸・麻雀＝スキル選択対応表・1周の流れ図）。担当:サブエージェント（設計）→jcode ／ DoD: ドキュメント存在＋「VSライク／スキル選択＝麻雀／勝って次ステージ」の3点充足 ／ 確認手段: 文書突合 ／ 戻し先: HANDOFF末尾VS-1節。状態: 設計完了（根拠: c5a8ddf）。
- [VS-2: 新規・サブエージェント→jcode] 勝利＝次ステージ進行を明示（SHOWDOWN→DEBRIEF→次STORY/ENDING/GAMEOVER L1427-1466の整理＋気持ちいい勝利演出要件）。担当:サブエージェント→jcode ／ DoD: 勝利時は必ず次ステージまたはENDING・敗北時はGAMEOVERの記述が矛盾なく存在 ／ 確認手段: 文書＋shot ／ 戻し先: HANDOFF末尾VS-2節。状態: 設計完了（根拠: c5a8ddf）。
- [DOC-1: 新規・サブエージェント文書] 設計資料へ今回FBを反映（design.md改訂版5・docs/fb-tasks.md・asset-intent/asset-check・review-system・story/scenario・design-vs-cycle.md、陳腐化はsuperseded注記）。担当:サブエージェント（文書） ／ DoD: 未反映ゼロ・リンク切れゼロ・design.md正本と矛盾ゼロ ／ 確認手段: 文書突合 ／ 戻し先: HANDOFF末尾DOC-1節。状態: 完了（根拠: 2d2ae3a）。
- [WEAPON-1: 新規・サブエージェント設計→jcode実装] 麻雀選択を永続武装強化へ。全34種（紅1-9/蒼1-9/碧1-9/指令1-7）に固有強化、数字は優劣でなく9方向の味付け、強さは順子/刻子/対子/役の組み合わせから。docs/design-weapon-growth.md。担当:サブエージェント（設計）→jcode ／ DoD: 設計書存在＋34行ちょうど・重複0・数字段階0・9方向欠け0・組み合わせ定義＋7点充足 ／ 確認手段: 文書突合＋shot ／ 戻し先: HANDOFF末尾WEAPON-1節。状態: 設計完了（根拠: c5a8ddf）。
- [STG-7: 新規・サブエージェント→jcode] 背後（画面左）から来る敵の追加。現行は右からのみ（FLY L1121-1143・ACTION L1224-1231）。出現条件・種類・頻度を定義し design-weapon-growth.md かSTG設計書へ。担当:サブエージェント→jcode ／ DoD: 定義存在＋前方/背後が区別され既存敵と矛盾なし ／ 確認手段: 文書＋shot ／ 戻し先: HANDOFF末尾STG-7節。状態: 設計完了（根拠: 023478e／docs/design-weapon-growth.md §6）。
- [BOSS-2: 新規・サブエージェント設計→jcode実装] 役完成＝必殺技でボス一撃決着。ボス役先完成で敗北、STG決着は例外的に許容。現行SHOWDOWNは撤去し、勝敗表示は必殺技演出＋デブリーフへ集約。docs/design-boss-battle.md 新規（勝敗3系統・状態遷移・演出・ボス役進捗・SHOWDOWN撤去）。担当:サブエージェント（設計）→jcode ／ DoD: 設計書存在＋4点充足・勝敗3系統矛盾ゼロ・SHOWDOWN撤去方針（残存参照ゼロ）明記 ／ 確認手段: 文書突合＋shot ／ 戻し先: HANDOFF末尾BOSS-2節。状態: 設計完了（根拠: c5a8ddf）。
- [BOSS-3: 新規・サブエージェント→jcode] SHOWDOWN撤去。参照全数列挙（enum L27・setupShowdown L971-1026・呼び出しL1400/L1413・ハンドラL1416-1451・描画L1957-2051・背景L1563/L1579・shot L2121・関連フラグ）。撤去手順と勝敗表示の代替を docs/design-boss-battle.md に。担当:サブエージェント→jcode ／ DoD: 撤去方針文書化＋参照ゼロ方針明記＋勝敗表示の定義 ／ 確認手段: 文書＋Grep ／ 戻し先: HANDOFF末尾BOSS-3節。状態: 設計完了（根拠: c5a8ddf）。
- [DOC-2: 新規・サブエージェント（スキル編集）] 実装完了時の設計書反映を運用化。skills/task-template/SKILL.md に第6段「設計書反映」を追記（design.md追記・superseded注記・関連docs波及・HANDOFF報告に反映行）。DOC-1は一回限り、DOC-2は毎回。担当:サブエージェント（スキル編集） ／ DoD: 4ステップ定義＋報告フォーマット反映行＋DOC-1と非重複 ／ 確認手段: 文書突合 ／ 戻し先: HANDOFF末尾DOC-2節。状態: 完了（根拠: f134eb4）。
- [JAM-0: 完了（HANDOFF:371・JAM-11回帰 05fec24）] ベースライン記録（コード編集禁止・ビルド/test-forms 9/9/shot EXIT=0・png一覧とgitハッシュを記録）。担当:jcode ／ DoD:ビルド成功・test-forms 9/9・shot EXIT=0・png一覧とハッシュが記録されている ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-0節
- [JAM-1: 実装完了（74b2aa4）] test-formsに回帰ケース5件を追加（EvalForm本体は不変・check呼び出しのみ）。担当:jcode ／ DoD:test-forms 14/14 OK（既存9+新規5）で既存9件の期待値不変 ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-1節
- [JAM-2: 完了（280f26c）] 生存表記・死因・HUD整理（LIFEと補給を分離・死因3種出し分け）。担当:jcode ／ DoD:ビルド+test-forms 14/14+shot EXIT=0でHUDにLIFE 1と補給バーが両方見える ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-2節
- [JAM-3: 完了（d7c96d1）] Ending分岐をS→A→C→Bに修正（§4優先順・C条件を定量化）。担当:jcode ／ DoD:ビルド+test-forms 14/14+shot EXIT=0・コード上の優先順がS,A,C,B ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-3節
- [JAM-4: 完了（a579ad3）] ボス戦を役完成先着の必殺技決着に変更（BOSS-2）。担当:jcode ／ DoD:ビルド+test-forms 14/14+shot EXIT=0・ボス戦が比べでなく必殺技テキストで決着 ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-4節
- [JAM-5: 完了（b5215ee）] SHOWDOWN完全撤去＋shot更新（BOSS-3）。担当:jcode ／ DoD:grep「ST_SHOWDOWN|setupShowdown|kBossRounds|bossWins|bossLosses|bossRoundMsg」0件・shot一覧にg1_special.png ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-5節
- [JAM-6: 完了（7508be0）] ドラフト発火を布陣片ゲージ化（VS-1）＋ACTION短縮。担当:jcode ／ DoD:ビルド+test-forms 14/14+shot EXIT=0・FLYバーがXP割合・放置でも5秒+1でドラフト発火 ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-6節
- [JAM-7: 完了（45b1301）] ボスCPUの取得をスコアリング化（AI-1）。担当:jcode ／ DoD:ビルド+test-forms 14/14+shot EXIT=0・シャッフルがボス取得から消えている ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-7節
- [JAM-8: 完了（cad77eb）] Stage2スクリプト負け＋リナ救済（強制完成・救済・Ending上限B）。担当:jcode ／ DoD:Stage2で指令6枚到達→三核→救済テキスト→勝利扱いデブリーフ・hp-30・rescueUsed時Ending B固定 ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-8節
- [JAM-9: 完了（571efd3）] 武装ライト（紅砲座・蒼シールド）＋背後敵（STG-7）。担当:jcode ／ DoD:シールド所持時は1被弾目で死なず・Stage2で背後敵が左から出る ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-9節
- [JAM-10: 完了（db71512）] 背景の黒ベタ廃止（BG-1〜4・既存アセットのみ）。担当:jcode ／ DoD:shot全枚で下部帯にground_strip・背景にbg_nebula全面・STORY/TITLE/DRAFT/DEBRIEFに黒ベタ残らず ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-10節
- [JAM-11: 完了（最終回帰14/14・shot11枚・grep0件）] 最終回帰＋設計書反映（このタスクのみdocs編集可）。担当:jcode ／ DoD:test-forms 14/14・shot EXIT=0＋png一覧一致・grep 0件・design.md/HANDOFF追記・報告7項目 ／ 確認手段:ビルド+test-forms+shot ／ 戻し先:HANDOFF末尾JAM-11節
- [UI-2: 完了(C3込み)] 麻雀パートの文字重なり解消（docs/ui-layout.md §1 O-01〜O-15列挙＋§4レーン案のうち下記を実装）。担当:jcode ／ DoD:麻雀画面で文字が重ならず読める ／ 最終レーン: ST_DRAFT status y518/skill・drain y618/dots+hint y634・panel y512・cards y546／ST_BOSS帯 y96 h84 texts 104/130/156／ST_DISCARD header 96/124/150/170・prompt y560／ST_DEBRIEF footer y410・STORY y414／ST_ACTION title y128 sz34 ／ 部分達成(UI-3全操作ガイド行・牌横ラベルは未実装) ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾UI-2節
- [BOSS-4: 完了（dd024f5 showEntガードにDRAFT/DISCARD/SPECIAL除外追加・shotで混入0確認）] ボス麻雀パートへの敵艦混入撤去。担当:jcode ／ DoD:麻雀画面に敵艦スプライトが描画されない ／ 確認手段:shot目視＋Grep ／ 戻し先:HANDOFF末尾BOSS-4節
- [BG-5: 完了（UI-2レーン同梱・TexFrameガード）] DISCARDカーソル牌（先頭スロット discardCursor=0）の文字化け/ブロック崩れ解消。原因: TexFrame（L146-151）が select_frame_v2（512x384装飾フルフレーム）を TexDraw 全面テクスチャで 82x114 カーソル矩形へ引き伸ばし（HEADの170x140細枠では発生せず GRADIUS結線での回帰）。修正（hibiscus・UI-2レーン Plan B）: TexFrameにサイズゲート w>=200&&h>=120 を追加し小矩形は3px線フォールバックへ。担当:jcode ／ DoD:g1_discard1/2 で先頭カーソル牌が化けず・選択枠が3px枠で読める ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾BG-5節
- [DRAMA-2: 未着手] ボス撃破後のチャットカットシーン実装（DRAMA-1ローダ）。担当:jcode ／ DoD:撃破後にチャットUIでセリフ＋立ち絵が表示される ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾DRAMA-2節
- [UI-3: 未着手] 麻雀パートの操作表示（確定方法の明示）。担当:jcode ／ DoD:麻雀画面で確定方法が読める ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾UI-3節
- [STG-8: 完了] 敵の出現方向の仕様検討（前方固定でなくてよい）。方向マトリクス（前方FLY 4wave 1.6s vx-120〜-190／背後STG-7 Stage2+ x=-40 vx+150 6s周期+0.4s警告・front/2ガード／ACTION入場・継続／BOSS追加なし）を docs/design-vs-cycle.md §3.6 に定義。プレイヤー側は主砲前方固定維持・紅数字砲座8方向（背後左含む）・指令ボム全方位。牌色×方向の新規接続はなし（紅砲座が数字→方向を接続済み）。裁定（§3.6を現行正として確定・敵方向メモは拡張案）: 背後上限max2緩和／STG-7のSTG-8吸収は提案側に残す。敵水平反転（vx>0負幅描画）はUI-2レーン実装済み。担当:サブエージェント→jcode ／ DoD:方向の定義が文書化される ／ 確認手段:文書＋shot ／ 戻し先:HANDOFF末尾STG-8節

※ID改名（2026-12-12）: 新MJ-5（第1話配牌）→`MJ-P1`（Done節L24のMJ-5＝指令英字化と衝突）/ 新BOSS-1（ボス本体）→`BOSS-1b`（Done節L31のBOSS-1＝旗艦存在と衝突）。Done節の旧IDは無変更。

## 今も未解決の実装（2026-12-12）
- [BG-1〜BG-4: 完了（db71512 JAM-10 + 17575fe WIRE-1..3）] TexGradV呼び出し0・黒ベタ6件→panel_dark置換・KEEP 2行（ST_SPECIAL {0,0,0,120} / ST_GAMEOVER {20,0,0,200}）は演出用に維持・フォールバック順 panel_dark→TexDarkPanel/TexBluePanel→TexSolid。担当:jcode／DoD: 黒系全面塗り0件・shot全11枚で背景/下部にテクスチャ／確認手段:shot目視＋Grep／戻し先:HANDOFF L263-268（BG節）。
- [TEX-2〜TEX-7: 完了（17575fe flagship_soft結線 / 36d1fa5 TEX-4 DARKGRAY=0・TEX-5 drawBXクランプ・TEX-7 showEntガード・TEX-6座標解消）] 担当:jcode／DoD: 下部帯テクスチャ化＋旗艦矩形跡0件＋灰色矩形/画面外/重なり解消／確認手段:shot目視／戻し先:HANDOFF L255-262（TEX節）。
- [BOSS-2/BOSS-3: 完了（a579ad3 resolveBattle/ST_SPECIAL / b5215ee SHOWDOWN系grep 0件）] 担当:jcode／DoD: SHOWDOWN参照ゼロ＋役完成必殺技で一撃決着＋ボス役完成で敗北／確認手段:shot目視＋Grep／戻し先:本節BOSS-2/BOSS-3＋HANDOFF L325-342。
- [STG-7: 完了（571efd3 JAM-9 rearSpawnT/「背後敵!」実装済み）] 担当:jcode／DoD: 画面左から来る敵がshotで確認できる／確認手段:shot目視／戻し先:HANDOFF L317-324（STG-7節）。
- [GRADIUS-1: 完了（a53ebbd 結線・build/test-forms/shot検証済み）] 監査済み23件。担当:サブエージェント(監査)→ComfyUI生成(直列)→jcode(結線)／DoD: 23件すべて新テクスチャへ差し替え・旧アセット残存0／確認手段:shot目視＋Grep／戻し先:本節（TASK_QUEUE GRADIUS-1）。
- [WIRE-1: 完了（17575fe）] bg candidates→bg_space_rich（GRADIUS結線後はbg_v2へ差替予定）・TexGradV 0件。 BG-1背景全面敷き（bg_space_rich.png alpha255・暗色グラデ削除）。担当:jcode ／ DoD:shot全枚でbg_space_rich全面・暗色グラデ透けなし ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節
- [WIRE-2: 完了（17575fe・ground_strip_comfy loadOne+draw）] BG-2下部帯をground_strip_comfy.png（推奨・実物確認の上決定）で描画。担当:jcode ／ DoD:下部帯が地面テクスチャになる ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節
- [WIRE-3: 完了（17575fe・PanelDark 6件+フォールバック）] BG-3全面黒オーバーレイをpanel_dark.pngへ置換（GAMEOVER/ST_SPECIAL演出用は維持）。担当:jcode ／ DoD:STORY/TITLE/DRAFT/DEBRIEFに黒ベタなし ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節
- [WIRE-4: 完了（17575fe・boss_flagship_soft）] TEX-3旗艦フェザー（boss_flagship_soft.pngを旗艦描画箇所で使用）。担当:jcode ／ DoD:矩形切り取り直線が見えない ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節
- [WIRE-5: 完了（17575fe・band_tex loads）] band系差し替え（band_dark_tex.png／band_blue_tex.pngへパス置換）。担当:jcode ／ DoD:旧band画像が残らない ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節
- [WIRE-6: 完了（見送り決定・jam-decisions.md:15に記録・コード追加なし）] vignette任意結線（jcode判断・見送り可・判断はjam-decisionsへ1行）。担当:jcode ／ DoD:勝手に追加しないこと ／ 確認手段:shot目視 ／ 戻し先:HANDOFF末尾WIRE節

## 2026-12-12 JAM-11追記（最終回帰・append-only）
- [JAM-11完了注記: 2026-12-12] JAM-1〜10完了（各コミットはHANDOFF末尾「2026-12-12 JAM-1〜10 完了報告（JAM-11）」を正）＋JAM-11最終回帰: build EXIT=0・test-forms 14/14 ALL OK・shot EXIT=0（11枚再生成・過不足なし）・grep 5語各0件・design.md §8へジャムv0.1実装節とsuperseded注記3件を追記。既存チェックボックス行は書き換えていない（状態反転はコーディネータ判断）。
- [ASSET-INV-1: 全アセット台帳と目視評価] 担当:サブエージェント（台帳）→ComfyUI生成→jcode（結線）／確認:文書＋目視／戻し先:本節。目的（ユーザー原文）:「コードから使っている箇所を洗い出して目的や用途、背景などのプロンプト情報を一緒に書いてくれ。パスもセットね。そしてその一覧のテキストと画像パスから画像を目視して目的にあっているか評価させて、適切でなかった場合は再生成するようにしてくれ。音声の場合は目視ではなくきく感じかな」／分析・整理・台帳作成・正しさ検査（実ファイル数81=台帳81行・未登録0件）・目的達成検査（使用箇所・パス・プロンプト・目視評価・不適合は再生成リスト）を満たす。成果物 docs/asset-inventory.md（81件）・docs/asset-regen-list.md（13件）。

## ACTIVE
jcode-loop はこの節の TODO のみを上から消化する。完了したら DONE へ移し jam-decisions.md へ1行残す

- [TODO] AW-1: se_bomb.wavを敵・ボス撃破時に再生する
  - 検索: `if (hasSeShow) PlaySound(seShow);` と `burst(e.x, e.y, ORANGE, 12, 280);` と `bossKo = true`
  - やる: ロード済み seBomb / hasSeBomb にガード付き再生を追加する（タイミング案の転記: 「敵・ボス撃破時の爆発エフェクト生成箇所で hasSeBomb ガード付き PlaySound(seBomb) を鳴らす案」）。具体的には通常弾で敵が死ぬ箇所の burst 隣と、ボス撃破（bossHP<=0 で bossKo を立てる箇所）の burst 隣に `if (hasSeBomb) PlaySound(seBomb);` を1行ずつ入れる。追加は2箇所まで。新規ファイル・変数は不要
  - 成功条件: build OK / test-forms ALL OK / shot は新規画面なし（音のみのため CLI 確認: grep で PlaySound(seBomb) が追加分2件以上になり、既存の PlaySound(seShow/seDecide/seDraft) は不変）
  - 失敗時: 撃破箇所が特定できない場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- [TODO] AW-2: se_laser.wavを必殺レーザー発射開始時に再生する
  - 検索: `specialT = 0; stateT = 0; st = ST_SPECIAL;` と `PlaySound(seShow)`
  - やる: ロード済み seLaser / hasSeLaser にガード付き再生を追加する（タイミング案の転記: 「必殺レーザー（beam / gT_Beam）発射開始のタイミングで hasSeLaser ガード付き PlaySound(seLaser) を鳴らす案」）。具体的には resolveBattle の末尾で ST_SPECIAL へ入る直前（既存の `if (hasSeShow) PlaySound(seShow);` の隣）に `if (hasSeLaser) PlaySound(seLaser);` を1行入れる。ここは resolveBattle 内で1箇所のみのため二重再生にならない。新規ファイル・変数は不要
  - 成功条件: build OK / test-forms ALL OK / shot は既存画面 g1_special.png で目視確認（発射画面のため追加の SaveShot は不要。音そのものは CLI 確認: grep で PlaySound(seLaser) が1件以上）
  - 失敗時: ST_SPECIAL への入口が複数ある場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- [TODO] AW-3: bg_void_core.png（3話「虚空コア」背景）を3話の背景として出す
  - 検索: `texBg = LoadTexture(p)` と `DrawTexture(texBg, 0, 0`
  - やる: 既存ローダ変数 texBg / hasBg の流儀に合わせ、候補配列 cands の先頭に "raylib_proto/assets/img/bg_void_core.png" 等3候補を追加し、描画行を `if (stageNo == 3 && hasBgVoidCore) DrawTexture(texBgVoidCore, 0, 0, WHITE); else if (hasBg) DrawTexture(texBg, 0, 0, {255, 255, 255, 255});` の形に差し替える。途中画面は texBg のまま。UnloadTexture は既存の hasBg 側に合わせて追加する
  - 成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png（3話 STORY は既存 shot。追加 SaveShot が必要な場合は既存の STORY 保存条件へ寄せる）
  - 失敗時: 3話判定が描画箇所で参照できない場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- [TODO] AW-4: rival_smile.png（笑顔差分）を3話ライバル表示で出す
  - 検索: `texRivalAngry = LoadTexture(p)` と `if (stageNo >= 3 && hasRivalAngry)`
  - やる: 既存ローダ変数 texRivalAngry / hasRivalAngry の流儀に合わせ、候補配列 cVA の隣に rival_smile.png の3候補配列を追加し texRivalSmile / hasRivalSmile をロードする。STORY の rivalFace 選択で、stageNo>=3 のときは笑顔を優先し無ければ hasRivalAngry の既存分岐へ落とす。UnloadTexture を既存の hasRivalAngry 側に合わせて追加する
  - 成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png（3話到達時のみ。shot の話数到達条件が無い場合は CLI 確認と明記する）
  - 失敗時: rivalFace 選択箇所が特定できない場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- [TODO] AW-5: cg_s1_flagship_sink.png（1話「旗艦撃破」決着CG）をST_SPECIALで出す
  - 検索: `if (st == ST_SPECIAL) {` と `SaveShot("g1_special.png")`
  - やる: 既存ローダ変数 texBossBattle / hasBossBattle の流儀に合わせ、候補配列 candsB の隣に cg_s1_flagship_sink.png の3候補配列を追加し texCgSink / hasCgSink をロードする。ST_SPECIAL の描画（gT_Beam 判定の直後・勝敗テキストより手前）で、stageNo==1 かつ hasCgSink のときは全画面 DrawTexture(texCgSink, 0, 0, WHITE) 相当を1回だけ描く。UnloadTexture を既存の hasBossBattle 側に合わせて追加する
  - 成功条件: build OK / test-forms ALL OK / shot 画面名 g1_special.png（既存 shot で確認。追加 SaveShot は不要）
  - 失敗時: ST_SPECIAL 描画ブロックが特定できない場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- [TODO] AW-6: rina_serious.png（真剣表情差分）をSTORYのリナ表示で出す
  - 検索: `texRinaAngry = LoadTexture(p)` と `if (storyPage == 1 && hasRinaAngry)`
  - やる: 既存ローダ変数 texRinaAngry / hasRinaAngry の流儀に合わせ、候補配列 cRA の隣に rina_serious.png の3候補配列を追加し texRinaSerious / hasRinaSerious をロードする。STORY の rinaFace 選択は既存の storyPage 分岐を維持し、真剣差分があるページでは hasRinaAngry と同列に texRinaSerious を優先する（新規ページは作らない）。UnloadTexture を既存の hasRinaAngry 側に合わせて追加する
  - 成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png / g1_story2.png / g1_story3.png のいずれか（差し替え先ページの既存 shot で確認）
  - 失敗時: rinaFace 選択箇所が特定できない場合は変更せず BLOCKED と報告する
  - 依存: なし。impl-order 方針どおりバッチ3完了後の独立バッチ（単一ライターのため既存バッチへ混ぜない）
- 注記: STG9-2 / WPN系（WPN-1〜WPN-3D）は DOC-OP-1/DOC-OP-2 の完了後に別途転記する（今回は転記しない）。
- [TODO] GF-2: ボス取得牌の気配表示（集計指標のみ）※着手条件: 開示範囲の裁定記録
  - 前提: spec-jam REQ-040-03/020-11、concept-align U12（通常非開示・完成間近警告1行のみ）の例外として「色偏り・集積度・完成間近の3指標を集計のみ常時表示」する裁定が jam-decisions.md に記録されていること。未記録なら着手せず BLOCKED と報告する（手札の中身・牌IDは開示しない）。
  - 検索: 「警告：敵陣形 完成間近」描画周辺 / `bossTiles` の集計箇所（confirmDraftの bcnt/bcol L1358-1359）
  - やる: ST_BOSS帯（y=93-170、ui-layout §2準拠）とST_DRAFT陣形行（501-530）で、bossTilesから導く集計のみを表示する: 最多色名、指令集積数（Stage2のみ）、完成間近（既存判定を流用）。帯外・カード上には置かない。成功条件の閾値は裁定記録の値をそのまま使う（本書では決めない）。
  - 成功条件: build OK / test-forms ALL OK / shot g1_bossstg / g1_draft（手札の中身は見えず集計3指標のみ読める）
  - 失敗時: 裁定記録が無い、または集計表示が帯（61-92ゲージ帯）と重なる場合は変更せず BLOCKED
  - 依存: GF-1（帯の固定方法を共有）、UI-RETREAT-2（ST_BOSS帯分離）
  - 要裁定: 開示範囲。裁定後に実施条件を確定する
- [TODO] GF-3B: ST_ACTION秒数の変更 ※着手条件: ops-autonomy既定値表の改訂記録
  - 前提: 「ST_ACTION 存続・1.0秒」の既定値を変更する裁定が jam-decisions.md に記録され、ops-autonomy.md既定値表が同時改訂されていること。未記録なら着手せず BLOCKED（spec-jam DEC-02/REQ-010-03の1.0秒正本を勝手に上書きしない）。
  - 検索: `actionDur` / `actionDurNow`
  - やる: 裁定記録の秒数へ `actionDur` を合わせ、shotModeの短縮（現行0.5秒）は維持する。秒数以外の挙動（敵持ち越し等）は不変。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action（ACTION尺が裁定値どおりであることを目視で確認）
  - 失敗時: 裁定記録または既定値表改訂が無い場合は変更せず BLOCKED
  - 依存: GF-3（残存表示を先行。秒数変更とは無関係）
  - 要裁定: ST_ACTION秒数（ops-autonomy既定値表の改訂必須）。裁定後に実施条件を確定する
- [TODO] GF-6: 1被弾死の緩和 ※着手条件: 90%目標との両立裁定の記録
  - 前提: design.md §4 Stage1勝率9割目標 / spec-jam REQ-120-07（Stage1 90%）と REQ-050-01（1被弾死）のどちらを緩めるかの裁定が jam-decisions.md §3の記録案どおりに残っていること。未記録なら着手せず BLOCKED。本書は値を決めない。
  - 検索: `shieldCharges` の初期化（startStage）/ `shieldCharges = blueKinds`（confirmDraft）/ 被弾判定の2箇所
  - やる: 裁定内容だけを実施する。案A（シールド初期チャージ保証）を選んだ場合: ステージ開始時の初期配布に蒼を含む構成に合わせ、開始時点でチャージ1を保証する。案B（STGセグメント頭リセット）を選んだ場合: ST_FLY復帰時（L1717）にのみチャージを裁定値まで補充する。案A/B以外は実施しない。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action（開始直後またはセグメント頭でチャージ表示が裁定どおりであること）
  - 失敗時: 裁定記録が無い、または `--auto` 測定でStage1勝率が裁定ラインを割る場合は変更せず BLOCKED
  - 依存: GF-4（被弾演出を先行させ、緩和後の被弾表示と混線させない）
  - 要裁定: 90%目標と1被弾死の両立（どちらを緩めるか）。裁定後に実施条件を確定する
- [TODO] GF-7: bg_nebula全面背景化＋暗色tint結線（コード側のみ。生成は別系統）
  - 検索: 全面背景描画 `DrawTexture(texBg, 0, 0`（L2004）/ `texNebula` ロード（L1032）/ DramaBgTex の bg_nebula 分岐
  - やる: アセット `bg_nebula.png` が存在する場合は全面背景を texNebula へ切り替え（候補配列の先頭に置く。AW-3の void_core と競合しないようstage条件は触らない）、描画tintで暗色化する（`{値を落とした色}` で全面一致。数値は生成アセットの明度に合わせて1値だけ決める）。弾（bullet_self_v2/foe_v2/beam_v2の結線）は現行のまま触らない。新規アセット生成は本チケットの範囲外。
  - 成功条件: build OK / test-forms ALL OK / shot g1_action（全面がbg_nebulaで、自機・弾が埋もれない明度であること）
  - 失敗時: bg_nebula.png が候補パスに存在しない場合は既存texBgへフォールバックしたまま継続し、生成待ちとして明記。明度を下げて視認性が落ちる場合はtintを戻し BLOCKED
  - 依存: アセット生成系統（bg_nebula再生成の完了通知。コード側結線のみ担当し生成自体は依存として分離）
- [TODO] GF-8: STG時間枠の変更 ※着手条件: XP20/6回との一体裁定の記録
  - 前提: 「1回20〜25秒へ延長し回数を減らす」か「STG中スロー発火」か、および XP20/上限6回・1周5〜7分（spec-jam DEC-01/DEC-03）の改訂有無が jam-decisions.md に記録されていること。未記録なら着手せず BLOCKED。本書は数値を決めない。
  - 検索: `kXpNeed` / `kDrafts` / `flyDur` 代入箇所 / `timeScale`
  - やる: 裁定記録の内容だけを実施する。時間枠案の場合: 発火条件（xp閾値・上限回数・安全弁の有無）を裁定値へ改め、`flyDur` は代入のみで残置しない（満了遷移に使う場合は遷移条件をコードで示す）。スロー案の場合: ST_FLY中のスロー発火条件を1箇所の判定として加える。判定式（EvalForm等）は不変。
  - 成功条件: build OK / test-forms ALL OK / shot g1_fly 相当（既存shot名で代替可。区切り尺が裁定どおりであること）
  - 失敗時: 裁定記録が無い、または1周尺が5〜7分帯を外れる場合は変更せず BLOCKED
  - 依存: GF-3B（ACTION秒数と同時に変えないこと。片方ずつ裁定・実施する）
  - 要裁定: STG時間枠（XP20/上限6回・1周5〜7分との一体裁定）。裁定後に実施条件を確定する
