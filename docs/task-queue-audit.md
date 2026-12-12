# TASK_QUEUE監査（FB残件・未解決リスト照合）

- 監査日: 2026-12-13 / 読み取り専用照合（TASK_QUEUE.md全116行、docs/jam-decisions.md、docs/spec-jam-v0.1.md §12 L386-442、raylib_proto/src/g1_side.cpp 2136行）
- 対象範囲: `## FB対応残件` L37-57〜98（`- `行49件）＋`## 今も未解決の実装` L100-111（11件）＝**60件**。見出し`- [ID]`単位（ID無し箇条書きも1行=1件として列挙）
- 範囲外（数えない）: 消化ルール3件・Done節7件（L15-21、既に完了宣言）・Next節12件（全件Done宣言）・2026-12-12 JAM-11追記2件（L114-115、append-only注記／ASSET-INV-1台帳成果物でありコードタスクでないため本文末で別扱い）
- 分類定義: 実装済みらしい=g1_side.cppに根拠シンボル実在（要grep裏付け）／未実装=対応シンボル無し（設計文書のみ）／判定不能=コードだけでは決まらない（理由1行併記）。「実装済みらしい」はシンボルgrep 1件以上の裏付けがあるものだけ。

## 1. 列挙総数と分類集計

| 節 | 件数 | 実装済みらしい | 未実装 | 判定不能 |
|---|---:|---:|---:|---:|
| FB対応残件 | 49 | 28 | 3 | 18 |
| 今も未解決の実装 | 11 | 11* | 0 | 0 |
| **合計** | **60** | **39** | **3** | **18** |

\*今も未解決節は11件すべて「完了（…）」表記で、根拠シンボルも実在。うち`HANDOFF旧実装計画行番号ズレ`相当は本節に無い。

- 検算: 39+3+18 = 60 ✓（列挙総数と一致）

## 2. 分類表

凡例: 状態表示 = TASK_QUEUE記載状態（Done/完了/未着手/待ち/申送り/状態無し）。**陳腐化候補**列は「実装済みらしいのにDone/完了表記でない」ものを指す（詳細は§3）。

### FB対応残件（49件）

| ID | 項目要約 | 記載状態 | 分類 | 根拠シンボル（g1_side.cpp） |
|---|---|---|---|---|
| CY-2自動分 | test-forms ALL OK＋shot5枚 | Done | 実装済みらしい | `--test-forms` L538 / SaveShot L525・2070-2081 |
| E | 未追跡img/BGMコミット | Done | 判定不能 | git追跡はコードで決まらない（git ls-tree確認が本来の手段） |
| X再検証 | SOARER/SHOOTER綴り | Done | 判定不能 | ロゴ画像アセットの綴りはコードだけでは決まらない |
| K/L文書 | 占有注記＋superseded注記整備 | Done | 判定不能 | 文書整備でありコードにシンボルが無い（文書突合が手段） |
| FB本体 | STORY3P／顔グラ／ボス本体／Stage毎リセット | Done | 実装済みらしい | storyPage L768・startStage L881・texBossBattle/hasBossBattle L619,627 |
| （セルフチェック表見出し1） | 10項目すべてOK（下記） | 状態無し | 判定不能 | 集計見出し文であり個別対応シンボルが無い |
| （最終レビュー行） | 配信者ロール9/9 OK | 概ね完了 | 判定不能 | レビュー判定結果はコードで決まらない |
| （対応コミット行） | 後述コミット＋push | 状態無し | 判定不能 | git履歴事項でありコードシンボルが無い |
| （セルフチェック表見出し2） | FB対応状況・証拠つき（表題） | 状態無し | 判定不能 | 表題行であり個別対応シンボルが無い |
| 次 | 再レビューOKでFB完了→commit | 条件付き | 判定不能 | レビュー結果待ちの手続きでありコードで決まらない |
| R4松山審査 | 再レビュー待ち（総合判定NG継続） | 待ち | 判定不能 | 外部レビュアー判定事項、コードで決まらない |
| TEX-1/BOSS-1b/ASSET-1 | Draw系0件・boss_battle結線・SHOWDOWN×3回 | 完了・確認ずみ | 実装済みらしい | gT_BossBat/texBossBattle Load-Draw-Unload L619,684,1708,2117 ※ただし「SHOWDOWN×3回/kBossRounds=3」は陳腐化（現行はresolveBattle/ST_SPECIAL、kBossRounds 0件） |
| R4再判定 | 松山再レビュー待ち | 待ち | 判定不能 | 依頼者判定事項、コードで決まらない |
| HANDOFF旧実装計画行番号ズレ | 申送り（HANDOFF側補正） | 申送り | 判定不能 | HANDOFF文書の行番号でありg1_side.cppシンボルで判定できない |
| GRADIUS-1 | 差し替え対象を新テクスチャへ結線 | 完了 | 実装済みらしい | bg_v2 L590-594・boss_battle_v2 L623・gauge_bg/bar_v2・gT_Ground L685・gT_BossBat L684 |
| MJ-2 | 自摸→捨て反復ループ | 実装完了 | 実装済みらしい | discardTurnsLeft L791（=3開始 L1416）・doDiscard L1450・drawWall再引 L1458,1473 |
| MJ-3 | 自動進行タイマー撤廃 | 実装完了 | 実装済みらしい | shotModeのみ自動確定/自動捨て L1240-1241,1468・通常はpad::Decide L1224,1465 |
| MJ-4 | 捨て候補1行ナビ | 実装完了 | 実装済みらしい | HandAfterDiscard L459・EvalForm(after13) L1986-1989「捨てると:…次:…」 |
| MJ-P1 | 第1話配牌タンヤオ構成 | 実装完了 | 実装済みらしい | drawWall badStage1（数牌2-8限定）L847-849・startStage教材 takeFixed(4)/takeFixed(13) L891-900 |
| UI-1 | 文字重なり6箇所修正 | 実装完了 | 判定不能 | 座標修正の当否はshot目視で決まりコードだけでは重なり有無が決まらない（座標自体は存在） |
| STG-4 | FLY/ACTION旗艦予告撤去 | 実装完了 | 実装済みらしい | 「敵旗艦接近中」0件・旗艦描画はST_BOSS帯 L1702-1712のみ |
| STG-5 | 麻雀後自機自動移動撤去 | 実装完了 | 実装済みらしい | L750,1088,1271コメント「自動移動廃止」・補間変数 retPx L1088内言及のみ（実代入なし） |
| STG-6 | 1発被弾ゲームオーバー | 実装完了 | 実装済みらしい | hp=0+gameOverReason=1+ST_GAMEOVER L1565,1578（shieldCharges>0時は防御 L1565,1578） |
| VS-1 | design-vs-cycle.md新規作成 | 設計完了 | 判定不能 | 設計文書タスクでありコードシンボルで判定できない（設計書自体の存在は別途確認可） |
| VS-2 | 勝利＝次ステージ進行の明示 | 設計完了 | 判定不能 | 設計文書タスク、コードシンボルなし |
| DOC-1 | 設計資料へFB反映 | 完了 | 判定不能 | 文書反映タスク、コードシンボルなし |
| WEAPON-1 | 永続武装強化・設計書 | 設計完了 | 未実装 | 34種の永続強化を担うシンボル無し（weapon/武装/永続 の一致は敵側ステータスのみ。atkBoost L796・shieldT L797・turretT L757 は既存の一時効果） |
| STG-7 | 背後敵追加の定義 | 設計完了 | 実装済みらしい | rearSpawnT/rearWarnT L757・背後スポーン L1175-1176・「背後敵!」表示 L1810 |
| BOSS-2 | 役完成必殺技決着・設計書 | 設計完了 | 実装済みらしい | resolveBattle L1013・ST_SPECIAL L29,1022,1435-1436,1480 ※設計書自体はdocs/design-boss-battle.md実在 |
| BOSS-3 | SHOWDOWN撤去の文書化 | 設計完了 | 実装済みらしい | ST_SHOWDOWN/setupShowdown/kBossRounds/bossWins/bossLosses/bossRoundMsg 全0件 |
| DOC-2 | SKILL.md第6段「設計書反映」 | 完了 | 判定不能 | スキル文書タスク、コードシンボルなし |
| JAM-0 | ベースライン記録 | 完了 | 判定不能 | 記録・検証手続き事項、コードシンボルなし |
| JAM-1 | test-forms回帰5件追加 | 実装完了 | 実装済みらしい | check() 13件 L551-571＋reg-incomplete-tie L572-578 |
| JAM-2 | 生存表記・死因・HUD整理 | 完了 | 実装済みらしい | LIFE 1/補給分離 L1790-1791・gameOverReason 1/2/3出し分け L2059 |
| JAM-3 | Ending分岐S→A→C→B | 完了 | 実装済みらしい | endRank優先順 S→A→C→B L2028-2032 |
| JAM-4 | ボス戦必殺技決着 | 完了 | 実装済みらしい | resolveBattle L1013・EvalForm同士の先完成 L1434-1436 |
| JAM-5 | SHOWDOWN完全撤去 | 完了 | 実装済みらしい | 同上6語すべて0件・g1_special.png SaveShot L2081 |
| JAM-6 | ドラフト布陣片ゲージ化 | 完了 | 実装済みらしい | xp/kXpNeed=20 L756・XP割合バー L1801・xpTickT繰り越し L1087・xp>=kXpNeedでsetupDraft L1186 |
| JAM-7 | ボスCPU取得スコアリング化 | 完了 | 実装済みらしい | bscore L968-979・best順sort L980・boss取得はsort順先頭 L982（shuffle取得ではない） |
| JAM-8 | Stage2スクリプト負け＋救済 | 完了 | 実装済みらしい | rescueUsed L763・resolveBattle救済分岐（hp-30・result=5）L1014・Ending B固定 L2032・Stage2指令加点 L976,1430 |
| JAM-9 | 武装ライト＋背後敵 | 完了 | 実装済みらしい | turretT（紅砲座）L757,1120-1122,1361-1363・shieldCharges（蒼）L757,1007・rearSpawnT L1175 |
| JAM-10 | 背景黒ベタ廃止 | 完了 | 実装済みらしい | texBg bg_v2全面DrawTexture L1609・ground_strip gT_Ground L685,1623・PanelDark置換 L1818,1972 |
| JAM-11 | 最終回帰＋設計書反映 | 完了 | 判定不能 | 回帰実施手続き（build/shot実行結果）はコードだけでは決まらない |
| UI-2 | 麻雀画面の文字重なり解消 | 完了 | 実装済みらしい | 指定レーン実在: DRAFT status y518 L1956 / skill y618 L1963 / dots+hint y634 L1961 / panel y512 L1933 / cards y546 L1940 / BOSS帯 y96 h84 L1718 / DISCARD header 96・124・150・170 L1973-1989・prompt y560 L2003 / DEBRIEF footer y410・STORY y414（jp::TextC_L1844文脈） |
| BOSS-4 | 麻雀パート敵艦混入撤去 | 完了 | 実装済みらしい | showEnt=(FLY/ACTION/BOSS) L1639・DRAFT/DISCARD/SPECIALは描画ガード外 L1640,1651,1685,1745 |
| BG-5 | TexFrameガード追加 | 完了 | 実装済みらしい | TexFrame L147-151（w>=200&&h>=120ゲート＋3px TexSolidフォールバック） |
| DRAMA-2 | ボス撃破後チャットカットシーン | 未着手 | 未実装 | chat/DRAMA/セリフ/立ち絵系シンボル0件（resolveBattle直後はST_SPECIAL→DEBRIEFのみ） |
| UI-3 | 麻雀パート操作表示（確定方法明示） | 未着手 | 未実装 | 汎用「操作:9枚から2枚選択→14枚で決戦」L1844はSTORY内のみ。DRAFT/DISCARD画面に確定方法ガイド行を示す表示は無し（UI-2行自体が「UI-3全操作ガイド行は未実装」と明記 L91） |
| STG-8 | 敵出現方向の仕様検討 | 完了 | 実装済みらしい | rearSpawnT 6s周期＋rearWarnT 0.4s「背後敵!」L1175-1176,1810・turretT（紅砲座方向）L1120・cmdStockボム L1112-1113 |

### 今も未解決の実装（11件）

| ID | 項目要約 | 記載状態 | 分類 | 根拠シンボル |
|---|---|---|---|---|
| BG-1〜BG-4 | TexGradV呼び出し0・panel_dark置換・KEEP2行維持 | 完了 | 実装済みらしい | TexGradV定義のみ L127（呼出0）・TexDarkPanel/TexBluePanel→gT_PanelDark L113-125・KEEP {0,0,0,120} L1732 / {20,0,0,200} L2058 |
| TEX-2〜TEX-7 | flagship結線・drawBXクランプ・showEntガード | 完了 | 実装済みらしい | boss_flagship_soft load L612-616・drawBXクランプ L1706・showEnt L1639 |
| BOSS-2/BOSS-3 | SHOWDOWN参照ゼロ＋必殺技決着 | 完了 | 実装済みらしい | resolveBattle L1013・ST_SPECIAL L29・SHOWDOWN系6語0件 |
| STG-7 | 背後敵実装 | 完了 | 実装済みらしい | rearSpawnT L757,1175・「背後敵!」L1810 |
| GRADIUS-1 | 23件新テクスチャ差替 | 完了 | 実装済みらしい | bg_v2 L590・boss_battle_v2 L623,684・gauge帯・HpBack/Bar L1711-1712 ほかloadOne群 |
| WIRE-1 | 背景全面敷き | 完了 | 実装済みらしい | texBg（bg_v2候補先頭）Load L594・全面DrawTexture L1609 ※bg_space_rich表記は陳腐化（現行候補はbg_v2.png） |
| WIRE-2 | 下部帯ground_strip | 完了 | 実装済みらしい | loadOne ground_strip_comfy→gT_Ground L685・TexDraw(gT_Ground,0,620) L1623 |
| WIRE-3 | 黒オーバーレイpanel_dark置換 | 完了 | 実装済みらしい | gT_PanelDark load L686・TexDraw(gT_PanelDark全面) L1818,1972ほか・フォールバック TexSolid分岐 |
| WIRE-4 | 旗艦boss_flagship_soft使用 | 完了 | 実装済みらしい | load L612-616・hasBossフォールバック描画 L1709 |
| WIRE-5 | band系差し替え | 完了 | 実装済みらしい | band_dark_tex/band_blue_tex loadOne→gT_BandDark/Blue L669-670・TexDarkPanel/TexBluePanel内でDrawTexturePro L114-124 |
| WIRE-6 | vignette見送り（コード追加なし） | 完了 | 実装済みらしい | vignette 0件＝見送り決定どおり。jam-decisions.md L15「vignetteはジャム範囲では見送り、コードへ追加しない」実在 |

## 3. 陳腐化候補（実装済みらしいのにDone/完了表記でないもの）

**0件。**

- 3分類で「実装済みらしい」39件のうち、未完了表記（未着手／待ち／申送り／状態無し）のものは無い。全件がDone／完了／実装完了／設計完了のいずれかで表現済みだった。
- 逆に「未着手」表記の2件（DRAMA-2／UI-3）は両方とも未実装分類で表記と一致し、陳腐化ではない。
- なお「状態表示の陳腐化」とは別種の注意点として、完了表記の内訳が古い仕様のまま残る箇所が2件ある（完了自体は正しいが根拠記述が現行コードとずれている）:
  1. TEX-1行（FB節）: 「ST_BOSS→ST_DISCARD→ST_SHOWDOWN×3回(kBossRounds=3)」「test-forms ALL OK(9/9)」は旧仕様。現行はresolveBattle/ST_SPECIAL決着・kBossRounds 0件・test-forms 14件相当（§4参照）。
  2. WIRE-1行（未解決節）: 「bg candidates→bg_space_rich」とあるが現行候補先頭はbg_v2.png（L590-594）。JAM-10行の「bg_nebula全面」も同様に旧アセット名。

## 4. test-forms：spec §12計画 vs 現行実装（grepで数える）

対象: `if (testForms)`ブロック L541-581（`--test-forms`はL538で解析）。

| 区分 | 件数 | 内訳 |
|---|---:|---|
| spec §12.1計画（REQ-120-01表＋§12.4受入） | 16件 | 追加7件＋既存9件（§12.4「追加7件＋既存9件の全16件でOK」） |
| 現行コード実装 | 14件 | `check(...)`呼出13件（L551-571）＋インライン比較1件（reg-incomplete-tie L572-578） |
| 差分 | **−2件** | 計画16 − 実装14 |

ケース別照合（追加7件）:

| spec計画ケース名 | 現行ラベル | 判定 |
|---|---|---|
| reg-pinfu-terminal | reg-pinfu-terminals（L568） | 同等実装あり（名称は複数形） |
| reg-honitsu-toitoi | reg-honitsu-toitoi（L569） | 同等実装あり |
| reg-kokushi-incomplete | reg-kokushi-13（L570） | 同等実装あり |
| reg-chiitoi-unsupported | reg-chiitoitsu-none（L571） | 同等実装あり |
| reg-incomplete-draw | reg-incomplete-tie（L572-578） | 同等実装あり（手牌 {0,4,9} 二重EvalForm→CompareForm==0） |
| reg-stage1-wall（Stage1 200回抽選で全牌2-8） | ― | **未実装（test-forms内に無い）**。本番側 drawWall badStage1 L847-849 は実在するがテストケースとしては未追加 |
| reg-ai-seed（同一シード2回で取得列一致） | ― | **未実装**。rngは固定シード mt19937(12345) L738 に統一済みだが、シード再現性を検証するtest-formsケースは無い |

既存9件（I1-honor-pon / reg-tanyao-shuntsu / reg-daisan / I2-ikki / reg-I1-still / I3-toitoi / I4-chinitsu / I4-honitsu / reg-sankai）は全件 `check(` で維持（L551-567のうち9件）。

**差分の要約**: 計画16件に対し実装14件。不足2件は `reg-stage1-wall` と `reg-ai-seed`（いずれもEvalForm単体ではなく山抽選・乱数再現を検証するケース）。JAM-1行の「test-forms 14/14」は現行実装14件と一致するが、spec §12.4の受入基準「全16件でOK」には未達。

## 5. 検査結果

- 分類3種の合計: 実装済みらしい39 ＋ 未実装3 ＋ 判定不能18 = **60** ＝ 列挙総数60 ✓
- 「実装済みらしい」は全件、根拠シンボル名＋行番号のgrep裏付けあり（§2表）✓。根拠行は監査時点のg1_side.cpp（2136行）に対するもの。
- 既存ファイル無変更: 本監査で新規作成したのは本レポート1件のみ。TASK_QUEUE.md / HANDOFF.md / jam-decisions.md / g1_side.cpp は編集していない（grep・Read・git status読取りのみ。TASK_QUEUE/HANDOFFの未コミット差分には触れていない）。
- ビルド・shot実行・ComfyUI/SSH・git add/commit/push は実行していない。

## 6. 範囲外2件の扱い（参考）

- L114 JAM-11完了注記: 判定不能（回帰実施結果の記録でありコードシンボルで判定できない。ただしtest-forms 14/14表記は§4の実装14件と一致）。
- L115 ASSET-INV-1: 判定不能（アセット台帳・目視評価タスクでありコードシンボルで判定できない。コード側の使用箇所自体は§2のWIRE/GRADIUS系loadOne群に実在）。
