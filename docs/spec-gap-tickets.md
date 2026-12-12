# 提案6件 突合・チケット化（spec-jam-v0.1 対 現行コード）

- 作成日: 2026-12-13 / 本書は新規1件のみ作成。コード編集・既存ファイル編集なし。
- 突合先: `docs/spec-jam-v0.1.md` §9/§10/§12、`design.md` §8、`TASK_QUEUE.md` ACTIVE節（編集せず参照のみ）、`docs/drama-loader-tickets.md`、`docs/asset-inventory.md`（必要範囲のみ）、`raylib_proto/src/g1_side.cpp`（grep・指定範囲読取のみ）。
- 判定語彙: 未実装 / 一部実装済み / 実装済み / 提案側の前提誤り

## 1. 提案6件ごとの検証表

### 提案1: DRAMA-1ローダ実装（spec §9、stage*.json読込・STORY/DEBRIEF/midbattle表示）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | ローダ未実装。stage*.json読込とSTORY/DEBRIEF/midbattle表示が「やること」として残っている |
| 現行コードの実態 | 一部実装済み。`LoadDramaStage`（L264付近）が3パス候補（`docs/drama/stage%d.json`/`drama/stage%d.json`/`stage%d.json`）で読込、`gDramaStages[3]`（L198）・`gDramaOk`（L1037で3ステージ一括ロード）、JSONパーサ`JsonVal`（L48〜）、検証はL273-298（必須フィールド・phase∈{briefing,midbattle,debriefing}・fx.flash/shakeの0.0〜1.0クランプ+警告）。DEBRIEF勝利時はJSON駆動表示（L2396-2414、`useJsonDebrief`ゲート、`DramaDrawChars`/`DramaDrawLines`）、ページ数もJSONのdebriefingシーン数へ一般化（L1881-1883, L2405）。失敗時はハードコードへフォールバック（L2415〜）。一方STORY描画は依然ハードコード（L2209-2234のstageName/bossName三項演算と固定文言。コード内コメントL1878「STORY更新部の<2はSlice2まで不変」・L2397「STORY描画には触らない（R5=Slice2）」）。midbattle/fxは保持のみ（L38コメント「表示適用はR4差し替え点」）。既存チケット`docs/drama-loader-tickets.md`のDL-1〜DL-6は、DEBRIEF側は現行コードで概ね到達済み（DL-1〜DL-3相当: 読込・勝利時JSON・敗北維持）、DL-4（表記ゆれ検出）・DL-6（データ修正）の実施状態は本書範囲では未確認、DL-5（midbattle検証のみ）はfxクランプとして部分到達。DLチケット末尾の裁定待ち（§2.3背景/§2.5 STORY拡大/§2.6昇格/§2.7 rival表示）が未裁定のまま残る。TASK_QUEUE ACTIVE注記（L168）も「DL群は裁定待ちのため今回のACTIVEには入れない」と明記 |
| 判定 | **一部実装済み**（DEBRIEF=到達済み／STORY=Slice2未着手／midbattle表示=未実装）。提案の「未実施一括」は前提が粗く、DEBRIEF分は既存DLで対応済みとして見送る。残件はSTORYのbriefing再生（spec REQ-090-02）とmidbattleオーバーレイ表示（REQ-090-04）。ただし両者は裁定待ち事項（§2.5スコープ/§2.3背景）に直結するため、本書では新規チケット化せずDL群の裁定結果を正として参照する（下記§2参照） |

### 提案2: test-forms拡張5件（端牌入り全順子role2／ホンイツ+トイトイrole9優先／国士13種未完成role0・kp13／七対子形role0／未完成同点CompareForm引き分け）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | 現状9件のみ。5ケースを追加すべき |
| 現行コードの実態 | **前提誤り**。`--test-forms`（L920-963）の`check(`呼び出しは実数13件（grep `check("` = 13件、L933-953）＋終了条件付きブロック`reg-incomplete-tie`（L954-960、CompareForm比較）1件＝計14件。TASK_QUEUE L80「JAM-1: test-formsに回帰ケース5件を追加（既存9+新規5）で14/14 OK」と HANDOFF系記録が既に実証済み。提案5件への対応は次の通り: (a)端牌入り全順子role2 → `reg-pinfu-terminals`（L950）既存。ただしspec §12.1の手牌例は`{0,1,2, 6,7,8, 9,10,11, 21,22,23, 17,17}`（蒼123含む）なのに対し現行は`{0,1,2, 3,4,5, 12,13,14, 15,16,17, 4,4}`で、端牌は紅1・碧9のみ。紅1としては端牌入りだがspec例とは別牌構成。(b)ホンイツ+トイトイ → `reg-honitsu-toitoi`（L951）既存=混一role9。(c)国士13種未完成 → `reg-kokushi-13`（L952）既存。ただし提案の「kp13」は誤りで、13種全て揃うと`FormResult{... kokProgress=13, kokPair}`が立つが、`EvalForm`は13種+対子で天元一撃陣（role5）を返す（spec §3.1優先1）。現行checkは対子なしの13枚でrole0を確認しており正しい。kpの検証は現行checkに無い（name/roleのみ比較、L926-931）。(d)七対子形 → `reg-chiitoitsu-none`（L953）既存。ただしspec例は`{0,0,2,2,4,4,6,6,9,9,11,11,13,13}`、現行は`{0,0,2,2,4,4,9,9,11,11,18,18,27,27}`で別構成（判定=散開role0は一致）。(e)未完成引き分け → `reg-incomplete-tie`（L954-960）既存。ただし現行は同一手同士（`EvalForm({0,4,9})`対自身）で別手同士ではない。spec §12.1のA/B別手（`{0,1,2,9,10,11}`対`{6,7,8,15,16,17}`）とは形が違う |
| 判定 | **提案側の前提誤り**（9件→14件はJAM-1で完了済み）。ただし5件中3件は「ケース名はあるが手牌・検証内容がspec §12.1の定義と不一致」のため、完全な実装済みとは言えない。残件として起案するのは「spec §12.1定義通りの手牌への差し替え/追加＋kp検証」のみ |

### 提案3: catalog.dat v2（discoveredMask 11bit＋ENDING表示）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | v2形式（discoveredMask 11bit）とENDINGの「図鑑 N/11」表示が未実装 |
| 現行コードの実態 | 未実装で正しい。現行はv1相当: `catalogFront`/`catalogUnlocked`の2 bool（L1215-1216）、読込は`fscanf(f, "%d %d", &a, &b)`で2整数のみ（L1217）、書込も`fprintf(f, "%d %d\n", ...)`（L1218）。`discoveredMask`の語はコード内に0件（grep `--auto|discoveredMask`ともども0件だった根拠の一部）。ENDING表示は「図鑑記録: %s」（L2450-2451、通算陣形名1行）で「図鑑 N/11」表示なし。spec §10 REQ-100-02〜04がv2の行形式・11bit割当（bit0〜9=role1〜10、bit10=統制陣形、散開は記録しない）・表示を定義済み。現行コードの`catalogUnlocked`立上げ箇所はL1897（ENDING到達時） |
| 判定 | **未実装**（提案通り）。起案対象 |

### 提案4: 勝率測定 --auto（N回自動プレイ・Stage別勝率集計・シード固定）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | `--auto`が無い。N回自動プレイとStage別勝率集計・シード固定を追加すべき |
| 現行コードの実態 | 未実装で正しい。argv解析は`--shot`/`--test-forms`/`--video`の3つだけ（L919-921）。`--auto`の語はコード内に0件。ただし自動プレイの素材は部分的に存在する: `shotMode`時の自動進行（TITLE自動遷移L1441、STORY自動送りL1474、DRAFT自動確定L1633、DISCARD自動捨てL1863、DEBRIEF自動送りL1891等）。spec §12.3 REQ-120-06は`--auto N --seed S`、AI自動操作（BestPair/最良EvalForm/移動/射撃）、出力（ステージ別勝率・Ending分布・平均クリア時間・死因分布）を定義し、REQ-120-07が合格ライン（Stage1≥90%、Stage3本戦40〜60%、Stage2救済発動率目安≤50%）を置く。既存ACTIVEのTEST-2（同一シード再現検証）が前提として先行する |
| 判定 | **未実装**（提案通り、前提素材は部分的にあり）。起案対象。ただし規模が最も大きく、後段に置く |

### 提案5: VIS-1（TEX-2〜4: 下部帯テクスチャ化／旗艦softマスク結線／bossstg灰色小矩形除去）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | TEX-2〜4は未解決。`design.md` §8の未解決記載が根拠 |
| 現行コードの実態 | **提案側の前提誤り**（概ね）。`design.md` L311の「未解決（VIS-1・コード待ち。TEX-2全画面下部の無地暗色帯、TEX-3旗艦アート矩形切り取り跡、TEX-4 bossstg灰色小矩形）」はDOC-1時点（2026-12-11）の記録で、design.md自体がL334で「本項によりsuperseded」扱いを注記し、現行正はHANDOFFと`g1_side.cpp`と謳っている。現行コードの実態: (TEX-2下部帯) `gT_Ground`（`ground_strip_comfy.png`、L1077読込）を下部帯描画に結線済み（L2018: `if (gT_Ground.id) TexDraw(gT_Ground, 0, 620, W, 100, WHITE); else TexDarkPanel(...)`）。band系も`band_dark_tex.png`/`band_blue_tex.png`へ結線済み（L1061-1062、L436-446でTexDraw）。TASK_QUEUE L102・L107-110がTEX-2〜7/WIRE-1〜5を「完了（17575fe等）」と記録。(TEX-3旗艦soft) `texBoss`は`boss_flagship_soft.png`を読込（L994-998）、ボス描画でフォールバック順 `boss_battle_v2 → texBoss(soft) → gT_BossBat → TexGradH`（L2098-2100）。`docs/asset-inventory.md` L21も`boss_flagship_soft.png`を「適合・現行正」と評価済み。(TEX-4灰色小矩形) TASK_QUEUE L102が「36d1fa5 TEX-4 DARKGRAY=0」を完了と記録。ただし現行コードに`bossstg`帯の`TexSolid(0, 96, W, 84, {40, 6, 10, 190})`（L2108）が残存しており、これは灰色小矩形ではなくボス帯の暗色オーバーレイで、UI-RETREAT-2（ACTIVE、帯とゲージ帯の分離）の対象範囲。TASK_QUEUE L101も「KEEP 2行（ST_SPECIAL/ST_GAMEOVER）は演出用に維持」と記録済み事項 |
| 判定 | **提案側の前提誤り**（3件とも完了済みとして記録があり、コードでも結線を確認）。ただしL2108の帯残存はACTIVEのUI-RETREAT-2が既に担当しているため新規起案せず、既存で対応済みとして見送る（下記§2参照） |

### 提案6: shot台帳更新（新規5枚: special_win / special_lose / gameover_hit / gameover_supply / rear_warning）

| 項目 | 内容 |
| --- | --- |
| 提案の主張 | 既存台帳に新規5枚（special_win/special_lose/gameover_hit/gameover_supply/rear_warning）を追加すべき |
| 現行コードの実態 | 一部実装済み。`SaveShot(`呼び出しは11件（L2474-2485）: `g1_title`/`g1_story`/`g1_story2`/`g1_story3`/`g1_debrief`/`g1_draft`/`g1_action`/`g1_bossstg`/`g1_discard1`/`g1_discard2`/`g1_special`。shots/実ファイルも同11枚が存在（`ls shots/`で確認）。決着・敗北系の保存条件は無し: `g1_special`はST_SPECIALで1回のみ（勝敗を分けない、L2485）、GAMEOVER/ENDING到達時の保存は無し（L2486はshot終了条件のみ）。一方spec §12.2 REQ-120-04/05が正とする台帳は13枚で、新規5枚の定義は`g1_fly`/`g1_boss_discard`/`g1_boss_special`/`g1_ending`/`g1_gameover`（提案の5枚名とは別系統）。現行11枚との差分: 欠落=g1_fly/g1_boss_discard/g1_boss_special/g1_ending/g1_gameover（5枚、うちboss_specialはg1_specialと機能重複の可能性）、余分=g1_discard1/g1_discard2（specは「台帳から外す」と明記、ただしUI確認用として実害なし）。提案5枚名（special_win等）はspecに根拠が無く、到達条件の面でも `gameover_supply`（補給切れ）と`rear_warning`（背後敵予兆0.4秒、L2200表示）はshotMode自動進行では到達が難しい（`shotMode`時は被弾ゲートが無効化されるL1955「AE: 被弾ゲート緩和。!shotMode分離」ためgameover_hitも通常経路では起きない） |
| 判定 | **一部実装済み**（現行11枚は保存済み）。提案の5枚名はspec §12.2の台帳と不整合のため、そのまま起案せず、spec台帳13枚との差分（欠落5枚のうち実用的なもの）に置き換えて起案する |

## 2. 起案チケット（未実装と判定したものだけ）

推奨順（提案順: test-forms→catalog→DRAMA-1→VIS-1→shot→--auto）を尊重し、既存チケットとの依存を明記する。DRAMA-1とVIS-1は下記の通り起案せず見送る。

### SG-1: test-forms spec §12.1定義への是正（手牌差し替え3件＋kp検証）

検索: `check("reg-pinfu-terminals"` / `check("reg-kokushi-13"` / `reg-incomplete-tie`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-01`（`docs/spec-jam-v0.1.md`）
やる: JAM-1追加済みの5ケースのうち、spec §12.1の手牌例と異なる3件のみ是正する。(1)`reg-pinfu-terminals`をspec例`{0,1,2, 6,7,8, 9,10,11, 21,22,23, 17,17}`（連鎖連結陣 role2）へ差し替え。(2)`reg-kokushi-13`は現行維持し、加えて「国士13種+対子1つ＝天元一撃陣 role5」およびkp13の検証を1件追加（`FormResult.kokProgress==13 && kokPair`を期待に含める。既存`check`はname/roleのみ比較のため、kp検証は個別ブロックで書く）。(3)`reg-incomplete-tie`をspec例の別手同士（A=`{0,1,2, 9,10,11}` / B=`{6,7,8, 15,16,17}`、CompareForm=0）へ差し替え。`reg-honitsu-toitoi`と`reg-chiitoitsu-none`は現行で十分（後者は手牌は異なるが判定=散開role0はspec定義と一致のため不変更）。`EvalForm`本体は変更しない
成功条件: build OK / test-forms は件数14→15（kp検証1件追加分）でALL OK / shot不要（CLIのみ）
失敗時: 差し替え後に既存ケースがNGになる場合は差分を戻し、spec側の手牌例の誤りとしてBLOCKED報告する
依存: なし（ACTIVEのTEST-1/TEST-2とは独立。件数前提が変わるためTEST-1は「15→16」として読み替える）

### SG-2: catalog.dat v2化（discoveredMask 11bit＋v1移行＋ENDING「図鑑 N/11」表示）

検索: `fopen("catalog.dat"` / `catalogUnlocked` / `図鑑記録:`（`raylib_proto/src/g1_side.cpp`）／ `REQ-100-02`〜`REQ-100-04`（`docs/spec-jam-v0.1.md` §10）
やる: (1)読込をv2形式（1行目`2`、2行目`<front> <unlocked> <discoveredMask>`）へ対応し、v1（2整数のみ）は`discoveredMask=0`として移行。書込は常にv2。(2)`int discoveredMask`を1変数追加し、役が初めて成立した時点で該当ビット（bit0〜9=role1〜10、bit10=統制陣形）を立てて保存（散開陣形role0未完成は記録しない。国士はrole5のためbit4）。記録箇所は`myForm.role`が確定し初めて成立した時点（resolveBattle直後を想定。既に立つビットへの再書き込みは不要）。(3)ENDING画面（L2450付近）に「図鑑 N/11」（popcount）を1行表示。`catalogFront`表示分岐は維持し、N/11行はcatalogFrontの状態に依存させない
成功条件: build OK / test-forms ALL OK / shot g1_debrief（または既存shotでENDING到達が映るもの。現行shotにENDING保存が無いため、保存条件が無い場合はCLI確認と明記）
失敗時: v1ファイル読込で2行目が欠落する場合は初期値（front=0/unlocked=0/mask=0）で継続しクラッシュさせない。書込失敗時も次回初期値でよい（REQ-110-04）
依存: SG-1（test-forms件数の前提を先に確定させるため）

### SG-3: shot台帳 spec §12.2 13枚への差分対応（欠落5枚のうち到達可能なもの）

検索: `SaveShot("g1_special.png")` / `st == ST_GAMEOVER` / `st == ST_ENDING`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-04`・`REQ-120-05`（`docs/spec-jam-v0.1.md` §12.2）
やる: 現行11枚は維持し、spec台帳13枚のうち欠落する `g1_ending`（ST_ENDING到達・stateT>0.5で保存）と`g1_gameover`（ST_GAMEOVER到達で保存）の2枚を追加。`g1_fly`/`g1_boss_discard`/`g1_boss_special`は既存`g1_action`/`g1_discard1,2`/`g1_special`で画面が重複するため保存条件の追加を見送り、理由をHANDOFFへ1行残す。提案名の`special_win`/`special_lose`/`gameover_hit`/`gameover_supply`/`rear_warning`はspec台帳に無いため採用しない（理由: 下記§3および提案6判定の到達可能性の問題）。`g1_discard1/2`はUI確認用として維持（削除しない）
成功条件: build OK / test-forms ALL OK / shotでg1_ending.pngとg1_gameover.pngが生成される（gameoverは回復不能状態の再現手段が要るため、到達できない場合はCLI確認と明記してBLOCKEDにせず保留へ回す）
失敗時: ST_ENDING/ST_GAMEOVERの保存条件がshotModeの自動終了条件（L2486）と競合する場合は、保存を終了条件より前に置き直して継続
依存: SG-2（ENDINGの「図鑑 N/11」表示をg1_endingに映すため）

### SG-4: --auto 勝率測定（N回自動プレイ・Stage別集計・シード固定）

検索: `strcmp(argv[i], "--shot")` / `shotMode`（`raylib_proto/src/g1_side.cpp`）／ `REQ-120-06`・`REQ-120-07`（`docs/spec-jam-v0.1.md` §12.3）
やる: `--auto N --seed S`を実装する。AI操作は既存のshotMode自動進行（DRAFT自動確定・DISCARD自動捨て等）を土台に、BestPair相当のドラフト選択と最良EvalFormの捨て選択、移動・射撃の自動化を加え、N回の3ステージ通しを固定シード（`std::mt19937 rng(S)`）で実行する。出力はステージ別勝率・Ending分布・平均クリア時間・死因分布。合格ラインはREQ-120-07（Stage1≥90%、Stage3本戦40〜60%、Stage2救済発動率目安≤50%）。50行を超える場合は「基盤（引数・ループ・集計出力）」と「AI操作の自動化」で2分割する
成功条件: build OK / test-forms ALL OK / shot不要（CLI出力で判定。`--auto 100 --seed <固定した値>`の実行結果を報告に添える）
失敗時: 100回実行が制限時間内に収まらない場合はフレームスキップ等の高速化を別チケットへ切り出し、本チケットは基盤のみでDONEとする
依存: TEST-2（ACTIVE、同一シード再現の検証が前提）／SG-3（shot台帳の確定後でないと回帰確認の基準が揺れる）

### 起案しないもの（既存で対応済み・見送り）

- **提案1（DRAMA-1）**: DEBRIEF分は`docs/drama-loader-tickets.md`のDL-1〜DL-3で対応済み（現行コード到達済み）。残件のSTORY briefing再生（REQ-090-02）とmidbattle表示（REQ-090-04）はDLチケット末尾の裁定待ち（§2.5スコープ＝STORYを同一チケットに含めるか、§2.3背景優先）に直結するため、裁定後にDL-7以降として追加起案するのが正規手順。本書では新規IDを作らずDL群を正として参照する。TASK_QUEUE ACTIVEのUI3-3（L168）が「DL-1/DL-2と同一バッチに入れない」と既に依存を記録済みであり、本書のSG-1〜SG-4はDL群と並行可能（ただしUI3-3との順序はACTIVE側の指定に従う）
- **提案5（VIS-1 TEX-2〜4）**: TASK_QUEUE L102・L107-110で完了記録済み（17575fe WIRE-1〜5、36d1fa5 TEX-4）。コードでも下部帯`gT_Ground`結線（L2018）・旗艦soft結線（L994-998, L2099）を確認済み。`design.md` L311の未解決記載はDOC-1時点の履歴であり、同ファイルL334がsupersededと注記済み。残存するST_BOSS帯`TexSolid(0,96,...)`（L2108）はACTIVEのUI-RETREAT-2（L175-180）が担当済みのため新規起案しない

## 3. 対象外項目の確認（spec根拠つき）

提案が対象外として挙げた項目について、specの根拠節を確認した上で「対象外のまま」と確認する。

| 項目 | 確認 |
| --- | --- |
| W3（碧9種）・W4残り（指令6種） | 対象外のまま。根拠: spec §6 REQ-060-05「W3（碧9種）とW4（残留の指令6種）はP2送りとする。ジャム版の必須線はW1紅9＋W2蒼9＋指令4の19種」／DEC-12（L35） |
| 図鑑フル画面 | 対象外のまま。根拠: spec §10 REQ-100-05「前面モードの『Stage3お試し』と『図鑑フル画面』はカットする」／DEC-13（L36） |
| 前面モード（Stage3お試し） | 対象外のまま。根拠: spec §10 REQ-100-05「前面モードはクリア後のTITLE切替（チップ表示⇔牌表示）のみとし、役名の直接表示は前面モードに限定する」／DEC-13（L36）。現行コードのTITLE図鑑1行表示（L2261-2262, L2450-2451）がこの範囲 |
| 七対子を役として実装 | 対象外のまま。根拠: spec §12.1 `reg-chiitoi-unsupported`「七対子はジャム版では役にしない」（REQ-120-01表）。現行`reg-chiitoitsu-none`（L953）で散開role0を確認済み。役表（§3.1 REQ-030-01の11役）にも七対子は含まれない |
| 提案6の独自shot名5枚（special_win等） | 対象外のまま（不採用）。根拠: spec §12.2 REQ-120-04/05の台帳13枚が正であり、提案名はその中に無い。`rear_warning`はL2200の「背後敵!」表示で予兆0.4秒のみのためshotでの捕捉が不安定。`gameover_hit/supply`の出し分けは死因表示（L2463 `gameOverReason`）で既に確認可能であり、別ファイル名は不要 |

根拠未確認: なし（上記5項目すべてにspec節を確認済み）

## 4. 推奨着手順

提案順（test-forms→catalog→DRAMA-1→VIS-1→shot→--auto）に対し、次の差異を推奨する。

1. **SG-1（test-forms是正）→ SG-2（catalog v2）→ SG-3（shot台帳差分）→ SG-4（--auto）** の順。提案順との差異は「shotをDRAMA-1/VIS-1より前に出す」点のみで、理由はDRAMA-1残件（STORY/midbattle）が裁定待ちで着手順を任意に決められないため（DLチケットの裁定が前提）。VIS-1は完了済みのため順序から外れる。
2. ACTIVE既存20件との関係: TEST-1/TEST-2はSG-1の件数前提（14件）と噛むため、SG-1完了後にTEST-1（件数表記15→16）→TEST-2の順で消化するのが自然。UI-RETREAT-1/2・UI3系はSG-3のshot追加と画面が重なるため、SG-3はUI3-3の後に置くとshotの撮り直しを1回で済ませられる（UI3-3自体はDL群と同バッチ不可というACTIVE注記あり）。
3. SG-4（--auto）は最大規模のため最後。TEST-2（シード再現性）の完了が前提条件として直結する。

## 5. 正しさ検査結果

- 提案6件すべての検証判定: 6/6（§1に判定を記載）
- 起案チケット全件の必須要素（検索/やる/成功条件/失敗時/依存）: SG-1〜SG-4の4件すべてに5要素あり（4/4）
- 既存ACTIVE 20件とのID重複: 0件（SG-1〜SG-4は新規ID。既存: TEST-1, TEST-2, BOSS4-0〜2, UI3-1〜3, UI-RETREAT-1〜2, STG9-0〜1, DOC-OP-1〜2, AW-1〜6）
- 既存ファイル無変更: 本書の作成のみ（新規1件）。既存ファイルへの編集なし
