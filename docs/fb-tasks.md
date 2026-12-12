# FB再読込後のタスク分け（2026-12-06 19:00 JST）

前提: FB原文（pasted_content 1a30）を正本とし、作り手の自己判断で削らない。
方針: ①ストーリー先行（テキスト→割当）②ボス戦ループ（捨て→引き×N）③線色全廃（テクスチャ化）④STG/ボスの3D配置検討。サブエージェントに振れる単位で切る。
> 注記(2026-12-11 DOC-1): 本ファイルはT1-T5の当時の分解を残す履歴。完了/未完了の現行判定は `TASK_QUEUE.md` FB対応残件節と `HANDOFF.md` を正とする。削除ではなく状態注記で更新する。

## T1 ストーリー練り直し（親タスク・サブエージェント可）
- T1-1: 全3話のあらすじ・キャラ動機・ボス目的をLLM創作で起こす（docs/story.md新規・scenario.mdは割当先として維持）
- T1-2: 各話のブリーフィング3P・デブリーフィング2Pの文言をstory.mdからscenario.mdへ割当（対応表更新）
- T1-3: 表情差分（smile/angry/sad・rival angry）の登場箇所をstory.mdに指定→コード対応確認
- DoD: story.md存在＋scenario.md一致＋R1レビューOK
- 担当: サブエージェント（テキストのみ・コード無接触）
> 状態(2026-12-11): **部分達成**。`docs/story.md` / `docs/scenario.md` は存在し対応表・表情差分指定もある。R1レビューOKの証跡は本ファイル内では未記録（最新レビュー運用は `docs/review-packet.md` / `docs/review-system.md` に従う）。

## T2 ボス戦ループ化（本体・直列）
- T2-1: ST_DISCARD→SETUP_SHOWDOWNの一発勝負を廃し、ボスフェーズ内で「STG→1枚捨て→1枚引き→比べ」をN回繰り返す状態遷移に入れ替え
- T2-2: 繰り返し回数・勝敗蓄積・決着条件を実装（判定はEvalForm維持、進行のみ）
- T2-3: shot対応（各繰返しのshot取得）＋test-forms回帰
- DoD: ボスフェーズで捨て→引きの繰り返しがshotで確認できる＋test-forms ALL OK
- 担当: 本体（g1_side.cpp直列・1件ずつ）
> 状態(2026-12-11): **コード側達成（証跡あり）**。HANDOFF 2026-12-11 jcode完了確認より `ST_BOSS→ST_DISCARD(捨て1/引き1)→ST_SHOWDOWN(比べ)×3回`（`kBossRounds=3`）・test-forms ALL OK (9/9)・`--shot` EXIT=0・commit `2f9745c` push済み。※本ファイルの旧DoD文「繰り返しがshotで確認できる」は実装証跡に更新済みとして扱う。

## T3 線色全廃テクスチャ化（本体・直列）
- T3-1: 描画GrepでDrawRectangle/DrawCircle/DrawTriangle/DrawLineの残存を全洗い出し（一覧化）
- T3-2: UI装飾以外の残存（自弾・敵弾・ゲージ・HPバー・STORY/DEBRIEF帯・牌・チップ）をテクスチャ/既存画像に置換
- T3-3: shot8枚で矩形残存ゼロを確認（R2レビュー）
- DoD: R2が「線色直描き残存なし」と判定＋shot8枚
- 担当: 本体（g1_side.cpp直列）→R2レビュー（独立）
> 状態(2026-12-11): **部分達成/未解決あり**。TEX-1/ASSET-1として対象プリミティブAPIは `g1_side.cpp` で0件・`boss_battle.png` 結線・test-forms/shot EXIT=0（commit `2f9745c`）は達成。一方でVIS-1（TEX-2 全画面下部無地暗色帯 / TEX-3 旗艦矩形切り取り跡 / TEX-4 bossstg灰色小矩形）が未解決のため、FB上の「線色全廃・黒ベタ禁止」完了とはみなさない。R2再レビュー待ち。

## T4 STG/ボスの3D配置検討（調査・サブエージェント可）
- T4-1: raylibでの3Dモデル（.obj/.glb）配置の可否・工数・フォールバック案を調査
- T4-2: 弾（自弾/敵弾）・ボス（旗艦）・自機の3D化優先順位を付ける
- DoD: 調査メモ（docs/3d-plan.md）＋優先順位表
- 担当: サブエージェント（調査のみ・コード無接触）
> 状態(2026-12-11): **達成（調査）**。`docs/3d-plan.md` が存在し、可否・工数・優先順位・フォールバックが記載済み。実装は未着手（調査タスクのDoDは満たす）。

## T5 改善ループ実証（本体＋レビュー）
- T5-1: T1〜T4の完了ごとにパケット（FB原文＋DoD＋ソース抜粋＋shot＋前回NG）を添えて独立レビュー
- T5-2: 動画更新＋コミット＋push
- DoD: R1/R2/R3全OK＋push済み
- 担当: 本体＋独立レビュー
> 状態(2026-12-11): **未達**。TEX/BOSS/ASSETのコード側完了とpushはあるが、R4再判定待ち・VIS-1(TEX-2〜4)未解決が残る。全ロールOKの証跡は未確定。

## 順序
T1（物語）→ T2（ボス戦）→ T3（線色全廃）→ T4（3D調査並行可）→ T5（実証）。T1・T4はサブエージェントに並列可、T2・T3は本体直列。

## superseded / 運用メモ
- 「T2は未実装」「T3は矩形直描き残存」など旧状態の記述は、上記「状態(2026-12-11)」を優先する（旧記述は削除せず履歴として残す）。
- 再設計提案の位置づけ: `docs/design-vs-cycle.md`=提案、`docs/design-weapon-growth.md`/`docs/design-boss-battle.md`=未作成（提案予定・着手指示待ち）。**superseded: 2026-12-12 作成済み（c5a8ddf）**（「未作成」記述は無効。実物は作成済み）
