# 完成状況記録（completion-status）

- 記録日: 2026-12-15
- 記録者: jcode（completion-docs-audit レーン／文書レーン・poodle 後継）
- 対象: `C:\Users\mys05\project\shooting\shooting`
- 位置付け: 本書は完成判定の正本メモであり、コードの代替ではない。完了後に hash を追記する運用とし、未完了項目を完了扱いにしない。
- 最新 HEAD（origin/main）: 8cab165（M2）。系譜は 8cab165 M2 > edf4edc > 104666d Quality-B > 568850c M5 > 1212d38 > 440520d S2 > 7a94d7b story > c8cda86 Q-A > b35fdf1 S6 > 1e488f8 > eeaa052 > a1c5580 g3 > f871938 g1 > 2d1bdbc g2。本書の追記対象は 104666d まで（M2 は次回追記範囲）。

## 最新 HEAD 3本の実測記録（最終値確定済み）

記録は hash・実測値つきとし、出典レーンの実測を転記する。本レーンは隔離 worktree（status_wt、detached a1c5580）で origin/main 一致と系譜（2d1bdbc → f871938 → a1c5580）を確認した。src は編集していない。

g3 は最終検証レーン（kitten/cat）で同一 seed 連続2回・4枚ハッシュ完全一致、cutin 手札一致、LoadImageFromScreen 0件、test-forms ALL OK を確認済みであり、最終値確定済みとして記録する。下表の g3 数値は flamingo 実測と最終検証レーンの最終実測による。

| レーン | hash | 実測値（出典レーン実測） |
|---|---|---|
| g2 | 2d1bdbc | build 成功／shot 4枚 1280x720（seed 12345） |
| g1 | f871938 | build EXIT0／test-forms 17 ALL OK／shot 12／auto seed42: rescue=6, rescueStage2=3, stage2Seen=3, rescueRate=100.0%, clearAvgSec=269.59 |
| g3 | a1c5580 | build EXIT0／--shot --seed 42 で4枚 1280x720・2回ハッシュ完全一致（flamingo 実測）。最終検証（kitten/cat）でも同一 seed 連続2回で4枚ハッシュ完全一致・cutin 手札一致・LoadImageFromScreen 0件・test-forms ALL OK を確認済み（最終値確定済み） |
| g1 S6 | b35fdf1 | 隔離 worktree（status_qa_wt、detached c8cda86）で独立実測: build 成功（game_side Linking完了・エラーなし）／test-forms 17 ALL OK／shot seed42 12枚 1280x720（g1 台帳12枚）／auto seed42: rescue=6, rescueStage2=3, stage2Seen=3, rescueRate=100.0%, clearAvgSec=269.59。下記 Q-A と同一基点の実測であり、S6 単独の差分実測ではない（系譜上 S6=b35fdf1 → Q-A=c8cda86） |
| g1 Q-A（牌1行ソート） | c8cda86 | 上記と同一の隔離実測（build 成功／test-forms 17 ALL OK／shot seed42 12枚 1280x720／auto seed42 rescue=6 rescueRate=100.0% clearAvgSec=269.59）。本レーンの独立実測基点は c8cda86 |
| g1 story（midbattle＋配布形JSON） | 7a94d7b | chick 実測: build／test-forms／shot12／auto seed42 実測済み（出典レーン実測）。配布形 JSON 読み込み（exe 相対）を含む。本レーンの独立再実測基点は下記 M5（568850c）であり、本行は出典レーン実測の転記 |
| g1 S2 | 440520d | chick 実測の転記に加え、注記として「shot 10/12 で DEBRIEF 付近ハング、M5 で 12/12 再確認」を記録する。flyDur safety valve（XP 補填で DRAFT 発火）を含む。本レーンの独立再実測基点は下記 M5 |
| g1 M5 | 568850c | 隔離 worktree（status_m5_wt、detached 568850c）で独立再実測: build 成功（game_side Linking完了・エラーなし）／test-forms ALL OK（EXIT0）／shot seed42 12/12 1280x720（PNG寸法12枚とも確認・export失敗なし）／auto seed42: rescue=6, rescueStage2=3, stage2Seen=3, rescueRate=100.0%, clearAvgSec=261.20, ending B=3（fail=0, C=0, A=0, S=0）。coordinator 転記の chick 実測（build OK／test-forms ALL OK／shot 12/12／auto3 runs=3 rescue=6 rescueStage2=3 ending B=3）と一致 |
| g1 Quality-B | 104666d | chick 報告: build OK／test-forms ALL OK／shot 12/12／auto3 seed42 runs=3 rescue=6 rescueStage2=3 ending B=3。隔離 worktree（status_qb_wt、detached 104666d）で独立再実測し再実測一致を確認: build 成功（game_side Linking完了・エラーなし）／test-forms ALL OK（EXIT0）／shot seed42 12枚 1280x720（PNG寸法12枚とも確認・export失敗なし）／auto seed42: rescue=6, rescueStage2=3, stage2Seen=3, rescueRate=100.0%, clearAvgSec=261.20, ending B=3（fail=0, C=0, A=0, S=0）。不一致・差異なし。残件リスト（品質B2）: タイトル16px GRAY、HUD 18px GRAY、戦闘中設置雷16px、DISCARD 予測16px YELLOW |

## 完成定義

「最後まで遊べる」こととし、判定は次をすべて満たす場合に限る。

- 最後まで遊べる（TITLE から ENDING/GAMEOVER まで到達可能）
- キーボード完結（マウスなしで選択・決定・ポーズが可能）
- 日本語/テクスチャ表示が成立する（CWD 非依存の exe 相対解決。repo root / raylib_proto 以外の CWD でも正常）
- フォルダ一式配布（exe と assets が揃ったフォルダをそのまま渡せる）

上記を満たさない項目は「完成扱いにしない」。

## 監査完了分（要点 1行ずつ）

- g2監査（`docs/g2-completion-audit.md`、f2284e8）: 旧試作仕様 00〜05 に対する骨格はほぼ適合だが、現行正本（`design.md` 改訂版4＋§7、`docs/spec-jam-v0.1.md`）に g2 の定義が無いため判定軸は旧仕様に依り、未完成は「仕様と実装の細部不一致」「ビルド/shot台帳の現行不在」「FHD/フォント横断追随遅れ」の3系統。
- 入力監査: キーボード完結の可否とポーズ/DRAFT 矩形まわりの入力経路を確認する監査。結果は本書「進行中の完成必須」および「人間確認のみ」へ接続する（コード編集を伴わない読み取り監査）。
- 配布監査: フォルダ一式配布の成立条件（exe 相対解決、CWD 非依存、日本語/テクスチャ表示の 4 経路確認）を中心に確認する監査。JP-MOJIBAKE-1 の完了条件と連動する。
- 文書分類監査（completion-docs-audit）: docs 全体の未裁定・残件を完成阻害順（P0〜P5）に整理し、自律実装可（A）／人間裁定必須（B）／人間確認のみ（C）に分類した。GF 系の条件付き TODO は記録なしでは BLOCKED、DRAMA 8件は推奨既定で着地済みだが追認記録が未完、という非対称が要点。
- 文書監査 12項目分類（dolphin、分類 A/B/C/D）: #1 SG-4 合格ラインは集計定義是正が A、合格ライン自体は B／#2 GF-6 は実測 Stage1 95.0% で現行維持推奨（記録のみでクローズ可）／#3 RES-FHD-1 は推奨既定 B 確定／#4-5 DRAMA R1-R8 は推奨既定の承認記録が最短／#6 GF-2、#8 GF-8、#10 R4 松山再判定は B／#9 ASSET 再生成 R1-R13 はサーバー停止のため B（生成不可）だが完成範囲は「結線済み現行画像でプレイ可」を正として D へ切り分け可／#11 STG-9 は C／#12 HOLD 群は C。詳細は下記「統合分類」参照。
- g3 監査分類（flamingo、分類 B）: 敗北の有無（HP 制か1被弾死か）、自機移動の要否、ロックオン／QTE の要否、g3 --auto 合格ライン、デブリーフ相当を作るか、shot 目視判定はすべて人間裁定必須（B）。分類 A（ScreenSaveShot 化・seed・カーソル一本化・shot 再撮影）は a1c5580 として着地し、最終検証レーン（kitten/cat）でも最終実測を確認済み。分類 B は完成断定せず残件とする。

## 実装着地済み（前段までの実測つき完了）

次は実装完了として着地済みであり、証明済みゲートの範囲は「build OK / test-forms 17件 ALL OK / shot EXIT0 / --auto 3 --seed 42 決定的一致」を基本とする（各コミット記録の範囲に限る）。

- Step1-5 分割: drama 抽出（cd16d20）／forms 抽出（59cc3b2）／texdraw 抽出（fad03e1）／assets 抽出（8024d8d）／GameState 移行 Step5a〜5f（c724c35〜d715774）。単一ファイル肥大の解消が目的であり、挙動は維持。
- JP-MOJIBAKE-1: exe 相対解決（d7bf5f3）。repo root / raylib_proto / build_fresh2 / 外部 CWD（%TEMP%）の4経路で日本語・テクスチャ正常を確認。残存する JSON 由来の「?」は別チケット対象として分離。
- WPN 安定ID: 敵へ安定IDを付与し標識・追尾の index ずれを回避（8986625）。WPN-3A の標識 index ずれは残件注記として残る。
- SG-4 Part3: auto モードで被弾判定を有効化（ad2740e）。Part1/2.5 の auto 高速化・AI 配線・上限決着と合わせ、`--auto` の決定的再現をゲートとする。残件は Part3 ベースライン判定（--auto 100、REQ-120-07）と rescueUsed の stage 遷移リセット偏り。なお dolphin 分類 #1 のとおり、Stage3 100% が REQ-120-07 の 40〜60% を超過し rescue=174 の母数が不明で率換算ができない問題が残る（集計定義是正は下記 A、合格ライン自体は下記 B）。
- RES-FHD-1 Option B: 論理 1280x720 のまま拡大表示（597ba8d）。最終 A/B は人間裁定必須として本書下節に残す（B で実装完了、A 希望なら書直し）。
- FONT 96px 統一: g1 の縁取り＋96px 焼き込み＋BILINEAR を g2/g3 へ追随（4134845）。実マウス単発性は人間確認のみに残す。

証明済みゲートの限界: build/test-forms/shot/auto は CLI 側の証跡であり、FHD 実機判読・実マウス操作・shot 到達不可経路の実機確認は含まない（下節「人間確認のみ」）。g2/g3 の --auto／--test-forms 不在も「証明手段の不足」として残件に明記する（合格ライン裁定が前提のため即実装しない）。

## サーバー不要で進行中の完成必須（発令済み）

次はサーバー不要で進行中であり、完了後に本書へ hash を追記する。追記までは完了扱いにしない。

- g1 ポーズ／DRAFT 矩形: f871938／build EXIT0／test-forms 17 ALL OK／shot 12／auto seed42 rescue=6 rescueStage2=3 stage2Seen=3 rescueRate=100.0% clearAvgSec=269.59（実測を本書へ記録済み。SG-4 合格ライン自体は下記 B のまま残件）。
- g2 ビルド／shot／BGM-SE 結線: 2d1bdbc／build 成功／shot 4枚 1280x720 seed12345（実測を本書へ記録済み）。
- README 現行化: 39d3077（系譜上に存在。詳細な実測ゲートは本書の記録対象外）。
- g3 分類 A: a1c5580／build EXIT0／--shot --seed 42 で4枚 1280x720・2回ハッシュ完全一致、flamingo 実測。最終検証（kitten/cat）でも同一 seed 連続2回で4枚ハッシュ完全一致・cutin 手札一致・LoadImageFromScreen 0件・test-forms ALL OK を確認済み（最終値確定済み）。分類 B は残件。

## 統合分類（dolphin 12項目・A/B/C/D）

- A（裁定不要・即時）: SG-4 集計の定義是正（SUMMARY へ rescue 率の母数と stage 別 win 分母を追加）。サーバー不要で即時着手できる。
- B（人間裁定必須）: SG-4 合格ライン自体、GF-2、GF-8、R4 松山再判定、ASSET 再生成 R1-R13（サーバー停止のため現時点で生成不可と明記）。
- C（人間確認のみ）: STG-9、HOLD 群。
- D（完成範囲の切り分け）: ASSET 再生成 R1-R13 は、完成範囲を「結線済み現行画像でプレイ可」と定義して D へ切り分けることができる（再生成自体は生成不可のまま分離する）。
- 記録でクローズ可: GF-6 は実測 Stage1 95.0% で現行維持が推奨され、記録のみでクローズできる。RES-FHD-1 は推奨既定 B（論理拡大）で確定として扱う。DRAMA R1-R8 は推奨既定をそのまま承認する記録1件でクローズするのが最短。

## 人間裁定必須（自律で決めない）

自律で決めると正本違反になるため、人間の裁定記録があるまで着手しない。TASK_QUEUE の GF 系は「裁定記録が無ければ BLOCKED」仕様である。

- V2-a 最終形（矛盾2 A/B）と V2（流局回数N）、V3（結果コード・同点最終扱い）、V4（やり直し導線）: `docs/design-concept-align.md` §5。現行指示は「片方に決めず A/B 両論併記」であり、CA-3 のカウンタ配線までは自律可だが最終形・既定値は裁定必須。
- GF-6: Stage1 勝率 90%（REQ-120-07）と 1被弾死（REQ-050-01）のどちらを緩めるか。
- GF-8: STG 時間枠と XP20／上限6回／1周5〜7分の一体裁定（20〜25秒延長＋回数削減か、STG 中スロー発火か）。
- GF-2 開示例外: ボス気配の常時表示（U12 非開示原則の例外化）の可否と閾値。
- GF-3B 秒数＋既定値表改訂: ST_ACTION 秒数の変更は `docs/ops-autonomy.md` 既定値表の同時改訂を必須とする。
- RES-FHD-1 最終 A/B: Option B（論理拡大）で実装完了済みだが、ネイティブ再設計 Option A へ切り替えるか否かの最終裁定。
- R2 敗北 JSON 新設可否: 敗北用台本の新設は物語正本への追記を伴うため裁定必須。現行は勝利時のみ JSON、敗北はハードコード維持。
- R6 昇格＋cg スキーマ拡張: 未登録アセットの実在マップへの昇格時期・品質基準と、cg_* カテゴリ新設（スキーマ拡張）の是非。HANDOFF で再生成推奨の2件（`cg_ending_starsea`、`boss_central_persona`）を含む。
- V5／V7 数値投入: V5 は救済 -30 の適用タイミング（即時か次ステージ開始時か）、V7 は 1・9 の角度偏りの実数と「外れ時」判定範囲。配線・検証回帰は自律可だが値投入は裁定後。
- SG-4 合格ライン自体（dolphin #1 の B 部分）: Stage3 100% が REQ-120-07 の 40〜60% を超過する問題の合格ライン設定。集計定義是正（A）とは分離し、ライン自体は裁定必須。f871938 の auto seed42 実測（rescueRate=100.0% 等）は集計値の記録であり、合格ラインの確定や完成断定ではない。
- ASSET 再生成 R1-R13（dolphin #9 の B 部分）: サーバー停止のため現時点で生成不可。完成範囲を「結線済み現行画像でプレイ可」とする D への切り分け可否も裁定事項。
- R4 松山再判定（dolphin #10）: 松山側の再判定結果の採否は裁定必須（B）。
- GF-2（dolphin #6）、GF-8（dolphin #8）: 上記 GF-2/GF-8 と同一の裁定事項であり、重複して数えない。
- g3 仕様（flamingo 分類 B）: 敗北の有無（HP 制か1被弾死か）、自機移動の要否、ロックオン／QTE の要否、g3 --auto 合格ライン、デブリーフ相当を作るか、shot 目視判定。いずれも自律で決めない。

- S3／M1: S3（STG のみ例外決着、REQ-040-06）を含む当該項目群は人間裁定必須として残件とする。M1 も含め裁定記録があるまで完成断定せず、完成扱いにしない。
- DRAMA R1-R8 等: 推奨既定で着地した部分があっても、追認記録が完了するまで残件として明記し、完成断定しない。

補足（裁定未記録でも推奨既定で着地済み）: DRAMA の R1（送り粒度）／R3（背景割当）／R4（midbattle は検証のみ）／R5（STORY 同一化）／R7（rival 表示）／R8（speech 書式）は推奨案で実装着地済みである。完了扱いの前に「推奨既定の追認記録」を1括で行うのが最短であり、未記録のまま完了とみなさない。

## 人間確認のみ

作業完了後も人間の目視・実機確認が残る項目。CLI ゲートでは代替しない。

- 実マウス単発性: クリック確定の単発発火（重なり抑制の実機確認）。
- FHD 実機判読: 1920x1080 窓でのガイド行・ラベル・見出しの判読とクリック選択のずれ確認。
- shot 到達不可経路の実機確認: AW-3/AW-4、STG9 抽選・WPN-3A〜D など shot（stageNo=1）では到達できない経路の実機確認。コード経路証拠のみでは完了扱いにしない。STG-9（dolphin #11）と HOLD 群（dolphin #12）は分類 C（人間確認のみ）として扱う。

## 残件として分離するもの（完成扱いにしない）

次は完成定義から分離して残件として扱い、完成扱いにしない。

- g2 旧仕様の 3D 化: 現行正本に定義が無い旧試作仕様の拡張であり、完成必須からは分離する。
- g2 カード別演出: 同上。旧試作仕様の細部であり、完成必須からは分離する。
- g2 危機ギミック: 同上。旧試作仕様の細部であり、完成必須からは分離する。
- `.gitignore` への HOLD 群追加: HOLD 未追跡群を ignore へ追加する作業は本件の完成判定から分離する。HOLD 群自体は dolphin #12 で分類 C（人間確認のみ）であり、追加作業の要否も含め完成扱いにしない。
- g2/g3 の証明手段不足: g2/g3 に --auto／--test-forms が無いことは「証明手段の不足」として残件に残す。合格ライン裁定（g3 --auto 合格ライン含む）が前提のため即実装しない。なお g3 の shot 4枚（1280x720・2回ハッシュ一致）は a1c5580 の flamingo 実測と最終検証（kitten/cat）の最終実測で確定済みである。
- g1_gameover.png 未生成の留保（568850c 隔離検証・cat）: shot seed42 の12枚は ending 到達の12種（title/story/story2/story3/debrief/draft/action/bossstg/discard1/discard2/special/ending）であり g1_gameover.png は未生成。撮影コードは raylib_proto/src/g1_side.cpp:1946（ST_GAMEOVER→ScreenSaveShot）に存在するが、seed42 shot 経路では ENDING 到達で break し GAMEOVER に到達しなかったため。GAMEOVER 経路の目視確認は残件とし完成断定しない。
- B棚卸し10項目（bug、要約転記）: (1) S1 は ACTION 廃止／演出形化の別系統であり現行仕様への直接適用は B。(2) S4 は ending/gameover 着地済みで欠落3名のみ B。(3) M1 は表示着地済みで fx 適用のみ B。(4) M4 は dodgeT/cmdStock/共鳴/背後敵の4種固有挙動が B。(5) DRAMA は推奨既定着地で裁定記録が B（地の文3件は正本に定義なし）。(6) g3 分類 B。(7) V/GF/G2 群は B。(8) M2/M3 は数値部分のみ B。(9) SG-4 合格ライン等は既存 B のまま。(10) 品質B2残件（タイトル16px GRAY、HUD 18px GRAY、戦闘中設置雷16px、DISCARD 予測16px YELLOW）は B8cab165 以降の追記範囲に残す。各項目の file:line 根拠は bug 棚卸し報告を正とし、本書では要約のみを残す（既存の残件明記と矛盾しない範囲）。

## HOLD 未追跡群への非接触

HOLD 未追跡群には接触しない。本書作成にあたってコード編集は行わず、ステージ対象は本書（`docs/completion-status.md`）のみとする。未追跡ファイルの追加・削除・移動を行わない。

## hash 追記欄（3本実測つき／最終値確定済み）

- g1: f871938／build EXIT0／test-forms 17 ALL OK／shot 12／auto seed42 rescue=6 rescueStage2=3 stage2Seen=3 rescueRate=100.0% clearAvgSec=269.59
- g2: 2d1bdbc／build 成功／shot 4枚 1280x720 seed12345
- README 現行化: 39d3077
- g3: a1c5580／build EXIT0／--shot --seed 42 で4枚 1280x720・2回ハッシュ完全一致（flamingo 実測）。最終検証（kitten/cat）でも同一 seed 連続2回で4枚ハッシュ完全一致・cutin 手札一致・LoadImageFromScreen 0件・test-forms ALL OK を確認済み（最終値確定済み）。
- g1 S6: b35fdf1／隔離実測（基点 c8cda86）build 成功／test-forms 17 ALL OK／shot seed42 12枚 1280x720／auto seed42 rescue=6 rescueRate=100.0% clearAvgSec=269.59（Q-A と同一基点の実測。S6 単独差分ではない）
- g1 Q-A（牌1行ソート）: c8cda86／隔離実測 build 成功／test-forms 17 ALL OK／shot seed42 12枚 1280x720／auto seed42 rescue=6 rescueRate=100.0% clearAvgSec=269.59
- g1 story: 7a94d7b／chick 実測 build／test-forms／shot12／auto seed42 実測済み（midbattle＋配布形JSON）。本レーンの独立再実測基点は M5（568850c）
- g1 S2: 440520d／chick 実測の転記。注記「shot 10/12 で DEBRIEF 付近ハング、M5 で 12/12 再確認」。本レーンの独立再実測基点は M5（568850c）
- g1 M5: 568850c／隔離再実測 build 成功／test-forms ALL OK（EXIT0）／shot seed42 12/12 1280x720／auto seed42 rescue=6 rescueStage2=3 stage2Seen=3 rescueRate=100.0% clearAvgSec=261.20 ending B=3（fail=0）。cat 隔離検証では build EXIT0 75.3s・test-forms 17件 ALL OK・shot 12枚1280x720・auto SUMMARY原文（runs=3 rescue=6 rescueStage2=3 stage2Seen=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=261.20 ending fail=0 B=3 C=0 A=0 S=0）を確認。留保: g1_gameover.png は未生成（撮影コード raylib_proto/src/g1_side.cpp:1946 に存在、seed42経路では到達せず）
- g1 Quality-B: 104666d／chick報告 build OK／test-forms ALL OK／shot 12/12／auto3 seed42 runs=3 rescue=6 rescueStage2=3 ending B=3。隔離再実測一致（build成功／test-forms ALL OK／shot12枚1280x720／auto seed42 rescue=6 rescueRate100.0% clearAvgSec261.20 ending B=3）。差異なし。残件（品質B2）: タイトル16px GRAY、HUD 18px GRAY、戦闘中設置雷16px、DISCARD予測16px YELLOW
- g1 M2 CA-6: 8cab165f9fe83253bb13c7ca63d3dd450673955b（親 edf4edc、raylib_proto/src/g1_side.cpp のみ +54/-17）。共通式 score=3P+2S+1C をボス→第三→味方の順に各2枚逐次選択、配分 2/2/2/2/1・HP減算・表示色分けは不変。Stage1 は候補あれば1/3優先（数値は正本になく分類B留保）、同点は固定シード rng で決定。cow 差分判定完了（confirmDraft 内のみ、補給消費・配分維持）。cat 隔離検証: build EXIT0、test-forms 17 ALL OK、shot 12枚1280x720、auto SUMMARY runs=3 stage1-3 win=3 ending fail=1 B=2 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=1 boss=0 clearAvgSec=297.54、2回一致。本レーン隔離再実測（基点 36c3c08）: build 成功（game_side.exe リンク完了、exe SHA256 D4AB23E372EE3830B9289ECD62474F01B01DF03FA805DD63754B3CD0DA119B01）／test-forms ALL OK／shot seed42 12枚1280x720／auto seed42 rescue=6 rescueStage2=3 rescueRate=100.0% clearAvgSec=297.54 ending fail=1 B=2。cat 報告と一致。
- g1 CA-5: 36c3c089fb05d89599a50c86d85ae3d5ef7cb28f（親 60201c9、raylib_proto/src/forms.cpp／forms.hpp／g1_side.cpp +23/-2）。SoloGroups 純粋関数で刻子・順子（紅蒼碧のみ、指令色は刻子のみ）に金枠表示。表示4箇所（ST_SPECIAL 勝者/敗者、ST_DRAFT 下部、ST_DISCARD 琥珀枠）のみ、EvalForm 本体不変、rng 消費なし。cow 判定完了。cat 隔離検証: 8cab165 と同値、表示のみ不変を確認。本レーン再実測は上記 M2 CA-6 と同値（基点 36c3c08 で実測、表示のみ不変と一致）。
- M2 数値 B 留保の残件: Stage1「たまに」頻度1/3、候補条件 cpuBase>=2、同点シード刻み方（一様性は正本要求なし）は分類Bとして残件明記。SG-4 合格ライン等の既存B項目は維持し完成断定なし。
- g1 M3: 0647610（親 36c3c08、raylib_proto/src/g1_side.cpp のみ +11/-1）。endDiscardCycle のボス捨て選択のみ、Stage>=2 で EvalForm(HandAfterDiscard) 最小化、同点は最初 index、rng 不使用。Stage1 は現行ランダム捨て維持。捨て後のドロー・三核強制・勝敗判定・補給消費・配分・表示は不変。実測 SUMMARY（cow判定・cat検証完了受理済み）: fail=0 B=3 death supply=0 clearAvgSec=345.91、build EXIT0、test-forms 17件 ALL OK、shot 12枚1280x720、auto×2同一。本レーン隔離再実測（基点 195bbca）: 上記と一致（詳細は M4-A の行を参照）。
- g1 L1: 46ec4c1（親 84da937、raylib_proto/src/g1_side.cpp +3/-9、raylib_proto/src/gamestate.hpp -2）。死にコード7変数除去（skillOne／rerollStock／skillFreeze／skillCall／skillWall、freezeT／barrierStock）。killCount／skillFull／dodgeT／cmdStock は保持。挙動不変。実測は M3 と完全一致 SUMMARY（cow判定・cat検証完了受理済み）。本レーン隔離再実測（基点 195bbca）: 上記と一致。
- g1 M4-A: 195bbca（親 46ec4c1、raylib_proto/src/g1_side.cpp +10/-19、raylib_proto/src/gamestate.hpp +1/-2）。A1 atkBoost 撤去と主砲一本化（基本2発＋手牌6枚以上の3発目＋紅5所持で速度+100、FLY/BOSS両側）、reds>=2 連動は残置し文言から「攻撃強化！」除去。A2 shieldT 撤去、litG[4] は shieldCharges>0 から導出、litG[1] は紅1種以上所持から導出、被弾判定非接触。A3 背後敵 slot 読み替えのみ（rng消費2回維持、分布同一、slot0=kind0/hp1、slot1=kind2/hp2、slot2=kind1/hp3、ランサー/キャリア分離は分類Bで未実装と明記）。dodgeT/cmdStock は据置（人間裁定必須のまま）。cow判定・cat検証完了受理済み。実測 SUMMARY は L1 時点と完全一致: fail=0 B=3 supply=0 clearAvgSec=345.91（auto 経路では extra が結果に影響せず背後分布も同一のため。手動プレイ火力変化は別問題として cow note を記録: 手動プレイでは火力が変わるため auto 一致をもって手動挙動不変とはしない）。本レーン隔離再実測（基点 195bbca、実測対象 hash を固定）: build 成功（game_side.exe リンク完了、exe SHA256 CC66AC202401BD6C7270E7DDCEC06E9D6F133EFFD79FC528568C8D3333472935）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1948 存在、seed42経路では到達せず）／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。chick/cat 報告と一致。
- g1 S1（A準備のみ）: 変更なし・commit なし。現行 ST_ACTION は既に actionDur=1.0f（raylib_proto/src/g1_side.cpp:321）で演出形として成立し追加余地なしと判定。将来廃止時の所在: enum raylib_proto/src/gamestate.hpp:7、遷移 raylib_proto/src/g1_side.cpp:961（ST_ACTION への遷移）／980（ST_ACTION ハンドラ入口）、ハンドラ :980-:1018 前後（時間経路 :963/:1018）、描画 :1534／:1540、shot撮影 :1941、共有STG判定 :1244／:1256／:1312／:1400。enum 撤去本体は人間裁定必須のまま（本欄は所在記録のみで完成断定なし）。
- 人間裁定必須項目は完成断定せず残件として明記: S1 enum撤去本体、M4 の dodgeT/cmdStock 据置可否・共鳴全体・背後敵固有挙動、SG-4合格ライン、DRAMA R1-R8 等。
- g1 Quality-C: 27c3221（raylib_proto/src/g1_side.cpp +8/-3。DramaDrawLines narration へ暗帯 {y-6,h32,{0,0,0,150}}、MeasureTextEx 幅測定、帯→文字順／story fallback LIGHTGRAY 2行へ帯 page1 W/2-230,y304,460x28、page2 W/2-210,y304,420x28／debrief LoseReflect 帯は条件 !showWin&&battleResult==2 内のみ／補給行帯 W/2-80,316,160x28。draft 補給行 y653/657→660/664 でガイド帯上端・黄線 y650 をクリア、C1帯は TexSolid(W/2-110,660,220,30)・テキスト y664、ガイド行 y682 不変。表示のみ、判定/rng/データ不変）。cow判定・cat隔離検証完了受理済み。cat検証: build EXIT0／test-forms 17件 ALL OK／shot 12枚1280x720（draft補給行は帯内収納、story2/story3/debrief narration帯で判読可、title hash不変）／auto×2 が M4-A 期待原文と完全一致 clearAvgSec=345.91。
- g1 C3: 77521c1（raylib_proto/src/jp.hpp +9）。jp::Load の実行時 LoadFontEx(96) 前提で、旧 Codepoints は src 走査のみだったため JSON 内文字（U+6C88 沈 等）が欠落。是正は src 走査後に stage1/2/3.json+assets.json を DramaReadText と同候補から scanFile 収集。描画ロジック・文言・fallback・Load(96) 不変、g1_side.cpp 非接触。
- g1 C3b: b7ab223（親 9e60845、raylib_proto/src/jp.hpp +1/-1）。cow 指摘の収集候補限定（"" 形・../ 形を欠く）を補完。dramaDirs へ "" と "../" を追加し DramaReadText の edirs 5件 {drama/,../docs/drama/,../drama/,"","../"} と完全一致。scanFile の FileExists ガードと sort+unique で副作用なし、既存候補の回帰なし。cow判定・cat隔離検証・chipmunk再判定すべて完了受理済み。cat検証: configure/build EXIT0（game_side.exe SHA256 81D0BB68…、2488641B）／test-forms 17件 ALL OK／shot 12枚1280x720 で g1_debrief.png「旗艦は沈み、」の沈が正字確認（gameover 未生成の留保継続）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。chipmunk再判定（読み取り専用 QA、b7ab223 12枚）: 残件3件すべて解消（draft 補給行の黄線競合解消、LIGHTGRAY 3系統の暗帯判読可、「沈」正字）。12枚全体で文字化け・崩れなし。タイトル16px GRAY・HUD 18px GRAY・DISCARD予測16px は変化なし記録のみ。本レーン隔離再実測（基点 b7ab223、実測対象 hash を固定）: build 成功（game_side.exe リンク完了、exe SHA256 6EF82E107B955AD86311590FFF63D70778C3A23D904C64CFFCE1E1BA3752620E）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1953 存在、seed42 経路では ENDING 到達 break で未到達）／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致。
- 留保（chipmunk 新規報告）: bossstg 下部2行目「ライバル：…」が暗帯外・黄色小文字「決定で閉じる」と重なる観察。崩れ・化けではなく配置重なり。対処要否は未確定（sloth 判断中）。今回の品質C残件3件の範囲外。g1_gameover.png は seed42 shot 経路で未生成（撮影コード存在、ENDING 到達 break で未到達）の既知留保を維持。人間裁定必須項目（S1 enum撤去本体、M4 dodgeT/cmdStock 据置、DRAMA R1-R8 等）は従来どおり残件明記。完成断定なし。
- g1 Quality-D: 4d50fbd（親 b7ab223、raylib_proto/src/g1_side.cpp +3/-3）。chipmunk再判定（b7ab223 12枚）で新規観察された bossstg 下部2行目「ライバル：…」が暗帯外・黄色小文字「決定で閉じる」と重なる配置重畳への最小是正（表示のみ）。midbattle 帯の高さ140→160（TexSolid(0,520,W,140)→(0,520,W,160)、y520-680）、DramaDrawLines 開始588→552・行間34→28（3行552/580/608）、「決定で閉じる」y630→654。narration 帯ロジック（MeasureTextEx 幅帯 {0,0,0,150} h32）・文言・JSON・遷移（midbattleShown 3.0秒/決定閉じ）・auto 無効化は不変。他呼び出し側（story 280/34、debrief 212/34）も不変。cow判定・cat隔離検証完了受理済み。cow判定: diff は表示配置3行のみで判定・遷移・rng・JSON・文言は非接触。3行目 y608 は帯下端680内・ガイド y654 と非重なり（3行目帯下端634から20px以上）。帯下端680 とガイド帯 y653 の重なりは midbattle が ST_BOSS 表示中のみで同時表示が起きないため構造上干渉なし。narration 帯ロジック不変。cat検証: configure/build EXIT0（game_side.exe SHA256 1B335732…、2488641B）／test-forms 17件 ALL OK／shot 12枚1280x720（g1_bossstg.png で地の文3行が帯内に収まり「決定で閉じる」と非重なり・下部HUD/guide 非干渉を確認、他11枚の崩れ・文字化けなし、gameover 未生成は従来どおり）／auto×2 が M4-A 期待原文と完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 4d50fbd、実測対象 hash を固定）: build 成功（game_side.exe リンク完了、exe SHA256 7BFBDE3ECCCED5781A485EAD2A2E0BDB6A37955368F014CE71CE5532D40364E1）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1953 存在、seed42 経路では ENDING 到達 break で未到達）・g1_bossstg.png 目視で3行収納と非重なりを確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致。
- 留保更新（chipmunk 新規報告の解消）: bossstg 下部2行目「ライバル：…」と黄色小文字「決定で閉じる」の配置重畳は品質D（4d50fbd）で是正済み（1c1dfb5 で留保として記録した「対処要否は sloth 判断中」は本行で解消へ更新）。g1_gameover.png は seed42 shot 経路で未生成（撮影コード存在、ENDING 到達 break で未到達）の既知留保を維持。人間裁定必須項目（S1 enum撤去本体、M4 dodgeT/cmdStock 据置、DRAMA R1-R8 等）は従来どおり残件明記。完成断定なし。
- g1 AW-7 vignette: bbe7db9（親 6d96ff8、raylib_proto/src/assets.hpp／assets.cpp／g1_side.cpp の3ファイル +8行）。vignette.png を既存 assets パターンでロードし、全状態描画の最終段（pause 帯の後・ScreenEndDraw 前・shot 撮影前）で元画像のまま重ねる。screen.cpp 非接触、判定ロジック・rng・入力・遷移は非接触。表現演出のみで完成定義の判定は不変。cow判定受理済み（差分範囲・既存パターン整合・解放完全性・描画位置・AW-7条件適合を確認）。cat隔離検証: build EXIT0（exe SHA256 6D23FFBF...、2489415B）／test-forms 17件 ALL OK／shot 12枚1280x720（bossstg 地の文3行＋「決定で閉じる」が帯内で塞がれず、draft 盤面・補給行・ガイド行判読可、debrief narration 帯3行と沈の正字確認。vignette は四隅の減光として帯文字を塞いでいない）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 bbe7db9）: build 成功（game_side.exe リンク完了、exe SHA256 14E9A0D047862B545A8461B537D0DA46C9A206A847E31CEF5CCCEBEFB676B96A）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1954 存在、seed42 経路では ENDING 到達 break で未到達）・g1_bossstg.png 目視で四隅の減光と地の文3行・「決定で閉じる」の非遮蔽を確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致。
- 留保: g1_gameover.png 未生成の留保継続。人間裁定必須項目は従来どおり残件明記し完成断定なし。
- g1 JSON口昇格（項目1・2）: 354c86d1e568d8f069661aa5f88a9066b23e09a9（親 6d2683f、docs/drama/assets.json と raylib_proto/src/g1_side.cpp の2ファイル +21/-23）。rina serious／rival smile の expressions と bg_void_core の backgrounds を todo から実在マップ（exists=true・実パス）へ昇格し、DramaFaceTex／DramaBgTex へ対応分岐を追加。stage JSON の expr/bg は差し替えなしのため現行 JSON からは未使用で見た目不変（準備のみ）。判定・rng・入力・遷移は非接触。cow判定受理済み（差分範囲・既存分岐の挙動不変と fallback 保持・assets.json 昇格の整合・DramaDrawChars threading の副作用なしを確認）。cat隔離検証: build EXIT0（exe SHA256 E7B5E4C5...、2490959B）／test-forms 17件 ALL OK／shot 12枚1280x720（story/debrief の顔・背景は従来と同一、narration 帯判読可、沈の正字、draft 盤面・補給行・ガイド行判読可、vignette 四隅減光で文字を塞がない）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 354c86d）: build 成功（game_side.exe リンク完了、exe SHA256 89564335A44DC6476A68346277987FABF49AF3DA15C514FB377BC7CF4D3B4EA9）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1957 存在、seed42 経路では ENDING 到達 break で未到達）／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致。
- 分類の留保: 将来 stage JSON 側で serious/smile/bg_void_core を使う判断は別途 B/C。項目3 Pillow置換の完了カウント（再生成13件に数えるか）も C として分離。人間裁定必須項目は従来どおり残件明記し完成断定なし。g1_gameover.png 未生成の留保継続。
- g1 R11/R12 select_frame Pillow是正: 69403730c420c1a976a339dc4788cab7f64e2180（親 fc0bfb1、PNG2件のみ・コード変更なし）。select_frame_v2.png（165302B）と select_frame_w_v2.png（183374B）を Pillow で是正（512x384 RGBA維持、透明/半透明画素のフリンジ除去・alpha 軟閾値・3x3 median 除塵）。装飾意匠・色・太さの意図は不変。完了カウントは「再生成13件」へ数えず別枠 C として記録（R11/R12 の正本エントリは ComfyUI 再生成を要求するまま残件）。cow判定受理済み（差分は PNG2件のみ、512x384 RGBA 仕様と TexFrame 200x120 条件に整合＝現行経路では large TexFrame 未到達で shot には現れない構造、Pillow 是正が再生成の代替でないこと、別枠 C カウントの妥当性を確認。w_v2 の magentaish 216px は不変で記録として残す）。cat隔離検証: build EXIT0（exe SHA256 E89D4ABA...、2490959B）／test-forms 17件 ALL OK／shot 12枚1280x720（品質判定: 是正成立。discard1 の大枠金の選択枠が正しく表示されフリンジ斑が目立たず意匠・色・太さは従来どおり、draft の best/cur は小 TexSolid 枠で従来どおり、debrief の narration 帯と沈の正字・vignette を塞がないことを確認。新規問題なし）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 6940373）: build 成功（game_side.exe リンク完了、exe SHA256 41A12222F8881180F398CCCBB4F9355FC884AB58D69729C8BA9B2FFBBEA1F1A7）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1957 存在、seed42 経路では ENDING 到達 break で未到達）・g1_discard1.png 目視で大枠金の選択枠が clean に表示されることを確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致。
- 留保: g1_gameover.png 未生成の留保継続。人間裁定必須項目（S4/S1/M4/DRAMA R1-R8 等）は従来どおり残件明記し完成断定なし。
- g1 R5/R6 bullet Pillow是正: 460881eb2a735fe56ece9cb48217ee8cec6b1e34（親 dd8a4c7、PNG2件のみ・コード変更なし）。bullet_foe_v2.png（100422B、256x256: 隅汚れ除去・透明黒十字穴充填・半透明暗残留除去・フリンジ是正で単一発光球）と bullet_self_v2.png（1010B、64x64: alpha閾値化と半透明暗残留除去のみ）。形状・色の意図は不変。完了カウントは「再生成13件」へ数えず別枠 C として記録（R5/R6 の正本エントリは ComfyUI 再生成を要求するまま残件）。cow判定受理済み（差分は PNG2件のみ、256x256／64x64 RGBA 仕様維持と 16x22 描画、透明黒穴充填（旧3961px→新0px）が既存発光色の補完で意匠変更でないこと、別枠 C カウントの妥当性を確認。R5 のギザギザ／黒縁・マゼンタ残存は完全解消でないため残件として記録）。cat隔離検証: build EXIT0（exe SHA256 3B3838A8...、2490959B）／test-forms 17件 ALL OK／shot 12枚1280x720（品質判定: 是正成立。action で敵弾が単一のコンパクトな発光球として清浄表示され隅汚れ・透明黒十字穴・半透明残留なし、自機ボルトも整列、bossstg 帯3行・debrief 沈の正字・vignette・選択枠・ガイド行・補給行は従来どおり。新規問題なし）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 460881e）: build 成功（game_side.exe リンク完了、exe SHA256 5c35ab61a9e6657d7dc199a8746ae89eb9679bdf9e1c894b56e17a12bbedcb1a）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1957 存在、seed42 経路では ENDING 到達 break で未到達）・g1_action.png 目視で敵弾が単一発光球・十字穴／隅汚れなし、自機ボルト整列を確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致（exe SHAのみ隔離ビルド差分）。
- 留保: g1_gameover.png 未生成の留保継続。人間裁定必須項目（S4/S1/M4/DRAMA R1-R8 等）は従来どおり残件明記し完成断定なし。R5 のギザギザ／黒縁・マゼンタ残存は残件として記録。
- g1 R10 hp_bar Pillow是正: e257678446876be22eb4d0a76edeab5b5db8c89e（親 40d5a48、PNG1件のみ・コード変更なし）。hp_bar_v2.png 512x39、22722B→344B。旧は ctype2 RGB（緑パイプ relief、greenish 19549px）→新は ctype6 RGBA グレースケール輝度帯（greenish 0px、grayish 19968px、全画素不透明・寸法／形状不変）として再符号化。完了カウントは「再生成13件」へ数えず別枠 C として記録（正本 R10 エントリは ComfyUI 再生成を要求するまま残件）。cow判定受理済み（差分は PNG1件のみ・512x39維持・0 insertions/deletions。mode変化（RGB→RGBA）は全画素不透明のため alpha=255 追加のみで見た目不変（ロード経路 g1_side.cpp:256／描画 :1443・:1472 RED、:1571 WHITE 共に不変）。正本所見「緑発光充填として読めない」については緑意図を捨て赤帯／銀帯として成立する形への置換であり、tint の性質による記録事項として残す（欠陥扱いしない））。cat隔離検証: build EXIT0（exe SHA256 A740380B...、2490959B）／test-forms 17件 ALL OK／shot 12枚1280x720（品質判定: 是正成立。action で自機バー銀帯・敵バー赤グラデ帯が視認できフリンジ斑なし、bossstg 帯3行・debrief 沈の正字・vignette も従来どおり。新規問題なし）／auto×2 完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 e257678）: build 成功（game_side.exe リンク完了、exe SHA256 622fdea26db8acc749b83f3ee5ae523299eb2d7e14a63a90d13bbc1e73f0094c）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1957 存在、seed42 経路では ENDING 到達 break で未到達）・g1_action.png 目視で自機バー銀帯・敵バー赤帯が視認できフリンジ斑なしを確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致（exe SHAのみ隔離ビルド差分）。
- 留保: g1_gameover.png 未生成の留保継続。人間裁定必須項目（S4/S1/M4/DRAMA R1-R8 等）は従来どおり残件明記し完成断定なし。
- g1 R13 se_showdown 1.5秒化: 6d2d766469671c4e913d1782763c2cbb30dee7b9（親 45ee4a3、音声1件のみ・コード変更なし）。se_showdown.wav 前 44100Hz/2ch/16bit/22050f=0.500秒/88278B/peak20449 → 後 44100Hz/2ch/16bit/66150f=1.500秒/264644B/peak15125（クリッピングなし）。現行レシピ（520Hzスライド＋260Hz、exp包絡）を Python 標準ライブラリ（wave+math+struct）で 44100Hz 再合成しジェスチャを時間3倍に伸張、20msフェードイン／200msフェードアウト、ステレオは L=トーン／R=3ms Haas遅延。完了カウントは「再生成13件」へ数えず別枠 C として記録（正本 R13 エントリは Stable Audio 再生成を要求するまま残件。ただし持続時間1.5秒は正本所見の不一致を解消）。cow判定受理済み（差分は WAV1件のみ・形式維持。持続時間1.5秒は正本プロンプト「1.5 seconds」と一致するが音色要求（rising synth swell and impact chord）とは異なるため別枠 C が妥当。再生経路（assets.cpp:237 loadSe、発令 g1_side.cpp:652/:1039 PlaySound）は既存のまま）。cat隔離検証: 判定「是正成立」。build EXIT0（exe SHA256 1AA5ADEA...、2490959B）／test-forms 17件 ALL OK／WAV実測 rate44100/ch2/16bit/66150f/1.5秒/peak15125/clipped0／shot 12枚1280x720（画面無変化を確認。bossstg 帯3行・決定で閉じる・debrief 沈の正字・vignette 従来どおり）／auto×2 逐語一致 fail=0 B=3 supply=0 clearAvgSec=345.91。本レーン隔離再実測（基点 6d2d766）: WAV 独立実測 rate44100/ch2/16bit/66150f/1.5秒/264644B/peak15125/clipped0（cat 報告と一致）／build 成功（game_side.exe リンク完了、exe SHA256 f9a0dda4af561aa7b2f991c98c0b6b82fd9b20ceb5f7b4a406b26a3af337d1ca）／test-forms 17 ALL OK／shot seed42 12枚1280x720・g1_gameover.png 未生成（撮影コード raylib_proto/src/g1_side.cpp:1957 存在、seed42 経路では ENDING 到達 break で未到達）・g1_bossstg.png 目視で画面無変化（帯3行従来どおり）を確認／auto seed42 SUMMARY runs=3 stage1-3 win=3 ending fail=0 B=3 C=0 A=0 S=0 rescue=6 rescueStage2=3 rescueRate=100.0% death hit=0 supply=0 boss=0 clearAvgSec=345.91、2回一致。cat 報告と一致（exe SHAのみ隔離ビルド差分）。
- 項目3（Pillow／素材置換 R11/R12→R5/R6→R10→R13）の完了: 4件すべて別枠 C として記録済みであり、「再生成13件」完了には数えない。正本エントリは各々 ComfyUI／Stable Audio 再生成要求のまま残件。
- 留保: g1_gameover.png 未生成の留保継続。人間裁定必須項目（S4/S1/M4/DRAMA R1-R8 等）は従来どおり残件明記し完成断定なし。
- g1 文字サイズ一括是正: ba6c9525f1453a04fa821515032f5c2ed7456763（親 d305cf3）＋最小修正 8b5d857e1431f1de297641b3627899a8bdd01165（親 437bb83）。表示のみで16px→20px以上、18px系→22px以上＋明色化、20px系（地の文・ブリーフィング・draft案内・debrief等）→24px以上、タイトル/GRAY系の明色化、帯・y配置の重なり解消。8b5d857はdog判定差戻しへの1行修正（g1_side.cpp:1807を24px化、実測幅1072pxで画面内）。実測: build EXIT0／--test-forms 17件ALL OK／--shot 12枚1280x720目視（最小20px・重なり・はみ出しなし）／--auto 3 --seed 42 ×2完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91。dog再判定「受理」、dove隔離検証「是正成立」（対象8b5d857）。
- 留保（文字サイズ・記録として残す）: draft左上LIFE/補給の暗背景での薄さ（描画順・コントラスト側）、bossstg右端キャラ画×ボス画の重なり（画像側）。警告行・裏役・確定ボタン・ポーズ/GAMEOVER行はshot12枚に現れずコード上のサイズ確認のみ。g1_gameover.png 未生成の留保も継続。
- g1 STG長時間化（STG-LONG）: 00395406a02e260e4f931cb0b13188117574de0f（親 8b5d857）。実機flyDur 14秒→45秒（shot/auto短縮0.8秒は維持）、敵出現間隔を時間経過で1.6秒→0.8秒へ漸増＋後半群+1体、補給カプセル定期5秒→3秒、撃墜ドロップ序盤1/4→後半1/2、撃墜xp後半+3、補給回収xp+2、次ドラフト閾値kXpNeed 20→40。tick自動+S2安全弁+auto補填は不変で詰みなし。6ドラフト構成不変。実測: build EXIT0／test-forms 17 ALL OK／shot 12枚／auto ×2完全一致 fail=0 B=3 supply=0 clearAvgSec=345.91（auto補填により数値不変）。dove隔離検証「是正成立」。見積り記録: 45秒FLYで約40群・約110体出現、控えめ撃墜でも約125xp見込みで閾値40を滞在満了前に最大3ドラフト分発火。拾わず撃墜のみでもtick+S2で詰みなし。
- g1 物語キャラ劇再構成: 374a1604b85a0b08a268be0dde069be32c6a54f8（親 0039540）。437bb83の短編逐語転載（原文流し込み）を廃止し、場面ごとに目的→駆け引き→行動→結果が立つキャラ劇へ再構成。不自然な体言止め・未完文（「端と紫は、今は要らない」「迷っている暇はない」「魔女リナの、怒りと情けだ」「敵も、味方も、同じ山を見ている」「静寂。」「閃光。」等）を完結した自然な文章へ是正。場面構成（id/phase/index/total/bg/bgm/fx/chars）は不変、wait 0.6〜1.0、1シーン最大10行。QA C1〜C4・P1〜P4必須文言は維持、逐語一致はQA必須文を除き0件。実測: build EXIT0／test-forms 17 ALL OK／shot 12枚1280x720（再構成後の台詞表示・帯内収納を確認）／auto --auto 3 --seed 42×2は273行完全同一で fail=0 B=3 C=0 A=0 S=0、rescue合計6、death hit=0、supply=0、boss=0、clearAvgSec=345.91（訂正: 従来記録の269.59ではなく345.91、eagleの二者再検証で確定）。dog判定「受理」（基準1-4合格、旧不自然文残存ゼロ、非lines完全一致）。ただし本実測はDisconnectedセッション向けにGLFWモニターfallbackを入れた一時実行体 _gate_game_side.exe で実施し、本家実行体ではない。src/docsは編集なし、libraylib.aは復旧済み、追跡ツリーはクリーン。
- 留保（重要）: 物語キャラ劇再構成（374a160）は未完了の残件として扱い完成扱いにしない。本家実行体でのConnectedセッション再確認は未実施。接続状態が得られれば _gate_rerun.bat で再確認する。JSON QA・build・test-forms・12枚blob目視は通過済みだが、上記auto/shot実測は一時実行体 _gate_game_side.exe によるものであり、本家実行体での再確認が残るため完成扱いにはしない。
- SG-4 集計の定義是正（A）: f871938 の auto seed42 集計値（rescueRate=100.0% 等）を記録済み。ただし SG-4 合格ライン自体（B）は残件であり、完成断定しない。
- 人間裁定必須の残件: SG-4 合格ライン、S3／M1、g3 分類 B、DRAMA R1-R8 等は完成断定せず残件として明記する。
- g1 READ-1（文字拡大・太いアウトライン・道中長時間化・ボスHP10倍）: 66b807a＋bae73c2＋f61503f の3コミットで着地済み（親は bae73c2 が 66b807a、f61503f が bae73c2）。mosquito 再照合「受理」＋ ox 隔離検証「是正成立」（手順混在1回を是正後に成立）で検証完了。完成断定は本行の範囲に限る。
- g1 アウトライン是正（READ-1）: 66b807a23719295487b7482d5a792efa310e7db4（raylib_proto/src/jp.hpp +18/-6）。サイズ依存太アウトライン OutlinePx を追加（<24px=1、24-35px=2、>=36px=3）、Text/TextC 両方の縁色を従来の固定1px半透明 {30,30,40,235} から不透明黒 {0,0,0,255} へ変更し、旧8方向サンプルをグリッド縁取りへ置換（px>1 では中間距離の斜めのみ描画し角は四角く保持）。
- g1 文字拡大・道中長時間化・ボスHP10倍（READ-1）: bae73c2806c4645d44ecf11fc7a1655309fcdd68（raylib_proto/src/g1_side.cpp +120/-119）。全画面の jp::Text/TextC を本文26px以上・小物24px以上へ拡大し帯・パネル・y位置を再配置（残り24pxはカプセルP・設置雷・推薦!のみ）。DramaDrawLines は24px→26px、ナレーション帯高さ38→42。所要時間は kXpNeed 40→80、flyDur 実機45→90s（shot/auto の0.8/1.6s短縮は不変）。ボスは bossMaxHP (60+stage*30)→(600+stage*300)=900/1200/1500、実機 bossDurNow 8→15s（shot/auto の1.0s不変）、指令ボム -5→-50（在庫コスト5は不変）、KO時は弾当りと同等の撃破処理（burst/seBomb/shake/flash/score+300/resolveBattle(3)）を追加。
- g1 劇JSON行横幅自動フィット（READ-1差戻し是正）: f61503f0f72b6a78693f4ded32fd6b452b93ae6e（raylib_proto/src/g1_side.cpp +23/-4）。DramaDrawLines で描画前に各行を MeasureTextEx で幅測定し、利用可能幅1240px（画面中心基準・両端20px余白）を超える行のみ26→24→22→20pxへ段階縮小（speech は話者接頭辞込み、narration も同処理）。帯高さはフィット後のサイズに連動（42/40/38/36px）。呼び出し側の dy は不変、表示のみで判定・rng・遷移・JSON文言は不変。実測幅（MPLUSRounded1c-Bold.ttf・PIL getlength）: s2_brief_2 narration 1456→1232px @22px、s3_brief_1/2/3 narration 1378→1166px @22px（24pxでは1272pxで1240px超過）、s3_debrief_2 narration 1326→1224px @24px。
- READ-1 ゲート実測値: build EXIT0／test-forms 17件 ALL OK／shot 12枚全枚目視（はみ出し・切断なし。story2 の s1_brief_2 行が縮小表示で画面内）／auto seed42 SUMMARY fail=0 B=3 C=0 A=0 S=0 supply=0 clearAvgSec=345.91 rescue=6、seed1337 全勝 clearAvgSec=298.94。
- 留保（重要）: 上記 shot/auto 実測は RDP/Disconnected 環境のため GLFW モニタ判定失敗を回避する一時フォールバック実行体で取得したものであり、本家実行体（Connected セッション）での再確認は未実施である。GLFW モニタ判定失敗が環境ブロッカーであり、接続状態が得られれば本家実行体で再確認する。
- 既知の残留（mosquito 指摘・非ブロッキング）: 26px連続 narration 行では dy32時に帯が2px重なる（従来からの設計で文字同士は重ならない）。20pxでも収まらない将来行への注意が残る（現行 JSON 全64行では最大22pxで収まる）。
