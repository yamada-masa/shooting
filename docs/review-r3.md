# R3レビュー: 論理ロール (判定維持・数字露出・test-forms)

立場: 独立レビュー R3 / 論理・回帰監査。コード読取のみ、修正なし。ビルド・shot実行なし。
日時: 2026-12-11 / 対象リポジトリ: `C:/Users/mys05/project/shooting/shooting`

## 対象
- `docs/fb-tasks.md` T2 (ボス戦ループ化) DoD: 捨て→引き繰り返しshot確認＋test-forms回帰、T2-2「判定はEvalForm維持、進行のみ」
- `raylib_proto/src/g1_side.cpp`: `EvalForm` (L234-345)、`CompareForm` (L156-169)、`LoseReason` (L141-155)、`setupShowdown` (L840-891)、ボス循環遷移 (L1178-1186 DISCARD→SHOWDOWN、L1242-1256 SHOWDOWN→FLY/DEBRIEF)、SHOWDOWN/DEBRIEF/ENDING描画の数字露出箇所 (L1790-1902)
- `shots/g1_boss1.png / g1_boss2.png / g1_showdown.png / g1_debrief.png / g1_draft.png`
- test-forms: 直実行なし (本レーンはコード無接触・ビルド禁止)。`docs/asset-check.md` 2026-12-06 18:30記載 `I1-honor-pon〜reg-sankai ALL OK` を引用

## 1. EvalForm維持 (T2-2「判定はEvalForm維持、進行のみ」)
### OK
- `EvalForm` 本体 (L234-345) は役体系を壊していない: 天元 (3000/role5)・三核 (2000/role4)・清一色 (1200/role10)・混一色 (950/role9)・対々和 (850/role8)・一気通貫 (900/role7)・指令刻み (800/role6)・完全 (1000/role3)・連鎖/中堅 (600)・統制 (500)・未完成段階点 `mx*100+pairs*20+tanyao30`。I1〜I4家族の追加順序は既存5陣形の後に足す形で、既存分岐を壊さない。
- `CompareForm` (L156-169): 完成同士は点数→role、未完成は面子→対子→タンヤオ。I-1の「role数値順にしない」方針どおり点数優先で、新家族追加でも順序が崩れない。
- `setupShowdown` (L840-857): `myForm=EvalForm(myTiles) / bossForm=EvalForm(bossTiles) / allyForm=EvalForm(allyTiles) / thirdForm=EvalForm(thirdTiles)` の4評価＋ `CompareForm` で勝者・第三勢力判定。比べ自体はEvalFormのまま。
- ボス循環は勝敗蓄積のみ (L858-878): `bossRound++ / roundWinでbossWins++/bossLosses++ / bossRound<kBossRounds(3)なら次ラウンド用にボス1枚入替 / 最終はshowWin=(bossWins>bossLosses)`。各回の `roundWin=(myS>=bossForm.score)` はEvalForm由来。最終の多数決は進行決着であり、単回判定を書き換えない。
- 遷移が循環する (L1178-1186、L1242-1256): `draftIdx>=kDrafts→bossLoopActive=true・ST_DISCARD` → 捨て1枚→山から1枚引き→`setupShowdown()` (L1194-1231) → SHOWDOWN→ `bossRound<kBossRoundsならST_FLY (次回戦STG)`、最終のみ `ST_DEBRIEF`。ST_DISCARD13枚＋待ちの既存仕様も維持。
- shot証跡: `boss1 第1/3回戦 通算0勝1敗` → `boss2 第2/3回戦 通算0勝2敗` → `showdown 第3/3回戦 通算0勝3敗` (L1792表示と一致)。T2の「繰り返しがshotで確認」は満たす。

### 観察 (NGではないが申送り)
- 味方ボーナス `myBonus=min(allyForm.score/2,10)` を `myS` に加算して `roundWin` 判定 (L850-857)。design §3-5の既存仕様 (裏ボス・味方タッグ) でT2新設ではない。影響は最大+10に抑制。純粋EvalForm一点比べではないが、仕様内であり回帰対象外。
- 最終 `showWin=(bossWins>bossLosses)` は2勝1敗→勝ち。3回戦中1回のEvalForm負けを多数決で覆すのは進行ルールであり、判定破壊ではない。DoD「進行のみ」に適合。

## 2. 数字露出 (R3方針: 判定スコアの数字を画面に出さない)
### OK
- SHOWDOWN両軍: `// 数字は出さない (絵表示ルール: 陣形名1行だけ)` (L1810・L1828)。shot3枚とも陣形名＋牌姿のみで点数なし。確認ずみ。
- 勝敗行: `勝利！敵布陣を打ち破った / 敗北…損傷したが帰還する / 要因:布陣勝ち / 敗因:%s (LoseReason)` (L1835-1839)。`LoseReason` は面子差・対子差・中堅差・同格・格差・体力差の1語のみ (L141-155) で数字なし。shotの `敗因:対子差` と一致。
- DEBRIEF 1/2: `リナ:うまくやったね！+陣形名 / 次は陣形を整えて出直しだよ+敗因1語` (L1859-1860)。数字なし。
- ENDING勝利: 陣形名＋通算陣形名＋図鑑1行のみ (L1879-1886)。`// 数字は出さない` 維持。
- 画面上の数字 `1/6・第1/3回戦・通算0勝1敗・体力・(1/2)` は進行・HP・頁であり、判定スコアではない。R3露出禁止の対象外。

### 留意 (NGではない)
- `HintFor` の `面子%d 対%d` (L366)、`HintOneLine` の `対子%d・13種中%d種` (L404-411) は面子/対子数の表示であり、判定スコア点数ではない。方針上は許容。ただしR1の「同名対決が暗号」問題と裏表であり、開示を増やすならscenario.md先行追記→R3再確認が筋 (松山NG2のfix手順どおり)。
- `ST_GAMEOVER` の `強奪 %d/6 得点 %d` (L1898) は通算スコア表示。判定スコア露出ではないが、出荷画面に数字が出る点はR1体裁と合わせて把握されたい。今回shot10枚にGAMEOVERなしのため未確認。
- DRAFTの `-4` は本レビュー解像度では定義特定不可 (減点・差分の可能性)。判定スコアそのものの露出はなし。定義は作り手側の申告待ちとし、R3ではNG化しない。

## 3. test-forms
- 直実行なし (本レーン制約: コード無接触・ビルド/shot禁止・メール送信なし)。
- 引用: `docs/asset-check.md` 2026-12-06 18:30 JST実行分 `I1-honor-pon OK〜reg-sankai OK / ALL OK`。EvalForm本体に破壊的変更がないこと (上記1節) と整合。
- 再実行が必要な条件: EvalForm/CompareForm/LoseReason・配牌/山・DRAFT選択肢・DISCARD除外に触る修正が入ったら必ず `test-forms ALL OK` を取り直すこと。今回のR3はコード変更なしのため再実行不要。

## 総括
T2の核心 (EvalForm維持＋捨て→引き×3循環＋通算決着) はコード・shotともに成立。数字露出も判定スコアは出ていない。論理層に破壊なし。R3単独では止める理由がない。残るはR1 (同名開示・勝利証跡) とR2 (出荷体裁) の領域であり、R3の守備範囲外。開示を増やす改修が来たら再レビューする。

総合判定: FB対応完了と言える（残課題: R1同名内訳開示時のscenario先行＋再確認・EvalForm系改修時のtest-forms再実行）
