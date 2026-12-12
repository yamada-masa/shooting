# ドラマ未決事項 判断メモ（推奨案つき・未確定）

- 作成日: 2026-12-13
- 位置付け: 本メモは判断材料であり、決定ではない。推奨を採用するか否かは人間の裁定を要する。元文書（scenario.md / stage JSON / pending-decisions）には書き込まない。
- 正本の優先順位（読解用）: 仕様 `spec-jam-v0.1.md` §9・§11（REQ-090-01〜07、REQ-110-03、DEC-10/11）＞ スキーマ `drama-schema.md` ＞ 物語正本 `drama/short-story.md` ＞ 台本 `drama/stage1.json`〜`stage3.json` ＞ 文言割当 `scenario.md` ＞ 監査提案 `drama-pending-decisions.md`（未裁定）

## 1. 未決事項の総数

`drama-pending-decisions.md` §4「未裁定事項（8件）」および §5 裁定チェックリスト の **8件** を全件列挙する（§1〜§3 は監査事実・実装アウトラインであり未決事項として数えない。§4.1〜§4.8 が未決事項）。

| # | 論点（短題） | 出典 |
| --- | --- | --- |
| 1 | 送り粒度（シーン単位か行単位か、`wait` の扱い） | pending §4.1 |
| 2 | 敗北時（lose）の扱い | pending §4.2 |
| 3 | 背景割当（HANDOFF固定かJSON優先か） | pending §4.3 |
| 4 | midbattle オーバーレイと fx（REQ-090-04）の扱い | pending §4.4 |
| 5 | スコープ（DEBRIEFのみか STORY/briefing も含めるか） | pending §4.5 |
| 6 | 未登録アセットの昇格と cg_* / boss_* の使用可否 | pending §4.6 |
| 7 | debriefing における rival 立ち絵の表示 | pending §4.7 |
| 8 | speech / narration の表示スタイル | pending §4.8 |

以下、各件に「論点1行／選択肢／推奨案と理由1〜2行／正本の根拠（節名）」を記す。推奨は pending の jcode 推奨を正本照合のうえ再提示したもので、確定ではない。

## 2. 各件の詳細

### 2.1 送り粒度（pending §4.1）

- 論点: debriefing をシーン＝1ページで全行積み上げるか、行単位で送るか（`lines[].wait` の役割も未定義）。
- 選択肢: A) シーン単位＝1ページ、`wait` は当面未使用で保持 / B) 行単位送り（`dramaLineIdx` 等の追加状態、shot自動送りの再設計が必要）/ C) `wait` 秒経過で自動送り行送り
- 推奨案: A。理由: 仕様 REQ-090-03「2ページとして再生」および REQ-090-02「3ページ・決定入力」と両立し、現行 DEBRIEF のページ送り・shot自動送りにそのまま乗る最小改修で済む。`wait`（0.6〜1.0秒、スキーマ上 0.0〜3.0）は JSON に保持し将来の行送り時に流用可能として残す。
- 正本の根拠: `spec-jam-v0.1.md` §9「9.1 DRAMA-1ローダ」REQ-090-02 / REQ-090-03（ページ単位・決定入力）／ `drama-schema.md` §3-2 シーン表・§3-5 lines「wait は表示後の待ち時間」／ `drama/qa-checklist.md`「C4. wait の範囲」

### 2.2 敗北時の扱い（pending §4.2）

- 論点: JSON の debriefing は勝利前提（「うまくやったね！」、rina/smile）しか持たないため、敗北時に流すと矛盾する。
- 選択肢: A) JSON分岐は `showWin` 時のみ、敗北時は現行ハードコード（rina sad＋敗因）維持 / B) 敗北用 debriefing シーンを JSON に新設し勝敗両方をJSON化 / C) 敗北時もJSONを流し表情だけ差し替え
- 推奨案: A。理由: 敗北用JSONが存在せず、現行敗北文言（「次は陣形を整えて…」＋敗因）は `scenario.md` の勝敗分岐定義に一致する。B は物語正本への追記を要し本タスク範囲外。
- 正本の根拠: `spec-jam-v0.1.md` §9 REQ-090-03「勝利/敗北で表情（rina smile/sad）を切り替える」／ `scenario.md`「1話:前衛艦隊突破 > デブリーフィング2ページ」（勝利 smile／敗北 sad、敗因1語）／ `short-story.md` 一話〜三話（勝利後の台詞のみ。敗北台詞なし）

### 2.3 背景割当（pending §4.3）

- 論点: HANDOFF DRAMA-2 は背景を `bg_space_rich` 固定とするが、stage2/3 JSON は `bg_nebula` を指定する（実ファイル存在、現行コード未ロード）。
- 選択肢: A) JSON の `bg` を優先（stage1=`bg_space_rich`、stage2/3=`bg_nebula`）／背景テクスチャを話ごとに保持 / B) HANDOFF固定（`bg_space_rich` のみ描画、JSON `bg` は検証のみ）/ C) DEBRIEF のみJSON優先、STORYは固定
- 推奨案: A。理由: スキーマが `bg` を必須・実在ID必須としており、JSON優先がデータ駆動として一貫する。固定にする場合は「検証のみ・描画に使わない」旨を仕様側に明記しないと二重管理になる。
- 正本の根拠: `drama-schema.md` §3-2 シーン表（`bg` 必須・実在IDのみ）・§4-2 参照ルール／ `drama/assets.json` backgrounds（`bg_space_rich`・`bg_nebula` とも実在）／ `HANDOFF.md` DRAMA-2 節（背景は bg_space_rich と記載）— 両者の優先順位自体が未決のため §6 で人間判断とする

### 2.4 midbattle オーバーレイと fx（pending §4.4）

- 論点: `s*_mid_1` を「決着直前に一度だけ表示するオーバーレイ」とする仕様はあるが、表示場所と `fx.flash` / `fx.shake` の適用可否が未定義。
- 選択肢: A) 初回スコープに含めず、ローダが midbattle をパース・検証できる状態に留める（表示・fxは後続タスク）/ B) DEBRIEF直前の1画面として表示 / C) SPECIAL演出上へ重畳表示＋fx適用
- 推奨案: A。理由: DRAMA-2 初回は DEBRIEF チャット再生の成立を優先し、未定義の重畳・fx適用を抱え込まない。データ検証だけ先行させれば後続で表示を足せる。
- 正本の根拠: `spec-jam-v0.1.md` §9 REQ-090-04（決着直前に一度だけ・独立状態は追加せず必殺演出またはデブリーフ直前に重ねる）／ `drama-schema.md` §3-3 fx（`flash`/`shake` 0.0〜1.0）・§3-6 phase対応（midbattle は戦闘中の無線／決戦演出）

### 2.5 スコープ（pending §4.5）

- 論点: DRAMA-2 の字面は DEBRIEF 後のチャットだが、REQ-090-02 は briefing の ST_STORY 再生も要求する。
- 選択肢: A) 同一チケットで STORY/briefing もJSON化（フォールバック維持）/ B) DEBRIEF のみ先行し STORY は後続チケット
- 推奨案: A。理由: ローダを一度作れば限界費用は小さい（二度手間・ハードコード文言の二重管理を回避）。ただし正本順序（short-story.md → JSON → 表示）は維持する。
- 正本の根拠: `spec-jam-v0.1.md` §9 REQ-090-01（stage1〜3.json を DRAMA-1ローダで再生）・REQ-090-02（briefing を ST_STORY 3ページ）・REQ-090-03（debriefing を ST_DEBRIEF 2ページ）／ `HANDOFF.md` DRAMA-2 節（チケット定義は DEBRIEF 中心）— チケット範囲の拡大は工数に直結するため §6 で人間判断とする

### 2.6 未登録アセットの昇格と cg_* / boss_*（pending §4.6）

- 論点: `bg_fortress` / `bg_void_core` / `boss_*` / `rina_serious` / `rival_smile` / `cg_*` はファイルが存在するが `assets.json` 実在マップに無い（または todo で path=null）ため、そのままでは参照禁止。
- 選択肢: A) DRAMA-2 初回は昇格せず実在マップのみで完結、昇格は別途 assets.json 改訂＋品質確認後に行う / B) 品質確認済みのものだけ先に昇格して使用開始 / C) cg_* を debrief に出す（スキーマ拡張が前提）
- 推奨案: A。理由: スキーマ §4-2 が todo 参照禁止を明記しており、昇格裁定なしの使用は契約違反になる。`cg_ending_starsea`・`boss_central_persona` は HANDOFF 上も再生成推奨（品質面）であり、昇格前に品質確認が必須。cg_* はスキーマにカテゴリ自体が無いため、出すならスキーマ拡張の是非も含めた別裁定が必要。
- 正本の根拠: `drama-schema.md` §4-2 参照ルール（todo 配下は参照禁止、実在マップへ昇格してから使用）・§7 変更時のルール／ `drama/assets.json` todo 節（path=null の9件＋未登録ファイル）／ `drama/asset-orders.md`「前提」「件数と所要時間の目安」（未制作17件の発注リスト）

### 2.7 debriefing の rival 立ち絵（pending §4.7）

- 論点: JSON は `*_debrief_1`（全話）と `s3_debrief_2` に rival（right）を含むが、現行 DEBRIEF 描画は rina のみ。
- 選択肢: A) JSON の `chars[]` 通りに表示（rina左・rival右、STORY描画と同座標規則）/ B) 現行踏襲で rina のみ
- 推奨案: A。理由: データ駆動にすれば将来の差し替えが容易で、STORY 描画の座標規則と統一できる。B は JSON の `chars[]` を意図的に無視する例外を生む。
- 正本の根拠: `drama-schema.md` §3-4 chars[]（id/expr/pos）／ `scenario.md`「1話 > デブリーフィング2ページ」（rina中心の記載のみで rival の有無は明示しない）／ `spec-jam-v0.1.md` §9 REQ-090-03（表情切替のみ規定し rival 表示は規定なし）— 規定が無いため §6 で人間判断とする

### 2.8 speech / narration の表示スタイル（pending §4.8）

- 論点: 現行ハードコードは「リナ:「…」」形式（話者名を本文に埋め込み）だが、JSON には `type` と `speaker` が分離している。
- 選択肢: A) speech は「speaker:「text」」で統一、narration は無地で区別（色または位置で軽く差別化）/ B) 名前プレート式チャットUI / C) 現行形式（speakerを本文に含めず text のみ表示）
- 推奨案: A。理由: 既存 shot・既存 UI との見た目の断絶を最小化できる。名前プレート化は将来の見た目タスクとして分離可能。
- 正本の根拠: `drama-schema.md` §3-5 lines[]（narration／speech、`speaker` は表示名）／ `scenario.md` 運用節・登場人物節（文言の正本は scenario.md、コード直書きは先に scenario.md へ追記）／ `spec-jam-v0.1.md` §9 REQ-090-07・§11 REQ-110-03（JSON障害時は埋め込みフォールバックへ継続）

## 3. 特に確認する観点の照合結果

### 3.1 1話ブリーフィング必須3要素（stage1.json）

観点の3要素は `scenario.md`「1話 > ブリーフィング3ページ」および `qa-checklist.md`「2. 目的達成検査（P1〜P3）」・`llm-template.md`「2. 指示文テンプレート > 必須の内容」に一致する。stage1.json の grep 実測は以下のとおりで、**3要素すべて実在する**。

| 要素 | 対応シーン | grep実測（stage1.json） |
| --- | --- | --- |
| ① 出撃してボスを倒す | `s1_brief_1` | 「君は戦闘機で出撃し、ボスを倒すんだ。」実在 |
| ② ボスは一筋縄でいかないので駆け引き | `s1_brief_2` | 「一筋縄ではいかない。」および「ボスとこちらのチームの駆け引きで戦うんだ。」実在 |
| ③ 数字を奪い合い陣形で追い詰める | `s1_brief_2` | 「数字を奪い合い、有利な陣形を作ってボスを追い詰める。」実在 |

注: ②は scenario.md の言い回し「ボスは一筋縄ではいかない」と stage1.json の「一筋縄ではいかない。」（前文脈「老練な巡洋艦長。」続き）で文字列が部分一致する。QA チェック P2 の判定文字列は「一筋縄ではいかない」「ボスとこちらのチームの駆け引きで戦うんだ」の2点であり、両方とも実在する。

### 3.2 1話デブリーフィング「うまくやったね」（stage1.json）

- 実在する。stage1.json `s1_debrief_1` に speech（speaker=リナ）「うまくやったね！」がある（grep: stage1.json・stage2.json・stage3.json の各 debrief_1 に1件ずつ、全3件）。
- 正本照合: `scenario.md`「1話 > デブリーフィング2ページ」勝利文言「うまくやったね！」＋陣形名と一致。`short-story.md` 一話（旗艦撃破後のリナ台詞）とも一致。QA チェック P4 の合格条件を満たす。

### 3.3 3話 debriefing 等の勝敗分岐・次話接続（scenario.md との一致）

| 項目 | scenario.md の定義 | stage3.json の実測 | 判定 |
| --- | --- | --- | --- |
| 3話 debrief_1（勝利） | 勝利: リナ smile「うまくやったね！」＋陣形名 | rina/smile、リナ「うまくやったね！」、narration「陣形・天元一撃陣。星の海が戻ってきた。」 | 一致 |
| 3話 debrief_2（次話or帰投） | 2/2「作戦終了：次は帰投だよ」＋体力（3話は帰投側） | rina/normal＋rival/angry、narration「作戦終了。」、リナ「次は帰投だよ」 | 内容は一致。ただし「＋体力」は JSON に無い（現行ハードコード側の表示要素。JSON化時に落とすか残すかは未決＝§2.2の敗北側と同型の論点として §6 参照） |
| 3話 brief_1（ライバルangry） | 3話ブリーフィング「ライバルangry」 | rival/angry | 一致 |
| 1・2話 debrief_2（次話接続） | 2/2「次の海域へ進むよ」 | s1:「次の海域へ進むよ」、s2:「次の海域へ進むよ」、s3 のみ帰投 | 一致（次話接続は s1→s2→s3、最終話のみ帰投） |
| 勝敗分岐の不在 | 敗北: リナ sad「次は陣形を整えて出直しだよ」＋敗因1語 | JSON に敗北シーンは存在しない（全話 debriefing は勝利前提） | **不一致ではなく未実装**（§2.2 の論点そのもの） |

補足: 勝敗による表情切替（REQ-090-03: rina smile/sad）は JSON 側ではなくローダ／描画側の責務であり、JSON の `chars[].expr` は勝利値（smile）しか持たない。敗北時は JSON を使わない（§2.2 推奨A）ことで矛盾なく分岐できる。

### 3.4 JSONドラマローダー（DRAMA-1未実装）を前提にしたデータ形式の未決点

DRAMA-1 ローダは未実装（`HANDOFF.md` DRAMA-2 節に「実装は jcode」・`spec-jam-v0.1.md` §9 REQ-090-01 にローダ再生を規定）。pending §3 の実装アウトラインとスキーマ §5 バリデーション規則を前提にすると、データ形式として確定済みのものと未決のものは以下のとおり。

確定済み（スキーマ §3・§5 が正）:

- トップレベル必須: `id` / `title` / `boss` / `scenes`（§3-1）
- シーン必須: `id` / `phase` / `index` / `total` / `bg` / `bgm` / `fx{flash,shake}` / `chars[]` / `lines[]`（§3-2〜§3-4）。`phase` は briefing/midbattle/debriefing、`index`∈[1,total]、`pos` は left/center/right
- 表情 enum: rina=normal/smile/angry/sad、rival=normal/angry（§3-4）。表情切替はシーン単位で `chars[].expr` が指定する方式で確定（行単位の表情変更フィールドは無い）
- BGM: `bgm` は実在ID検証のみで再生切替には使わない（DEC-10、REQ-090-05）。通し1曲 `bgm_stage_5min.ogg` が正
- 参照ルール: `bg` / `bgm` / `chars[].id` / `chars[].expr` は `assets.json` 実在マップのみ。todo 参照禁止（§4-2）
- フォールバック: JSON欠損・不正時は埋め込み台詞で継続、起動時1回検証＋警告1行（REQ-090-07、REQ-110-03）

未決点（ローダ実装前に裁定が必要なもの）:

- 必須フィールドの緩さ: `speaker` は speech 必須だが「chars[] に同名キャラがいること」は推奨（警告扱い）に留まる（§3-5・§5-14）。ローダが欠落時にどう扱うか（警告のみかシーン全体を落とすか）は未定義
- 版管理: `assets.json` に `version: 1` はあるが stage JSON 側に版フィールドは無い。将来のスキーマ変更時にローダがどう判別するか未定義
- JSON パーサ方式: 構造化パーサ（推奨、pending §3）か文字列スクレイピングか。キー順依存を避けるため構造化が推奨案としてあるが、採用自体は未裁定
- `wait` の消費方法（§2.1 と連動）／ `fx` の適用範囲（§2.4 と連動）／ 背景テクスチャの保持枚数（§2.3 と連動）
- cg_* のカテゴリ: スキーマに CG カテゴリが無く、使用するならスキーマ拡張が前提（§2.6 と連動）
- パス解決: stage JSON の探索パス候補（`docs/drama/stageN.json` 等）を複数試す案は pending §3 の提案段階で、確定パスは未定義。`assets.json` の `asset_root` 基準かリポジトリルート基準かも未決（§4-3 はリポジトリルート相対を正とするが、 exe 実行位置との関係は未定義）

## 4. 推奨案の分類（末尾一覧）

### 4.1 そのまま採用してよいもの（正本に根拠があり、覆す理由が弱いもの）— 4件

| # | 論点 | 推奨案の要旨 | 根拠の強さ |
| --- | --- | --- | --- |
| 2.1 | 送り粒度 | シーン＝1ページ、`wait` 当面未使用で保持 | REQ-090-02/03 のページ規定と直結 |
| 2.2 | 敗北時の扱い | JSONは勝利時のみ、敗北は現行ハードコード維持 | scenario.md の勝敗分岐定義と一致。敗北用JSONは物語正本に存在しない |
| 2.4 | midbattle・fx | 初回は検証のみ、オーバーレイ表示と fx は後続タスク | REQ-090-04 の「独立状態を追加せず」は満たしつつ範囲を限定する安全側の読み |
| 2.8 | 表示スタイル | speech は「speaker:「text」」、narration は無地で区別 | スキーマ §3-5 の type/speaker 分離をそのまま活かす既存UI寄りの案 |

### 4.2 人間の判断が必要なもの（正本間で優先順位が未決、または工数・品質判断を要するもの）— 4件

| # | 論点 | 判断が要る理由 |
| --- | --- | --- |
| 2.3 | 背景割当 | HANDOFF 固定（bg_space_rich）と JSON 優先（bg_nebula ロード含む）の優先順位が正本間で未決。テクスチャ保持枚数と工数に影響 |
| 2.5 | スコープ | DEBRIEF のみか STORY/briefing も同一チケットか。REQ と HANDOFF のチケット定義の読み方の裁量で、見積もり（約250〜350行 vs 約300〜420行）が変わる |
| 2.6 | 未登録アセット昇格 | 「昇格しない」自体はスキーマ準拠で確定だが、いつ・どの品質で昇格するか（特に再生成推奨の cg_ending_starsea・boss_central_persona）は人間判断。cg_* 使用はスキーマ拡張の是非を含む |
| 2.7 | rival 立ち絵 | 仕様・scenario.md ともに debriefing の rival 表示を規定していないため、データ（JSON chars[]）を正とするか現行描画を正とするかの選択が要る |

加えて §3.4 の未決点のうち、以下は §4.2 の判断と連動してローダ実装前に決める必要がある。

- `speaker` と chars[] の不一致時の扱い（警告のみかシーン無効か）
- 合成パス解決（`asset_root` 基準かリポジトリルート基準か、 stage JSON の探索パス）
- 3話 debrief_2 の「＋体力」表示を JSON 化後も残すか（現行ハードコードにのみ存在する要素）

## 5. 検査結果（本メモ作成時の実測）

- 未決事項の総数: pending §4 の見出し「未裁定事項（8件）」および §5 チェックリストの8行と、本メモの列挙8件（§2.1〜§2.8）が一致する。
- 必須3要素・「うまくやったね」: stage1.json への grep で実在を確認（§3.1・§3.2）。文字列は本メモ §3 に転記した。
- 既存ファイル無変更: 本タスクで新規作成したファイルは本メモ1件のみ。読み取り専用で照合した `drama-pending-decisions.md` / `scenario.md` / `drama/*.json` / `spec-jam-v0.1.md` は編集していない（最終確認は作成後の git status で行う）。
