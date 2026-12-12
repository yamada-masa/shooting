# ボス戦設計（BOSS-2 / BOSS-3）

状態: **設計書（本タスクは設計のみ。実装は別タスクで jcode が実施）**
対象: HANDOFF.md L329-346 の BOSS-2 / BOSS-3 票、TASK_QUEUE.md L76-77
参照: raylib_proto/src/g1_side.cpp（現行実測行番号）、design.md（ルート直下）§2④・§3-6・§4、docs/spec-jam-v0.1.md §1.4・§4.3・§5
制約: 本書の作成のみ。既存ファイルは編集しない。コード編集・ビルド・shot 実行はしない。コミットしない。

> 前提の訂正（2026-12-13 実測）: 旧版の本書（193 行、c5a8ddf）が前提とした「現行は ST_SHOWDOWN×3 実装済み・SHOWDOWN 撤去は未実施」という記述は陳腐化している。現行 g1_side.cpp では JAM-4（a579ad3 resolveBattle / ST_SPECIAL）と JAM-5（b5215ee SHOWDOWN 完全撤去）が **実装完了済み** であり、厳格な SHOWDOWN シンボル（ST_SHOWDOWN / setupShowdown / kBossRounds / bossWins / bossLosses / bossRoundMsg / bossRound / showT / shotBoss1 / shotBoss2）は現行コードで各 **0 件**（§6・§8 で検証済み）。本書は、ユーザー原文（§0）を正として勝敗 3 系統を再定義し、現行実装との差分と残存整理対象を §6〜§8 に全数列挙する「最終設計書」である。したがって §1 は「旧 SHOWDOWN フロー（撤去済み・ベースライン 2f9745c）」と「現行フロー（撤去後）」の両方を行番号つきで記録し、§2〜§5 は目標仕様、§6 は撤去リスト（ベースライン全数＋現行残存の扱い）、§7 は Stage2 救済との接続、§8 は jcode 向け実装メモ、§9 は検証観点とする。

---

## §0 目的（ユーザー原文）

> 1. 「そもそもボスは麻雀で勝つけど、役ができたら役で必殺技でボスが一撃でいいと思うんだよな。それまではシューティングでずっとボスと勝負し続ける感じかな。」
> 2. 「ボス側が先に役がそろったらボスが必殺技発動させて負けかな。餅路シューティングで決着がつく可能性も若干あるかもしれないって程度で」
>    ※「餅路」は「もちろ」＝もちろん、の誤記と解釈。STG のみで決着する可能性は若干ある、の意
> 3. 「いまのshowdownはそういう意味ではいったん消してほしい。全く私の意図と反するから」

出典: HANDOFF.md L330（原文1・2）、L339（原文3）。本書の全節はこの 3 文を満たすためにある。突合表は末尾「目的達成検査」に置く。

---

## §1 現行ボス戦の状態遷移と勝敗判定（ST_BOSS→ST_DISCARD→ST_SHOWDOWN×3、setupShowdown の score 比較、行番号つき）

行番号はすべて raylib_proto/src/g1_side.cpp の実測。旧フローは撤去前ベースライン 2f9745c（git show 2f9745c:raylib_proto/src/g1_side.cpp）の行番号、現行フローは作業ツリー現在の行番号で示す。混同しないため **旧 / 現** を明記する。

### 1.1 旧フロー（撤去済みベースライン、2f9745c 時点）— 記録として残す

旧 enum State（旧 L27）: ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_DISCARD, ST_SHOWDOWN, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER

旧状態遷移（ボス戦部分）: ST_BOSS（専用STG 8秒）→ ST_DISCARD（捨て1→引き1）→ setupShowdown() で比べ → ST_SHOWDOWN → 次回戦なら ST_BOSS へ戻る（×3回戦）→ 最終回戦後に ST_DEBRIEF（勝利）/ ST_GAMEOVER（敗北）

- 旧 ST_FLY タイムアップ（旧 L1151）: bossLoopActive なら ST_DISCARD へ、通常は setupDraft()。
- 旧 ST_BOSS 開始（旧 L1289-1295）: bossLoopActive=true, bossRound=0, bossWins=0, bossLosses=0, bossKo=false, bossRoundMsg="ボス戦開幕！ 第1/3回戦STG", bossDurNow 設定。
- 旧 ST_BOSS 中（旧 L1355-1365）: 自弾命中で bossHP 減少、bossHP<=0 で bossKo=true（当回戦の比べを有利にするだけ。即決着ではなかった）。
- 旧 ST_BOSS タイムアップ（旧 L1377）: ST_DISCARD へ。
- 旧 ST_DISCARD（旧 L1380-1415）: 捨て 1 枚→山（wall）から 1 枚引く→ setupShowdown() を呼ぶ（呼び出しは旧 L1400＝手動捨て確定後、旧 L1413＝shotMode 自動捨て）。
- 旧 setupShowdown()（旧 L971-1026）: EvalForm(myTiles) / EvalForm(bossTiles) / EvalForm(allyTiles) で **score 比較** し、roundWin = ((bossKo && bossLoopActive) || (myS >= bossForm.score))（旧 L988）で回戦勝敗を決め、bossWins / bossLosses に通算（旧 L992）、最終ラウンドは showWin = (bossWins > bossLosses)（旧 L1008）で最終判定し、st = ST_SHOWDOWN（旧 L1022）へ遷移する。
- 旧 ST_SHOWDOWN（旧 L1416-1451）: showT 経過後に次回戦なら ST_BOSS、最終なら ST_DEBRIEF（勝利）または ST_GAMEOVER（敗北）。
- 旧 ST_DEBRIEF（旧 L1454-1474、描画 旧 L2053-2074）: 勝敗文言表示後、次ステージ / ENDING / GAMEOVER へ。

旧フローがユーザー原文と反する点（撤去理由）:

- 勝敗が「役完成の先着」ではなく「3 回の手札 score 比較の通算」で決まる。
- bossKo（STG 撃破）が即時勝利にならず「当回戦有利」に格下げされる。
- ST_SHOWDOWN の手札比較 UI（左右手札・通算勝敗・敗因）が原文 1・2 の「役ができた瞬間に必殺技で一撃」と真逆である。

### 1.2 現行フロー（撤去後・現在の作業ツリー、JAM-4/JAM-5 適用済み）

現行 enum State（現 L29）: ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_SPECIAL, ST_DISCARD, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER

現行の要点（本書 §2 の目標仕様とほぼ一致するが、差分・残存は §6〜§8 に列挙する）:

- 決着関数 resolveBattle(result)（現 L1012-1024）: battleResult を記録し、win = (result==1 || result==3 || result==5) で endWin / showWin / goGameOver を確定、myForm / bossForm / allyForm を再評価し、st = ST_SPECIAL へ遷移する。敗北時は gameOverReason = 3（ボス必殺技）。
- battleResult の意味（現 L760）: 1=自役完成 2=ボス役完成 3=STG撃破 5=リナ救済。
- ST_BOSS 開始（現 L1310-1318、6 ドラフト完了時）: bossLoopActive = true; bossKo = false; bossActive = true; bossHP = bossMaxHP; bossDurNow = shotMode ? 1.0 : 8.0; st = ST_BOSS。
- ST_BOSS 中の STG 撃破（現 L1391-1406）: 自弾命中で bossHP -= 1、bossHP <= 0 で bossKo = true; bossActive = false; … resolveBattle(3)（現 L1402）。すなわち現行では STG 撃破は即「例外勝利」として ST_SPECIAL へ行く（旧フローとの決定的な違い）。
- ST_BOSS タイムアップ（現 L1414）: discardTurnsLeft = 3 で ST_DISCARD へ（8 秒ごと。bossDurNow は現 L809）。
- ST_DISCARD の endDiscardCycle()（現 L1417-1436）: ボス手札を 1 枚入れ替え（現 L1423-1427）、Stage2 なら指令集積チェック（現 L1428-1431、hon >= 6 なら三核強制完成 bossTiles = {31,31,31, 32,32,32, 33,33,33, 0,1,2, 13,13}）、その後 pm = EvalForm(myTiles); bm = EvalForm(bossTiles); if (pm.role != 0) resolveBattle(1); else if (bm.role != 0) resolveBattle(2); else st = ST_BOSS;（現 L1432-1435）。
- ST_SPECIAL（現 L1477-1479）: specialT > 1.5f で ST_DEBRIEF へ。描画は現 L1727-1740（勝利テキスト／ボス必殺技テキスト＋陣形名）。
- ST_DEBRIEF（現 L1480-1494）: 2 ページ往復→敗北なら ST_GAMEOVER（現 L1486）、Stage3 勝利なら ST_ENDING（現 L1487）、それ以外は stageNo++ で ST_STORY（現 L1488）。描画は現 L2014-2034。
- ST_BOSS 帯表示（現 L1714-1726）: 「先に陣形を完成させろ！ 完成=必殺技」「戦闘ボスを叩け！ 時間切れで捨て→引き」、およびボスの完成間近警告（後述 §5）。
- shot 保存（現 L2085-2088）: g1_bossstg.png / g1_discard1.png / g1_discard2.png / g1_special.png。旧 g1_boss1.png / g1_boss2.png / g1_showdown.png は存在しない。

### 1.3 EvalForm と役完成の定義（現行コード）

- struct FormResult（現 L226）: {score, name, ura, mentsu, pairs, tanyao, role, kokProgress, kokPair}。role の意味（現 L227）: 0=散開 1=中堅 2=連鎖 3=完全 4=三核 5=天元 6=指令刻み 7=一気通貫 8=対々和 9=混一色 10=清一色。
- EvalForm 本体（現 L332-443）: 14 枚完成形（4 面子 1 雀頭）を全雀頭候補で試し、完成したら role != 0 の陣形を返す（天元 role=5 は現 L350、三核 role=4 は現 L400、各種完成は現 L407-432）。未完成なら role=0（散開）＋段階点（現 L434-442）。
- **役完成の定義 = EvalForm(tiles).role != 0 でよい。** 根拠: 現行の決着判定は既にこの定義を使っている（現 L1433-1434 の pm.role != 0 / bm.role != 0）。旧 CompareForm（現 L254-267）や段階点（面子数→対子数→タンヤオ可否）は「比べ」専用の比較であり、本書の目標仕様では勝敗判定に使わない（§2.4）。LoseReason（現 L239-253）も現行は DEBRIEF の敗因表示にのみ残る（§8 で扱いを明記する）。

---

## §2 新しい勝敗ルール（3 系統）

ボス戦中は **STG を継続**し（ずっと撃ち合う）、勝敗は **役完成の先着** で決める。STG のみでの決着は例外として残す。比較（score 比較・3 回通算）はしない。

### 2.1 S1: プレイヤーの役完成 → 必殺技発動 → ボス一撃勝利（主経路・勝利）

- **条件**: プレイヤーの役が完成する（EvalForm(myTiles).role != 0）。それまでにボス役が完成していないこと。
- **発動**: プレイヤー必殺技演出を開始し、ボスへ必中ダメージ相当を適用して **ボスを即撃破**する（残 HP に依存しない）。
- **結果**: 勝利。演出後に ST_DEBRIEF（勝利表示）へ進み、次ステージ / ENDING へつなぐ。
- **対応する現行コード**: resolveBattle(1)（現 L1433）→ ST_SPECIAL（現 L1727-1740 の勝利テキスト「必殺技発動！ ボス一撃撃破！」＋ myForm.name）→ ST_DEBRIEF。

### 2.2 S2: ボス側の役完成が先 → ボス必殺技発動 → 敗北（主経路・敗北）

- **条件**: ボス側の役が先に完成する（EvalForm(bossTiles).role != 0）。それまでにプレイヤー役が完成していないこと。
- **発動**: ボス必殺技演出を開始し、プレイヤーを敗北させる。
- **結果**: 敗北。演出後に ST_DEBRIEF（敗北表示）を経て ST_GAMEOVER へつなぐ（敗因は「ボス必殺技」、gameOverReason = 3）。
- **対応する現行コード**: resolveBattle(2)（現 L1434）→ ST_SPECIAL（現 L1736-1738 の「ボス必殺技… 敗北」＋ bossForm.name）→ ST_DEBRIEF → ST_GAMEOVER（現 L1486）。Stage2 の例外（救済）は §7。

### 2.3 S3: STG でボス HP を 0 → 例外的な勝利（少数派の勝ち筋として残す）

- **条件**: プレイヤー役完成・ボス役完成のいずれも成立する前に、STG の撃ち合いだけでボスの HP を 0 にする。
- **扱い**: **例外決着**として勝利に数えるが、主経路として教えたり演出したりしない。「STG のみで決着する可能性も若干ある」程度の位置づけに留める（原文 2 後半）。
- **結果**: 勝利（ST_DEBRIEF の勝利表示、ただし決着種別は「例外決着：STGでボス撃破！」と明示する）。
- **対応する現行コード**: resolveBattle(3)（現 L1402）→ ST_SPECIAL（現 L1734 の「例外決着：STGでボス撃破！」）。副次的に bossKo = true（現 L1400）がこの例外の発生フラグとして残る（§8）。
- **補足（被弾・補給切れ）**: 自機の被弾 1 回・補給 0 による ST_GAMEOVER は S1/S2/S3 のいずれでもない「STG 敗北」であり、design.md §3-6 / spec-jam §5 の生存ルールとして別立てで存在する。本書の「勝敗 3 系統」はボス戦の決着系統を指し、被弾死亡は S2 敗北と混同しない（死因表示は「被弾撃墜／補給切れ／ボス必殺」の 3 種、spec-jam REQ-050-04／現 L2066）。

### 2.4 検出タイミング・優先順位・役完成の定義

**役完成の定義**: EvalForm(tiles).role != 0（§1.3）。score の大小・CompareForm・段階点は勝敗に使わない（表示ヒント・ENDING 判定・図鑑記録には使ってよい。§8）。

**検出タイミング**（仕様として固定する）:

- (a) ST_BOSS 開始時: myTiles / bossTiles の役完成チェック（開始直後に既完成なら即決着）。根拠 spec-jam REQ-010-10(a)。現行は DISCARD 終了時のみで開始時は未判定のため差分あり（§8）。
- (b) 各 ST_DISCARD サイクル終了時（捨て→引き→ボス入れ替えの後）: 両者の役完成チェック（S1/S2）。現行 endDiscardCycle（現 L1432-1435）そのもの。spec-jam REQ-010-10(b)。
- (c) ドラフト確定直後: プレイヤー役完成チェック（ボス手はドラフトで動かないため実質プレイヤーのみが意味を持つ）。spec-jam REQ-010-10(c)。現行は未実施のため差分あり（§8）。
- (d) 毎フレーム: ボス HP0（S3）・被弾・補給0（STG 敗北）。spec-jam REQ-010-10 後段。現行は自弾命中時（現 L1398-1402）と被弾・補給側で実施済み。

すなわち役完成チェックは「毎フレーム」ではなく **手が動いた直後（開始時・サイクル終了時・確定直後）** に行う。手が動かない間は役は完成しないため、毎フレーム判定は不要であり、コストも無駄である。

**優先順位（同時完成時）**: endDiscardCycle の現行順序 if (pm.role != 0) S1 else if (bm.role != 0) S2（現 L1433-1434）を **正として固定**する。すなわち同一チェック時点で両者が完成していた場合は **プレイヤー優先（S1）**。理由: (1) プレイヤーは捨て→引きを自分の意思で確定させた直後であり「自分の手で完成させた」事実を優先する方が納得感がある、(2) 現行実装と一致し変更不要、(3) ボス優先にすると「自分が完成させたのに負けた」という理不尽な敗北感が生じる。同時完成の発生頻度自体が低く、この固定で矛盾は生じない（本書の矛盾ゼロ検査の対象は「勝敗 3 系統同士の競合」であり、本項で一意に解消する）。

**S3 と S1/S2 の競合**: 同一フレームでボス HP0 と役完成チェックが重なった場合は、(b)/(c) の役完成判定を先に確定する（手の更新が先、HP はその結果として残らなければ S3 は発生しない）。実装上は「サイクル終了時の役判定 → 未決着なら ST_BOSS へ戻る → その間の自弾命中で HP0 なら S3」の順序で一意になる。

**一度決着したら戻らない**: 決着が確定したら resolveBattle 経由で ST_SPECIAL へ遷移し、ST_BOSS/ST_DISCARD へは戻らない。回戦制（次ラウンドへ進む）は廃止する。

---

## §3 状態遷移図

目標遷移（テキスト図）:

```
ST_BOSS（専用STG継続・8秒） →（タイムアップ）→ ST_DISCARD（捨て→引きを3回） →（サイクル終了・役判定）
   ↑                                                          │
   └────────────── 未決着（両者 role==0）──────────────────────┘
   
   役完成検出（§2.4 の (a)(b)(c)） → ST_SPECIAL（必殺技演出 1.5秒）
                                          │
                       ┌──────────────────┴──────────────────┐
                       │ S1/S3/救済（勝利）              │ S2（敗北・救済なし）
                       ↓                                   ↓
                    ST_DEBRIEF（勝利表示）            ST_DEBRIEF（敗北表示）
                       │                                   │
               次STORY / ST_ENDING                    ST_GAMEOVER
```

現行コード対応（行番号つき）:

- ST_BOSS（現 L1326）: 自機移動・射撃・ボス弾幕・ボス HP 判定（現 L1391-1406）。タイムアップで ST_DISCARD（現 L1414）。
- ST_DISCARD（現 L1415）: 手動捨て（現 L1462）／shot 自動捨て（現 L1466-1474）→ `endDiscardCycle`（現 L1417-1436）の役判定（現 L1432-1435）。未決着なら ST_BOSS へ戻る（現 L1435）。
- 役完成検出 → `resolveBattle(1|2|3|5)`（現 L1012-1024）→ ST_SPECIAL（現 L1477）。
- ST_SPECIAL（現 L1477-1479）: 1.5 秒演出後に ST_DEBRIEF（現 L1479）。
- ST_DEBRIEF（現 L1480-1494）→ ST_STORY（現 L1488）/ ST_ENDING（現 L1487）/ ST_GAMEOVER（現 L1486）。
- ST_BOSS 中の S3（現 L1402）も同経路（resolveBattle(3) → ST_SPECIAL）。

旧遷移との差分: 旧 ST_SHOWDOWN（旧 L1416-1451）と「次回戦なら ST_BOSS へ」分岐が消え、決着は一回で ST_SPECIAL → ST_DEBRIEF に集約される。ST_DISCARD は「役進捗更新フェーズ」として残る（§6）。

---

## §4 演出要件

### 4.1 既存 SHOWDOWN 演出の移植方針（ST_BOSS 内イベント／ST_SPECIAL へ）

旧 SHOWDOWN 描画（旧 L1957-2051）には次の演出部品があった。これらを「比較 UI」として復活させず、**ST_BOSS 内イベントおよび ST_SPECIAL の決着演出**として移植・再定義する:

- 突撃ビーム（自機→ボスへの光線。旧 SHOWDOWN の bk 進行に連動したビーム表示、旧 L1985-1986 付近）→ ST_SPECIAL の勝利ビーム（現 L1731 の TexGradH）として維持・強化する。
- 決着テキスト（旧 L2039-2044 の「勝利！…」「要因:布陣勝ち」等）→ ST_SPECIAL の 1 行テキスト（現 L1732-1738）へ集約する。左右手札の開示・通算表示・内訳表示は移植しない。
- 敗北ビーム（ボス→自機。旧 L2017 の敵枠等）→ ST_SPECIAL の敗北ビーム（現 L1736）として維持する。

**比較 UI は作らない**: 左右手札並列・通算勝敗カウンタ・score 内訳・「決定で進む」待ちは復活させない。勝敗表示は「必殺技演出（ST_SPECIAL）＋結果表示（ST_DEBRIEF）」に集約する（旧 §4.2 と同方針）。

### 4.2 役完成時の画面表示（誰の役か・必殺技名）

- S1（プレイヤー役完成）: ST_SPECIAL に「必殺技発動！ ボス一撃撃破！」＋勝った陣形名（myForm.name）（現 L1732-1734）。誰の必殺技かは自機からのビーム方向（現 L1731）とテキストで明示する。
- S2（ボス役完成）: ST_SPECIAL に「ボス必殺技… 敗北」＋ボスの陣形名（bossForm.name）（現 L1737-1738）。ボスからのビーム（現 L1736）で発動元を明示する。
- S3（例外）: 「例外決着：STGでボス撃破！」（現 L1732）。役名ではなく決着種別を明示し、主経路と区別する。
- 救済（Stage2）: 「リナ:天元一撃！ 裏ボスごと蒸発！」（現 L1732、battleResult==5）。詳細は §7。
- ST_DEBRIEF 側の表示: 勝利時は勝った陣形名（現 L2028 の myForm.name）、敗北時は敗因 1 行（現 L2028 の LoseReason）。新仕様では敗因は「ボスの役完成（S2）」で固定され、比べ由来の段階点比較は使わない（§8）。

### 4.3 design.md §2④ との関係

design.md（ルート直下）§2④（L82-94）は旧「編成比べ＋3連ムービー（開示→突撃→とどめ）」を正本として残すが、L94 の superseded 注記が現行正（ST_BOSS⇔ST_DISCARD＋役完成で決着、結果表示は ST_DEBRIEF 集約）を指している。本書 §4 の「突撃・ビームを ST_BOSS 内イベントへ移植し比較 UI は作らない」方針は §2④ の superseded 注記と一致する。3D 演出（開示→突撃→とどめのカメラワーク）は本書の非目標とし、現行の 2D ビーム演出で代替する。

---

## §5 ボス役の進捗の見せ方

### 5.1 bossTiles の表示方針

- ST_BOSS 中はボス手札そのものは開示しない（旧 SHOWDOWN の開示は廃止）。代わりに「完成が近いか」だけを警告として表示する（5.2）。
- ST_DISCARD 中はプレイヤー手札のみ表示し、ボス手札は表示しない（現行 DISCARD 描画 現 L1977-2011 は myTiles のみ）。
- HUD の手札表示（現 L1792-1797）はプレイヤー分のみ。ボス分は HUD に出さない。
- 決着後の ST_SPECIAL / ST_DEBRIEF では、勝者側の陣形名だけを 1 行表示する（相手の手札を開示しない）。

### 5.2 完成間近警告「敵陣形 完成間近」

- 現行実装（現 L1718-1725）: ST_BOSS 帯の下に、bossTiles に 1 枚足して role != 0 になる牌が存在すれば「警告：敵陣形 完成間近」を赤字で表示する。判定は「あと 1 枚で本手完成」かどうかのみであり、手札の中身は見せない。
- 本書の仕様として固定する: 警告は **「次の DISCARD サイクル終了時にボスが完成しうる」** 状態でのみ出す。内容は警告 1 行のみとし、ボス手札・狙い役名・残り枚数は出さない。これにより、プレイヤーは「急げ」という圧だけを受け取り、情報の切り売りにはならない。
- プレイヤー側の進捗は、DISCARD 画面の待ち表示（現 L1985-1996 の「完成まであと1種」「捨てると: … 次: …」）と HUD 手札で示す。ボス側に同等の詳細表示はしない（非対称が「敵の見えない圧」になる）。

### 5.3 design.md §3-6 / §4 との関係

- design.md §3-6（L173-179）: 被弾 1 回 GAMEOVER・補給 0 GAMEOVER が正。ボス警告はこの生存圧と並走する「時間圧」であり、HP・補給の数値表示には干渉しない。
- design.md §4（L183-）: 全 3 ステージ進行（STORY→6ドラフト→ボス戦→次STORY→…→ENDING）。ボス役進捗表示はこの進行のボス戦区間内でのみ現れ、他フェーズには波及しない。

---
## §6 SHOWDOWN 撤去リスト（BOSS-3: enum/states/handlers/draw/vars の全数列挙と削除順序、置き換え先）

方針: 撤去対象は「べースライン 2f9745c に存在した SHOWDOWN 参照の全数」と「現行コードに残る SHOWDOWN 由来の残存変数」の二段で列挙する。前者は JAM-5（b5215ee）で **削除完了済み** であり、本節はその全数記録（漏れ 0 件の根拠）である。後者は現行に残る名前だけが SHOWDOWN 由来の変数であり、§8 で「流用可否・削除要否」を判定する。

### 6.1 ベースライン全数（2f9745c 実測）— 削除完了済み

数え方: `grep -c` は「その文字列を含む行数」。HANDOFF.md L340 は「関連フラグ参照は全69行」と記すが、実測の和集合行数は条件により 74 行（HANDOFF 列挙の 13 シンボル）〜83 行（bossKo/bossLoopActive 含む全 16 シンボル）であり、69 は再現しない。本書は再現可能な実測値で統一する（差異は HANDOFF 側の旧計測として §8 に注記する）。

シンボル別行数（ベースライン 2f9745c、grep -c）:

| シンボル | 行数 | 主な行（旧） |
|---|---:|---|
| ST_SHOWDOWN | 8 | L27, L30, L1022, L1416, L1563, L1579, L1957, L2121 |
| setupShowdown | 3 | L971（定義）, L1400, L1413（呼び出し） |
| kBossRounds | 6 | L743, L993, L1428, L1696, L1953, L1996 |
| bossRound | 19 | L744, L884, L990, L993, L1289, L1428, L1430, L1431, L1691, L1696-1698, L1953, L1996, L2124-2125（bossRoundMsg を含む） |
| bossWins | 9 | L745, L884, L992, L1008, L1289, L1697-1698, L1953, L1996 |
| bossLosses | 9 | L746, L884, L992, L1008, L1289, L1697-1698, L1953, L1996 |
| bossRoundMsg | 5 | L748, L884, L1290, L1431, L1691 |
| showWin | 21 | L796, L1000-1001, L1008-1010, L1015-1017（setupShowdown 内）, L1985-1986, L1999, L2017, L2039-2040, L2043, L2046, L2060-2061, L2064-2065 |
| showT | 8 | L797, L1021, L1417, L1422, L1425, L1959, L2050, L2121 |
| endWin | 5 | L804, L1001, L1009, L1016, L2078 |
| goGameOver | 6 | L798, L1005, L1012, L1019, L1458, L2039 |
| shotShow | 3 | L800, L2126-2127 |
| shotBoss1 | 2 | L802, L2124 |
| shotBoss2 | 2 | L802, L2125 |
| bossKo | 8 | L749, L884, L988, L1289, L1355, L1363, L1434, L1697 |
| bossLoopActive | 10 | L747, L884, L988, L990, L1151, L1289, L1428, L1441, L1691, L1953 |

和集合行数（grep -E -c、1 行に複数シンボルが重なっても 1 行と数える）:

- 厳格 6 シンボル（ST_SHOWDOWN|setupShowdown|kBossRounds|bossWins|bossLosses|bossRoundMsg、JAM-11 の DoD 条件）: **29 行**
- HANDOFF L340 列挙 13 シンボル（上記 + bossRound|showWin|showT|endWin|goGameOver|shotShow|shotBoss1|shotBoss2）: **74 行**
- 全 16 シンボル（+ bossKo|bossLoopActive）: **83 行**

撤去対象ブロック（状態・ハンドラ・描画・背景・shot）:

| 種別 | 旧参照 | 旧行 | 置き換え先（現行） |
|---|---|---|---|
| enum | ST_SHOWDOWN を含む enum | L27 | 現 L29: ST_SPECIAL を追加し ST_SHOWDOWN を除去（確定） |
| 定義 | setupShowdown ラムダ全体 | L971-1026 | resolveBattle（現 L1012-1024）＋ endDiscardCycle 役判定（現 L1417-1436） |
| 呼び出し | setupShowdown()（手動捨て後） | L1400 | endDiscardCycle（現 L1459 経由） |
| 呼び出し | setupShowdown()（shot 自動捨て後） | L1413 | endDiscardCycle（現 L1474 経由） |
| ハンドラ | else if (st == ST_SHOWDOWN) ブロック全体 | L1416-1451（showT 待機・回戦分岐・ST_BOSS 復帰） | 削除。決着後に ST_SPECIAL（現 L1477）→ ST_DEBRIEF（現 L1480）へ |
| 背景分岐 | st == ST_SHOWDOWN \|\| … の条件連鎖（共通ワールド更新側） | L1563 | 現 L1596: ST_SPECIAL \|\| … に置換 |
| 背景色分岐 | if (st == ST_SHOWDOWN \|\| st == ST_ENDING) top=… | L1579 | 現 L1614: ST_BOSS 用赤系に置換（SHOWDOWN 条件削除済み） |
| 描画本体 | if (st == ST_SHOWDOWN) { 左右手札比較・通算・敗因・決定で進む } | L1957-2051（決戦布陣比べ L1994・3回戦カウンタ L1996・内訳 L2041・要因/敗因 L2043-2044・決定で進む L2050） | 削除。ST_SPECIAL 描画（現 L1727-1740）＋ ST_DEBRIEF 描画（現 L2014-2034）に集約 |
| 3回戦表示 | ST_DISCARD 表示（旧 L1953）、ST_BOSS 表示（旧 L1696-1698） | L1696-1698, L1953 | 削除。回戦カウンタは廃止（現行に同等表示なし） |
| shot 保存 | if (st == ST_SHOWDOWN && showT > 0.5f) SaveShot(g1_boss1/2/showdown.png) | L2121-2128 | 削除。現行は g1_bossstg/g1_discard1/g1_discard2/g1_special（現 L2085-2088） |

### 6.2 削除順序（当時の実施順序として記録する）

HANDOFF.md L341 の手順と JAM-5（b5215ee）の実施記録に沿う:

1. 描画ブロック（旧 L1957-2051）を削除する。
2. 状態ハンドラ（旧 L1416-1451）を削除する。
3. setupShowdown（旧 L971-1026）と ST_DISCARD からの呼び出し（旧 L1400・L1413）を削除し、endDiscardCycle 役判定に置換する。
4. enum（旧 L27）から ST_SHOWDOWN を除去する。
5. 背景条件（旧 L1563・L1579）と shot 保存（旧 L2121）および関連フラグを整理する。
6. 勝敗表示を必殺技演出（ST_SPECIAL）＋デブリーフ（ST_DEBRIEF）へ集約する。

### 6.3 現行に残る SHOWDOWN 由来の残存変数（現行実測）— §8 で判定する

現行コードで厳格シンボルは全て 0 件である。ただし名前が SHOWDOWN 由来の変数が流用・残存している。現行行数（grep -c）:

| 変数 | 現行行数 | 現行の意味 | 扱い（→ §8） |
|---|---:|---|---|
| showWin | 6（現 L811, L1018, L2023-2024, L2027-2028） | resolveBattle の勝敗フラグ（DEBRIEF の顔・文言選択） | 流用可（改名は任意） |
| shotShow | 2（現 L814, L2090） | ST_SPECIAL の shot 撮影フラグ（g1_special.png） | 流用可（名前のみ旧） |
| endWin | 3（現 L818, L1018, L2042） | ENDING の勝利判定（1勝/0負） | 流用可（ENDING 分岐で使用中） |
| goGameOver | 4（現 L812, L885, L1018, L1488） | DEBRIEF→GAMEOVER 遷移フラグ | 流用可（必須） |
| bossLoopActive | 3（現 L758, L908, L1313） | ボス循環の開始フラグ（現行は設定のみで読まれない） | **削除候補**（§8） |
| bossKo | 5（現 L759, L908, L1313, L1392, L1400） | S3 発生フラグ（設定のみで読まれない） | **再定義または削除候補**（§8） |
| battleResult | 4（現 L760, L1014, L1730, L1734） | 決着種別（1/2/3/5） | 流用必須（§2 の正） |
| resolveBattle | 5 | 決着確定関数 | 流用必須 |
| ST_SPECIAL | 7 | 必殺技演出状態 | 流用必須 |

要約: SHOWDOWN の「状態・比較・UI」は全数撤去済み（現行 0 件）。残存は「名前だけ旧いが意味が新しい」変数（showWin / shotShow / endWin / goGameOver）と「設定のみで読まれない死にフラグ」（bossLoopActive / bossKo）であり、後者は §8 の削除リストに収める。

---

## §7 Stage2 スクリプトとの接続

### 7.1 救済の位置づけ（S2 敗北時の例外分岐）

- Stage2 救済は **S2（ボス役完成が先）の内部で発動する例外**である。通常 S2 は敗北だが、Stage2 でボスが三核連結陣（role=4）を完成させた場合に限り、リナの天元一撃で割り込んで勝利扱いに反転させる（design.md §3-5 L169-171、spec-jam REQ-040-07）。
- 発動条件（spec-jam REQ-040-07-1）: Stage2 のみ。ボスが指令集積スクリプトで三核連結陣（role 4）を完成させ、その時点でプレイヤーが天元一撃陣（role 5）を完成していないこと。
- 現行コード: resolveBattle 先頭（現 L1013）`if (result == 2 && stageNo == 2) { rescueUsed = true; hp -= 30; if (hp < 1) hp = 1; result = 5; }`。すなわち S2 入力（result=2）を battleResult=5（リナ救済・勝利）に書き換える。S1（result=1・プレイヤー先行完成）には救済がかからない（REQ-040-07-7）。
- 三核の強制成立（現行）: ST_DISCARD の endDiscardCycle（現 L1428-1431）で、bossTiles 中の指令牌（t>=27）が 6 枚以上あれば三核完成形に強制する。その後の役判定（現 L1433-1434）で bm.role != 0 となり resolveBattle(2) が呼ばれ、上記の救済分岐に入る。
- 演出: ST_SPECIAL の救済テキスト「リナ:天元一撃！ 裏ボスごと蒸発！」（現 L1732、battleResult==5）。裏ボス（第三勢力）はジャム版では演出のみ（spec-jam REQ-040-09）であり、独立戦闘・追加判定は作らない。

### 7.2 補給-30・Ending 上限 B の扱い

- **補給-30**: spec-jam REQ-040-07-5 / REQ-050-03 は「次ステージ（Stage3）開始時に補給を-30」と定めるが、現行コード（現 L1013）は救済確定直後に即時 `hp -= 30`（下限 1 としてクランプ）している。意味は同じ（補給総量から 30 を引く）だが、タイミングが「即時」か「次ステージ開始時」かで差がある。本書の仕様としては **即時適用を正とし、次ステージ開始時適用は実装差分として §8 に記録する**（どちらでも補給残量・Ending 判定・GAMEOVER 判定の結果は同一にならない点に注意: 即時適用だと救済直後の DEBRIEF 表示補給（現 L2029）が減った値になる）。
- **Ending 上限 B**: rescueUsed が true のランでは、ENDING 表示で S/A/C の条件を満たしても B に固定する（現 L2047 `if (rescueUsed) endRank = "満身創痍の英雄！ (B)";`、評価順 S→A→C→B は現 L2043-2047）。spec-jam REQ-050-08 と一致する。
- **1 ラン 1 回のみ**: 救済は Stage2 で最大 1 回しか発生しない構造であり（stageNo==2 条件）、多重適用は起きない。被弾・補給 0 による敗北には救済を適用しない（REQ-040-07-8、現行も resolveBattle 外の GAMEOVER 経路は救済なし）。

### 7.3 補給が 0 になる場合の競合

救済で hp -= 30 の後に hp < 1 なら 1 にクランプする（現 L1013）ため、救済自体が即 GAMEOVER にはならない。ただし次ステージ開始時の補給減少・被弾・ドラフト消費で 0 になれば通常の GAMEOVER（補給切れ）になる。これは三系統（S1/S2/S3）のいずれでもない STG 敗北であり、救済の有無とは独立である。

---
## §8 実装メモ（jcode 向け）

前提: 現行コードは JAM-4/JAM-5 適用後の状態であり、本節は「目標仕様（§2〜§5・§7）に対する残差分」の一覧である。未使用になる変数の削除・改名は本節のリストに限定する。本書作成時点ではコードは一切変更していない（設計のみ）。

### 8.1 resolveBattle の置き場所（現行で確定済み）

- 場所: 現 L1012-1024（confirmDraft の直後、`while (!WindowShouldClose())` の直前）。この位置でよい。理由: myTiles/bossTiles/wall 等のラムダ群（buildWall/drawWall 等）と同一スコープにあり、全状態ハンドラから参照できる。
- 呼び出し口（現行 3 箇所 + shot 間接）: DISCARD サイクル終了時の S1（現 L1433）/ S2（現 L1434）、ST_BOSS 中の S3（現 L1402）。加えて Stage2 救済は resolveBattle 冒頭（現 L1013）で result=2 → 5 に書き換える分岐として内包する。§7 の通り位置づけは「S2 の例外分岐」であり、独立関数は不要である。
- 残差分（§2.4 の (a)(c)）: (a) ST_BOSS 開始時の役判定、(c) ドラフト確定直後のプレイヤー役判定は現行未実施。実施する場合は resolveBattle の呼び出し追加のみで足りる（新規関数は不要）。開始時判定は ST_BOSS 遷移直後（現 L1318 の直後）に `if (EvalForm(myTiles).role != 0) resolveBattle(1); else if (EvalForm(bossTiles).role != 0) resolveBattle(2);` を置く形が最小である。確定直後判定は confirmDraft 末尾（現 L1009 付近の confirmed 設定後）に同判定を置く（ただしボス戦中のみ有効化し、道中ドラフトでの誤発火を防ぐこと）。

### 8.2 ST_SPECIAL の追加（現行で確定済み）

- 状態: 現 L29 の enum に ST_SPECIAL を追加済み。ハンドラは現 L1477-1479（1.5 秒後に ST_DEBRIEF）。描画は現 L1727-1740。
- 遷移: resolveBattle が `st = ST_SPECIAL`（現 L1021）する単一入口。新規状態の追加は不要。これ以上の状態追加（ST_ROUND 等）は作らない。

### 8.3 既存変数の流用可否

流用可（意味が新仕様と一致するため改名不要。改名する場合は全参照の一括置換を伴うこと）:

- battleResult（現 L760）: 決着種別 1/2/3/5。§2 の正そのもの。§4 のテキスト選択（現 L1730, L1734）も流用する。
- showWin（現 L811）: 旧 SHOWDOWN の名を持つが現行は resolveBattle の勝敗フラグ（現 L1018）であり、DEBRIEF の表示選択（現 L2023-2028）に使われている。名前は旧いが意味は正しいため流用を可とする。改名する場合は endWin と同時に行い、参照 6 行を全置換すること。
- endWin（現 L818）: ENDING の勝利判定（現 L1018 設定、現 L2042 参照）。流用可。
- goGameOver（現 L812）: DEBRIEF→GAMEOVER 遷移（現 L1018, L1488）。流用必須。削除すると敗北遷移が壊れる。
- shotShow（現 L814）: ST_SPECIAL の shot フラグ（現 L2090）。流用可。名前だけ旧く、g1_special.png 撮影専用である。
- myForm / bossForm / allyForm（現 L810）: 決着時の陣形名表示（現 L1019-1020, L1734, L1738, L2028）。流用必須。
- specialT（現 L761）: ST_SPECIAL の経過時間。流用必須。

### 8.4 未使用になる変数の削除リスト（現行実測）

現行で「設定されるが読まれない」死にフラグ:

- bossLoopActive（現 L758 定義、現 L908・L1313 で設定）: 読まれない（旧 L1151・ターン分岐は撤去済み）。**削除候補**。定義 1 行と設定 2 行（現 L908, L1313）を除去すれば参照は 0 になる。除去しても循環は DISCARD→BOSS の直接遷移（現 L1435, L1414）で成立する。
- bossKo（現 L759 定義、現 L908・L1313・L1400 で設定）: 読まれない（旧 L988 の比べ有利判定は撤去済み）。**削除候補**。ただし S3 の発生記録として残したい場合は bossHpZero 等に改名して保持する（spec-jam REQ-010-11 の改名方針）。削除する場合は定義 1 行＋設定 3 行（現 L908, L1313, L1400）を除去し、S3 判定は `bossHP <= 0` の条件そのもの（現 L1398）で代替する。
- gameOverReason の値 2（補給切れ）について（現 L753）: DEBRIEF 敗北時（現 L1486）は `gameOverReason == 0` のとき 2 に補完される。S2 敗北は resolveBattle で 3 が設定されるため、2 は「補給切れ直接 GAMEOVER」専用のまま正しい。削除対象ではない。

上記 2 変数を除去した後の検証条件: `grep -c "bossLoopActive\|bossKo" g1_side.cpp` が 0 になること。ただし §8.4 の除去は本書の範囲外（実装タスクで実施）であり、本書は「削除リスト」として列挙するに留める。

### 8.5 旧計測との差異の注記

HANDOFF.md L340 の「関連フラグ参照は全69行」は、ベースライン実測の和集合 74 行（13 シンボル）/ 83 行（16 シンボル）と一致しない。本書 §6.1 の実測値を正とし、69 は旧計測（数え方の条件が不明）として記録する。撤去漏れの判定は §6.3 の現行 0 件チェックで行う（ベースライン行数には依存しない）。

---

## §9 検証観点（shot で確認すべき 6 点）

本書は設計のみであり shot は実行していない。実装タスクで以下 6 点を shot で確認すること（現行 shot 11 枚のうちボス戦関連は g1_bossstg / g1_discard1 / g1_discard2 / g1_special / g1_debrief の 5 枚）:

1. **必殺技テキスト**: S1 勝利時に「必殺技発動！ ボス一撃撃破！」＋プレイヤー陣形名が ST_SPECIAL に表示されること（g1_special.png、現 L1732-1734）。S2 敗北時は「ボス必殺技… 敗北」＋ボス陣形名（現 L1737-1738）。
2. **ボス役進捗警告**: ST_BOSS 中に「警告：敵陣形 完成間近」（現 L1724）が、ボスがあと 1 枚で完成する状態でのみ表示されること（g1_bossstg.png）。完成しない状態では表示されないこと。ボス手札そのものは開示されないこと。
3. **STG 継続**: 役未完成の間、ST_BOSS（8 秒 STG）⇔ ST_DISCARD（捨て→引き）の循環が続き、決着が起きないこと（g1_bossstg.png / g1_discard1.png / g1_discard2.png の 3 枚で循環が見えること）。
4. **例外決着**: S3（STG でボス HP0）で「例外決着：STGでボス撃破！」が表示され勝利扱いになること（現 L1732、battleResult==3）。主経路テキスト（「必殺技発動！」）とは区別されること。
5. **敗北時 GAMEOVER**: S2 敗北（battleResult==2）で DEBRIEF 経由後に ST_GAMEOVER へ遷移し、死因が「ボス必殺技…作戦中止」になること（現 L1486, L2066、gameOverReason==3）。Stage2 救済時は敗北にならず「リナ:天元一撃！」で勝利側に回ること（§7）。
6. **SHOWDOWN 画面が存在しないこと**: 旧 g1_showdown.png / g1_boss1.png / g1_boss2.png が生成されず、左右手札比較 UI・通算勝敗表示が画面に一切現れないこと。grep で `ST_SHOWDOWN|setupShowdown|kBossRounds|bossWins|bossLosses|bossRoundMsg` が 0 件であること（JAM-11 と同条件）。

補足: 実機確認項目（CY-2 の 7 項目「被弾死／シールド防御／XP 発火／ボス先着決着／Stage2 救済／背後敵／Ending 分岐」）は本書の範囲外であり、shot 6 点とは別にユーザーの実機確認が必要である（HANDOFF.md L710）。

- BG-5（DISCARDカーソル牌の文字化け）: TexFrame が select_frame_v2（512x384）を TexDraw 全面テクスチャで 82x114 カーソル矩形へ引き伸ばしていた回帰を、サイズゲート w>=200&&h>=120＋小矩形3px線フォールバックで解消済み（`a53ebbd`）。shot 6 点の検証時には g1_discard1/2 の先頭カーソル牌（discardCursor=0）が化けず3px枠で読めることも併せて確認すること。詳細は HANDOFF.md の BG-5 節を正とする。

---

## 付記: 正しさ検査・目的達成検査の根拠

### 正しさ検査

- 勝敗 3 系統（§2.1 S1 / §2.2 S2 / §2.3 S3）同士の競合は §2.4 の優先順位（同時完成時は S1 優先、S3 は役判定の後）で一意に解消され、矛盾 0 件である。
- SHOWDOWN 撤去リスト（§6.1）はベースライン 2f9745c の grep 実測全数（厳格 6 シンボル 29 行、HANDOFF 列挙 13 シンボル 74 行、全 16 シンボル 83 行）で列挙し、漏れ 0 件である。現行残存（§6.3）は 9 変数を全数列挙した。
- 既存ファイル無変更: 本書作成前後の git status は末尾の報告に数値で示す（`raylib_proto/src/g1_side.cpp` は jcode 占有・本タスクで未編集。`docs/design-boss-battle.md` のみ新規作成/更新）。

### 目的達成検査（原文 3 項目との突合）

| 原文 | 満たすか | 根拠節 |
|---|---|---|
| 「役ができたら役で必殺技でボスが一撃」 | 満たす | §2.1（S1）＋ §4.2（必殺技テキスト） |
| 「ボス側が先に役をそろえたら負け」 | 満たす | §2.2（S2）＋ §7（Stage2 救済の例外） |
| 「STG のみで決着する可能性も若干ある」 | 満たす | §2.3（S3・例外勝ちとして残存） |
| 「showdownは消してほしい」 | 満たす | §6（撤去リスト全数＋現行 0 件検証） |

