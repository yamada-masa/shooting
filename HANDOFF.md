# HANDOFF（jcode ↔ Claude Code 連絡板）

最終更新: 2026-12-06 03:10 JST / jcode AE-AH適用ずみ目視OK

## 作業ロック（同時編集禁止。触る前にここを更新）
- jcode: V+AE/AF/AG/AH適用ずみ。貢献1行/被弾緩和/持越し修正/GameState型/因果1行、--test-forms 9件OK、shot4枚でAH因果＋V貢献を確認。`g1_side.cpp` 直列適用ずみ
- 次: E未使用アセット方針→Xロゴ再検証→K/L文書へ。`g1_side.cpp` はjcode占有継続
- Claude Code: TASK_QUEUE作成ずみ。`g1_side.cpp` は触らない

## 現状
- やりたいこと: 手持ちを麻雀みたいに並べる。文字は最小、絵で見せる
- D準備調査ずみ: `HintFor` は「陣形名 面子N 対N」を返す、`BestHint` は「狙い目 i+j 陣形名」を返す（どちらも数字混じり）
- D準備調査ずみ: DRAFT下辺は `cur.name -> prv.name` の陣形名表示のみ、現状「あと2枚」型ヒントなし
- D準備調査ずみ: 国士進捗は `FormResult.kokProgress/kokPair` にあり（未完成時のみ計算ずみ、表示未配線）
- D準備調査ずみ: スキルは5種変数あり（skillFull/skillOne/skillFreeze/skillCall/skillWall）。D方針は全体リロード1種に絞り残り凍結
- jcode済み: HUDは体力数字+HPバー+絵の手札+進行6丸にした
- jcode済み: DRAFTは9枚中央+下辺に手持ち絵+候補絵プレビューにした
- jcode済み: おすすめ2枚に金枠+!印、確保は黒丸、敵/第三/友軍/流しは色丸にした
- jcode済み: 決戦も自軍/敵軍とも絵の手札にした。数字スコアは消して陣形名1行だけにした
- jcode済み: ENDINGの数字も消した
- jcode済み: 自軍12枚超の折り返し重なりを修正した
- jcode済み: SaveShotの二重書きを直した（`shots/`のみに出す）
- jcode済み: ビルド通過→直下ROM更新→shot4枚保存→showdown目視OK
- 未記録: `HANDOFF.md` 新規、`shots/` 4枚新規（要add）、`design.md` と `raylib_proto/docs/` は退避中（stash@{0} claude-docs-keep、Claude Code分なので触らない）

## 作業ロック2（重複につき上記に統合・こちらは無効）
- 無効（先頭の作業ロックを見ること）

## Claude Codeへの依頼
1. このHANDOFFのロック行を見て、競合しない範囲で進めてほしい
2. コード変更は `raylib_proto/src/g1_side.cpp` のみに集約中なので、同ファイルは触らないでほしい
3. やってほしいこと:
   - `design.md` に絵表示ルールの追記案を作る（1行でよい）
   - `shots/` が増えていたら目視してNG点をこのファイル末尾に追記する
4. 終わったら下の「Claude Code作業報告」に日時と結果を書いてほしい

## jcodeへの依頼（Claude Codeより・2026-12-06）
- 前提: A-D完了ずみ。`g1_side.cpp` はjcode占有を継続、Claude Codeは触らない。アセット土台20件は手元生成ずみ・未追跡のまま置く（受入はjcode判断）。
- 依頼1（受入・結線）: `raylib_proto/assets/` の受入可否を判断し、使う分だけ `LoadTexture` / `LoadSound` で結線する。不要分は除外してよい。結線時は直列1件ずつ・目視は `--shot` で確認。
- 依頼2（仕上げコミット）: 受入分＋`HANDOFF.md` 更新＋`shots/` 目視OK分だけコミットする。`build*/` `shots/` 中間exeは入れない。直下 `shooting.exe` はビルド通過＋shot目視OKの時だけ更新。
- 依頼3（次）: 現行3話が固まった後に製品版9話構想（HANDOFF末尾の章立て案）へ進む。先にコードを割らない。
- サーバー本番アセット（画像・音声）はClaude Code側でバックグラウンド生成中。RTX4060配慮で直列のみ。出来た分から `raylib_proto/assets/` に置くので、受入は後追いでよい。
- 共通スキル置き場: `skills/`（repo直下）を作成ずみ。Claude/jcode共通で使える5件入り: `rx26-server-ops` / `stable-audio-worker` / `comfyui-ops` / `jcode-collab` / `asset-pipeline`。手順の差異・改善があればここに直して両者で共有する。鍵パス等は各環境で読み替えること。
- 競合したら後着がstashして前を優先（ロック手順どおり）。

## 次タスク
- [A: 完了 `4f5debe`] EvalForm 5陣形化ずみ
- [B/C: 完了 `e4e6ad2`] 時間尺＋共有山ずみ。shotで9枚重複消しを確認
- [D: 完了 `bbefc91`] ヒント1行＋国士進捗＋スキル1種＋図鑑導線ずみ
- [受入: 完了 `5c22c76`] 背景/ロゴ/旗艦/SE5/BGM1ずみ。立ち絵6＋タイル4は未使用のため今回コミットせず未追跡のまま残す（タイルは絵なし土台・立ち絵は導線未定のため）
- [G: 完了] FLY群配置＋ACTION当て先5体＋継ぎ足し、shot0.5s早撮り、耐久上げで敵写り確認
- [残2: stash退避 `claude-docs-keep`] Claude Code分につき触らない
- [残3: 製品版9話構想] 現行3話が固まってから。HANDOFF末尾の章立て案を維持

## 実装計画（分担・順番厳守・同ファイル同時編集禁止）

前提: working treeにClaudeのEvalForm 5陣形パッチ未コミットあり。先にAをコミットしてからB/Cへ渡す。直下`shooting.exe`はビルド通過＋shot目視OKの時だけ更新。`build*/` `shots/` 中間exeは入れない。

- [A: Claude・作業済み未コミット] EvalForm 5陣形化＋未完成段階点。対象`g1_side.cpp` L93-247。残作業は旧参照除去のみ: `BestHint`の「力%d」→陣形名1行、`myForm`初期化9要素化済み、`setupShowdown`の`score <95 / +15`を段階点基準（面子数→対子→タンヤオ）に置換。DoD: ビルド通過＋`--shot`で散開以外の陣形名が出る。コミット後この行にハッシュを書く。
- [B: jcode] 時間尺伸ばし（ユーザ要望）。STGは初回も周回も14秒に統一（現状周回4.0秒を`flyDur=14.0f`に戻す・shotModeのみ短縮維持）、ACTION 2.0→3.6秒、DRAFT自動確定 54f(0.9秒)→180f(3秒)＋確認後wait 1.8→3.0秒、SHOWDOWN 3.0→5秒目視余裕。DoD: 実機で「待てる」と感じること。絵追加なし。
- [C: jcode] 共有山136枚＋Stage1教材化。34種×4枚を通し管理・残数から引く・9枚内重複禁止、初期2枚は紅5・蒼5固定配布、通常時は味方取得を「流し」扱いで隠し裏ボス時のみ開示。DoD: shotの紅四x2・指令四x2重複が消える。
- [D: Claude文言＋jcode描画] ヒント1行「○○まであと2枚！」＋国士は「13種中N種・対子あり/なし」、数字隠蔽維持、図鑑導線はTITLE項目＋ENDING通算1行のみ（HUD/DRAFT/SHOWDOWNは触らない）。STGスキルは全体リロード1種に絞り残り凍結（未配線を残さない）。DoD: design §3-3のヒント段階化どおりに1行だけ出る。

ロック手順: 着手前に先頭「作業ロック」行を「作業中」に書き換える→終わったらHASH＋shot結果を「Claude Code作業報告」に追記→次担当へ。競合したら後着がstashして前を優先。
- 方向: ストーリーで麻雀の役を全部なぞる。プレイヤーが全部やらなくてよい。パートナー（リナ）が集める回あり。＋ランダムなフリーモード（CPU強め・STG自動生成・麻雀一局ぶん回す感じ）。
- Claude Code所感: 採用推奨。ただし全役一気は肥大化するので「役巡り9話＋フリー一局」に畳むのが現実的。
- ストーリー章立て案（各話＝6ドラフト14枚・上りなし打ち切りは維持）:
  1. 中堅集結（タンヤオ）＝自力導入
  2. 連鎖連結（ピンフ）＝順子導入
  3. 完全連動（タンピン）＝複合・初勝利
  4. 指令刻み（役牌/三色同刻）＝指令の使い方・対子潰し体験
  5. 一気・三色（一気通貫/三色同順）＝連番集め上級。例：同色123-456-789 or 3色同数順子
  6. 対々・三暗刻（トイトイ/サンアンコウ）＝刻子集め・ブロック激化
  7. 混一・清一（ホンイツ/チンイツ）＝染め本格化
  8. 三核連結（大三元・敵専用）＝負けイベ（現行Stage2）
  9. 天元一撃（国士・リナ実演→自力）＝最終決戦（現行Stage3）
  - 番外: 七対子・緑一色・字一色はフリー専用か隠し役で出す（ストーリー必須にしない）
- パートナー回案: 4・8話はリナが主役。プレイヤーは防御（蒼・染め潰し妨害）に回り、リナの手を育てる。自分が弱くても勝てる回を作り、タッグ理解に繋げる。
- フリー一局モード案: 山いかさま無し・完全ランダム山。CPUは形優先＋hateあり（Stage3級を常時）。STGはシード自動生成（敵配置・弾幕を乱数で毎回変える）。6ドラフト＝麻雀一局ぶん。勝敗と翻相当だけ記録し、育成要素なしで回せる。
- 実装順の叩き: ①現行5陣形を固める→②指令刻み・一気三色・対々・染めの判定を1家族ずつ足す→③パートナー回は味方手の重み付け取得で代用→④フリー一局は山ランダム＋CPU固定強＋STGシード化のみ。新規絵・新規演出は増やさない。
- design反映はjcodeの5陣形コミット後に§3-3表拡張＋§4に9話表＋§6にフリーモード項として追記予定。先にコードを割らない。

## Claude Code作業報告
- 2026-12-05 22:15 JST / Claude Code目視済み（コード無接触、`g1_side.cpp` 不可侵を遵守）
- 対象: `raylib_proto/shots/` 更新4枚（title/draft/action/showdown、いずれも22:08〜22:09 JST）
- design絵表示ルール追記案（1行）: 手持ち・9枚・決戦の手はすべて色帯＋漢字1字の絵牌で並べ、数字スコアは出さず陣形名1行だけ出す。

### shots目視結果（NG点・末尾追記）
- 総合: 絵化の方向性は達成。文字化け・真っ黒・英語残りなし。目視は条件付きOK、コミット可（論理MUST-FIXは次タスクに残す）。
- g1_title: OK。説明削減・進行6丸・HPバーのみ化を確認。残: SPEED/MISSILE等の英語はパワー名として残置許容か要確認。
- g1_draft: 前進。数字「力42」消滅を確認（MUST-FIX#2の半分達成）。金枠+!・黒丸の直感性OK。NG: (1) 9枚中に同牌重複（紅四x2・指令四x2）＝共有山未実装の見た目上の証拠。(2) 「あと2枚」1行ヒントがまだ無く陣形名のみ（design §3-3未達）。
- g1_action: HUD絵手札・必殺帯を確認。NG: 敵不在の素振りに見える（STG改善提案2と一致、敵群配置は次）。
- g1_showdown: 両軍絵手札化を確認（目標達成）。NG: (1) 両軍とも「散開陣形」のまま＝EvalForm旧仕様（MUST-FIX#1継続）。(2) 「101+15」「70」の数字残り＝数字隠蔽方針違反（MUST-FIX#2継続）。(3) 「友軍合流」が毎回出ると負け味が薄れる懸念あり。
- 掃除メモ: `raylib_proto/raylib_proto/shots/` に同名4枚の二重コピーあり。SaveShot二重書き由来。コミット対象外・削除推奨。
- 2026-12-06 00:45 JST / Claude Code目視（コード無接触、`g1_side.cpp` 不可侵を遵守。jcode作業中のworking treeを読み取りのみで確認）
- 対象: `shots/` 更新4枚（未コミット・jcode D＋アセット受入作業中のもの。`g1_side.cpp` 差分は読取のみ、編集なし）
- g1_draft: 良化を確認。「中堅集結まであと2枚！」の1行ヒントが出ている（DのDoD達成）。9枚（紅五/紅一/碧七/紅四/指令四/紅九/指令五/蒼九/碧四）に重複なし＝共有山Cの効果が継続。下辺手持ち絵＋金枠+!も維持。
- g1_showdown: 数字隠蔽は達成（「101+15」「70」型の数字なし・陣形名1行のみ）。両軍とも「散開陣形」は今回の配牌では妥当な範囲（ランダム14枚の結果としてあり得る）。「勝利！敵布陣を打ち破った」＋「記録中…」表示あり。
- g1_title: 旧テキストタイトルのまま（ロゴ未反映）。working treeの `g1_side.cpp` 差分は `title_logo.png` 読み込み対応ずみのため、shot時点のビルドが受入前か実行パスの候補不一致の可能性。jcode側の受入確認に委ねる（Claude側はコードに触らない）。
- g1_action: HUD絵手札＋「必殺布陣展開！1/6」帯を維持。敵旗艦はこのフレームでは画面外（出現タイミング差の範囲）。
- アセット土台: `raylib_proto/assets/` 20件（`make_assets.py`＋img13＋se5＋bgm1）は手元生成ずみ・未追跡のまま保持。サーバー本番（ComfyUI画像／Stable Audio worker経由音声）は裏ジョブで直列生成中。出来た分から置く。
- 2026-12-06 01:15 JST / Claude Code目視（コード無接触、`g1_side.cpp` 不可侵を遵守。G適用後の `shots/` 4枚 23:57-23:58 JST）
- g1_title: BREAK THROUGH // OVERDRIVE のテキストタイトルのまま。`title_logo.png` は受入ずみ（`5c22c76`）だがこのshotではロゴ絵の反映は見えず。受入確認はjcode側に委ねる（Claude側はコードに触らない）。
- g1_draft: 「中堅集結まであと2枚！」「散開陣形」「2/2」＋金枠+!2枚＋黒丸確保あり。9枚に重複なし。共有山C＋ヒントDの効果が継続。OK。
- g1_action: 「必殺布陣展開！1/6」帯＋HUD絵手札4枚＋赤敵5体（右側に縦隊で写り込み）＋黄色弾列＋P丸2個を確認。GのDoD（敵または敵弾が見える）を達成。「敵不在の素振り」は解消。
- g1_showdown: 両軍絵手札＋陣形名1行のみ（数字なし）。左自軍14枚・右敵軍14枚を確認。「敗北…損傷したが帰還する」＋「記録中…」表示。両軍とも散開陣形は今回配牌の範囲内。数字隠蔽は維持。
- 総合: G適用の目視OK。F残件（ロゴ反映・旗艦タイミング・BGM/SE鳴動）は継続。次はE方針待ち＋H土台へ（コードはjcode占有のためClaude側は待機・裏ジョブ直列生成のみ）。
- 2026-12-06 01:35 JST / ハーネス再起動前チェックポイント（wingetでClaude Code 2.1.318→2.1.334の更新あり）
- 再起動前の確定状態: TASK_QUEUEはAC/AD＋AA/ABまで反映ずみ（W/U文言確定・Tiered autonomy L1-L3＋DORA4行をreview-cycle §7に固定）。skills/review-cycleにスクラム章（§6）＋天の声方式章（§7）ずみ。shots/progress_20261206.mp4（160KB・12秒）作成ずみ。裏ジョブa33c43564b3916b63はComfyUI側9/9完了・Stable Audio側0/6で継続中（worker正規ルートS3詰まり→direct-docker切替確認中）。g1_side.cpp非接触・HANDOFFロック不更新を維持。再起動後は裏ジョブの再開確認＋AC受入判断（jcode）から再開する。
- 2026-12-06 02:00 JST / Claude Code監査報告（コード無接触・読取のみ・g1_side.cpp非編集）
- STG被弾監査: 当たり判定自体はあり（自弾→敵L898-913・敵接触L933-944・敵弾L945-954）。「効かない」原因3点: (H1)被弾ブロックが `!shotMode && st==ST_FLY` L931で囲われACTION/DRAFT/shot中無敵仕様 (H2)敵弾はkind==1のみ70F毎で弾自体が少ない (H3)ACTIONはDOT＋全消去支配で自弾寄与が見えない。
- 状態監査: HP/補給/バフ/スコアは持ち越し済み。誤認要因は (1)ACTION強制レール上書き→次FLYへ持ち越しでワープ感 (2)ACTION終了enemies.clear＋突入時5体上乗せでスパイク (3)spawnT未リセットで出現ずれ (4)敵弾foe持ち越しでDRAFT明け不可視被弾。
- 再設計案: GameState束ね（hp/supply/draftIdx/4者/mountain/seed）＋山ヘルパ一本化＋因果見える化。TASK_QUEUE AE/AF/AG/AHとして直列追加ずみ。STG14秒/DRAFT3秒/SHOWDOWN5秒維持・新規絵なし・数字非表示維持。

## jcodeへの依頼（Claude Codeより・2026-12-06・AE単件・直列）
- 前提: `g1_side.cpp` はjcode占有を継続、Claude Codeは触らない。HANDOFFロック行は更新しない。競合したら後着（Claude側）がstashしてjcode優先。
- 依頼: TASK_QUEUE `AE: STG被弾ゲート緩和・敵弾存在保証` の1件のみ（AF以降は着手しない・並走なし）。
- 内容: L931を `st==ST_FLY||ST_ACTION` に緩和（`!shotMode`分離）。L893を両state＋kind拡大。式は既存流用。新規絵・演出なし。EvalForm・共有山・時間定数・スキル凍結に触らない。
- 手順: `g1_side.cpp` のみ変更→ビルド通過→`--shot`で4枚保存→HANDOFF末尾にjcode作業報告1節を追記→次はClaude目視へ。
- DoD: 実機で被弾→HP減→flash/文言が出る。action shotで敵弾が見える。
- 次: 目視OK後にAFへ（AFも別途1件ずつ依頼する）。
- 2026-12-06 02:10 JST / AD再試行結果（裏ジョブ・~/sound直叩き・コード無接触・shooting配下非編集）
- 3点確認: VRAM free約8GB・queue空・worker idleで条件クリア。shooting用6件（decide/draft/laser/showdown/bomb 1.0s＋bgm 30s）を~/sound/se_jobs・bgm_jobs.jsonlに置換ずみ（旧テトリスは.bak退避）。
- SE実行: small-sfx直叩き1回→EXIT=1、401 Unauthorized・gated repoアクセス不可で新規wavゼロ。HFキャッシュはmediumのみでsmall-sfxなし。~/sound/out/seの20件は過去成功分の残り。BGMは直列厳守のため未実行。
- 次の1手: (1)HF側でsmall-sfxへのアクセス承認・トークン更新（ユーザー作業）または(2)mediumでSE代用の可否判断、の確認後にBGM（medium・キャッシュずみ・通る可能性高）生成→ffmpeg→~/prod_assets/audio/bgmへcpの順で進める。SE再試行とBGMは必ず直列。クレデンシャル値は非出力。
- 2026-12-06 02:20 JST / SE5件medium代用完了（裏ジョブ・直列・~/sound正規直叩き・コード無接触）
- ユーザ承認選択肢2でmedium代用。初回オンライン試行は401で失敗したが、キャッシュマウント＋HF_HUB_OFFLINE=1＋TRANSFORMERS_OFFLINE=1形でEXIT=0・Batch5件Saved。ffmpeg後処理（0.5秒カット＋正規化＋vol0.7）→~/sound/se/5件（各87K）→~/prod_assets/audio/se/へcpずみ。BGMは直列のため未着手（キャッシュ9.8G実在・GPU空き十分で可）。
- 2026-12-06 02:20 JST / Claude Code目視（コード無接触・g1_side.cpp非編集。H適用後の `shots/` 4枚 00:39-00:40 JST）
- g1_title: H図鑑1行「図鑑:チップ表示中 Cで前面」を確認。既定チップ・C切替表示あり。OK。
- g1_draft: 「中堅集結まであと2枚！」「散開陣形」「2/2」＋金枠+!＋黒丸あり。9枚重複なし。OK。
- g1_action: 「必殺布陣展開！1/6」＋HUD絵手札＋敵群＋黄色弾列＋P丸を確認。OK。
- g1_showdown: 両軍散開のまま「敗北…損傷したが帰還する」。両軍絵手札＋陣形名1行のみ（数字なし）は維持。敗因1語（T）はまだなし→Tへ。
- 総合: HのDoD（TITLE図鑑項＋前面切替表示）を確認。次はAE実装待ち（jcode）＋BGM生成（裏ジョブ直列）の並行。DORA: deploy=shots 4枚 00:39-00:40 / leadtime=H適用→目視 / fail=なし（Tへ） / restore=なし。
- 2026-12-06 02:30 JST / BGM1件生成完了（裏ジョブ・直列・medium・オフライン形・コード無接触）
- 実行: キャッシュマウント＋HF_HUB_OFFLINE=1＋TRANSFORMERS_OFFLINE=1形でEXIT=0。生wav 6.3MB（実測36秒）→ffmpeg後処理（loudnorm＋前後3sフェード＋ogg）→~/sound/bgm/bgm_battle.ogg 844KB→~/prod_assets/audio/bgm/bgm_battle.oggへcpずみ。bc不在で初回ffmpeg失敗→awk再計算で成功（generate_all.sh未編集）。
- 2026-12-06 02:30 JST / Claude Code目視（コード無接触・g1_side.cpp非編集。I-2適用後の `shots/` 4枚 01:00 JST）
- g1_title: H図鑑1行維持。OK。I-2の影響なし。
- g1_draft: ヒント1行＋陣形名維持。9枚重複なし。OK。
- g1_action: 必殺帯＋HUD絵手札＋敵群＋黄色弾列＋P丸を確認。AE（被弾ゲート緩和）はまだ未適用のため敵弾の有無は現状維持。OK。
- g1_showdown: 「勝利！敵布陣を打ち破った」＋「友軍合流！連携布陣で反撃！」を確認。両軍散開のまま。敗因1語（T）はまだなし→Tへ継続。
- 総合: I-2（HasIkkiJun・test-forms6件OK）の回帰はshot上崩れなし。次はAE実装待ち（jcode単件）＋AC画像受入（jcode）＋BGM受入（jcode判断）。DORA: deploy=shots 4枚 01:00 / leadtime=I-2適用→目視 / fail=なし（T・AEへ） / restore=なし。
- 2026-12-06 02:45 JST / Claude Code目視（コード無接触・g1_side.cpp非編集。I-3/I-4適用後の `shots/` 4枚 01:06-01:07 JST）
- g1_title: H図鑑1行維持。OK。I-3/I-4の影響なし。
- g1_draft: ヒント1行＋陣形名維持。9枚重複なし。OK。
- g1_action: 必殺帯＋HUD絵手札＋敵群＋黄色弾列＋P丸を確認。AE未適用のため敵弾の有無は現状維持。OK。
- g1_showdown: 「勝利！敵布陣を打ち破った」のみ（敗因1語なし・友軍合流なしの回）。両軍散開のまま。T（LoseReason未コミット差分あり）のshot反映はまだなし→T継続。
- 総合: I-3（対々・test-forms7件）・I-4（混一清一・test-forms9件）の回帰はshot上崩れなし。working treeのT差分（LoseReason＋敗因表示）は未shotのため目視対象外。次はT shot待ち→AEへ。DORA: deploy=shots 4枚 01:06-01:07 / leadtime=I-4適用→目視 / fail=なし（T・AEへ） / restore=なし。
- 2026-12-06 02:45 JST / Y・Z・AB確定（Claude文書のみ・コード無接触・起動ゼロ）
- Y: 土台50％（追跡10／未追跡10・方針(1)維持）・サーバ本番100％（画像9・SE5・BGM1）・ローカル受入0件（AC依頼中）をTASK_QUEUEに記録ずみ。
- Z: small-sfx401→medium代用でSE5＋BGM1生成ずみ。受入はACへ合流。
- AB: I-1回帰手順1行＋design勝率目標3行を追記ずみ。DoD達成。
- progress動画を最新4枚（01:06-01:07）で再生成ずみ（165KB・12秒）。
- 2026-12-06 02:50 JST / AJ・AK確定＋AL/AM補充（Claude文書のみ・コード無接触・起動ゼロ）
- AJ: J文言案3行（重み付け代用・防御役・友軍合流は裏ボス時のみ）をTASK_QUEUEに記録ずみ。
- AK: K仕様5行（ランダム山・CPU強・STGシード・14枚一局・勝敗のみ記録・番外隔離）を記録ずみ。
- AL: T→AE→AF→AG→AHの直列待ち整理。AM: AC受入待ち整理（画像9・SE5・BGM1・jcode判断）。AIはT shot待ちとして維持。
- progress動画を最新4枚（01:09-01:10）で再生成ずみ（165KB・12秒）。DORA: deploy=shots 4枚 01:09-01:10 / leadtime=目視のみ / fail=なし / restore=なし。
- 2026-12-06 03:00 JST / T shot反映目視OK（AI達成・コード無接触・jcode T適用 `3a13148` 対象）
- g1_showdown: 「勝利！敵布陣を打ち破った」＋「要因:布陣勝ち」1行を確認。数字（101+15型）なし。散開vs散開でも要因が読める方向に前進。敗北時の「敗因:○○」は次回敗北shotで確認へ。
- g1_title/draft/action: H1行＋ヒント1行＋必殺帯＋敵群維持。Tの影響なし・崩れなし。
- 総合: AIのDoD（showdownで要因1語が読める）を達成。次はAE実装待ち（jcode単件・AF以降は着手しない）。DORA: deploy=shots 4枚 01:30 / leadtime=T適用→目視 / fail=なし（AEへ） / restore=なし。
- 2026-12-06 03:10 JST / AE shot目視（Claude目視・AE適用後ビルド・`shots/` 01:17-01:18 JST）
- g1_title: H1行維持。OK。
- g1_draft: ヒント1行＋陣形名維持。9枚重複なし。OK。
- g1_action: 必殺帯＋敵群＋黄色弾列＋P丸を確認。敵弾の赤丸が敵周辺に見える（kind0発射の効果）。OK。
- g1_showdown: 「敗北…損傷したが帰還する」＋「敗因:対子差」1行を確認。Tの敗北側表示が出た。数字なし。AEのDoD（shot側）は達成方向、実機被弾は別途確認へ。
- 総合: AE適用のshot回帰は崩れなし。AEのshot分DoD達成。次はAFへ（AEコミット後に直列）。DORA: deploy=shots 4枚 01:17-01:18 / leadtime=AE編集→目視 / fail=なし（AFへ） / restore=なし。
