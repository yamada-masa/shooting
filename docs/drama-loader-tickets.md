# ドラマJSONローダー チケット（採用可4件の落とし込み・未実装）

- 出典: `docs/drama-decision-memo.md` §4.1「そのまま採用してよいもの」4件（§2.1/§2.2/§2.4/§2.8推奨案）。本書は新規仕様ではなく実装チケット化のみ。人間判断4件（§2.3/§2.5/§2.6/§2.7）はチケット化せず末尾「裁定待ち」へ。
- 分割基準: `docs/ops-autonomy.md`「タスク分割基準」— 1タスク=検索1〜3箇所/変更50行以内/新規状態1個まで/依存は前タスクDONEのみ、全件に検索・失敗時あり（行番号なし）。
- 書式の正本: `docs/drama/stage1.json`（`id/title/boss/scenes[]`、シーン内 `id/phase/index/total/bg/bgm/fx/chars[]/lines[]`、`lines[]` は `type/speaker/text/wait`）。

## 採用可4件 → チケット対応表

| 採用可（メモ§4.1） | 反映チケット | 内容 |
| --- | --- | --- |
| §2.1 送り粒度: シーン=1ページ、`wait`当面未使用 | DL-1 | 決定入力で次シーン（次ページ）へ。`wait`は読まず保持 |
| §2.2 敗北時: JSONは勝利時のみ、敗北は現行ハードコード維持 | DL-2, DL-3 | 勝利時のみJSON適用／敗北分岐は不変 |
| §2.4 midbattle・fx: 初回検証のみ、後続は分離 | DL-5＋保留節 | パース・検証のみ。表示・fx適用は保留 |
| §2.8 speech書式: 「speaker:「text」」へ統一 | DL-2, DL-4, DL-6 | 表示側統一（DL-2）＋既存JSON表記ゆれ検出（DL-4）→データ修正（DL-6、コードと分離） |

## チケット

### DL-1: ローダ最小基盤（JSON読込→シーン表示→決定入力で次ページ、`wait`未使用）
検索: `ST_DEBRIEF`（`raylib_proto/src/g1_side.cpp`）／ `"phase": "debriefing"`（`docs/drama/stage1.json`）
やる: 構造化JSONパーサで `stage1.json` を読み勝利時debriefingシーン列を取得し、1シーン=1ページで全行表示→決定入力で次ページへ送る最小経路（`wait`は無視・保持）。50行以内想定、新規状態1個まで
成功条件: build OK / test-forms ALL OK / shot `g1_debrief`（勝利時2ページ送り）
失敗時: パース不能時は警告1行＋現行埋め込み台詞へフォールバックし停止しない
依存: なし

### DL-2: 勝利時のみJSON台詞を表示し speech を「speaker:「text」」に統一
検索: `うまくやったね`（`raylib_proto/src/g1_side.cpp`）／ `"type": "speech"`（`docs/drama/stage1.json`）
やる: `showWin` 時のDEBRIEF台詞をDL-1のJSON `lines[]` に差し替え。speechは「speaker:「text」」、narrationは無地でそのまま表示。50行以内想定
成功条件: build OK / test-forms ALL OK / shot `g1_debrief`（勝利時にJSON台詞と統一書式が映る）
失敗時: JSON欠損時は現行ハードコード表示のまま（DL-3分岐を壊さない）
依存: DL-1

### DL-3: 敗北時はJSONを適用せず現行ハードコード文言を維持する分岐を固定
検索: `次は陣形を整えて`（`raylib_proto/src/g1_side.cpp`）／ `showWin`（同ファイル）
やる: 勝利条件を満たす時だけDL-2経路へ入る分岐を明示し、敗北時（rina sad＋敗因）は現行表示コードを無変更で通す。変更は分岐条件のみ50行以内想定
成功条件: build OK / test-forms ALL OK / shot `g1_debrief`（敗北時に現行文言・表情のまま）
失敗時: 分岐が曖昧ならDL-2を止め、現行DEBRIEF表示を正として差し戻す
依存: DL-2

### DL-4: 既存JSONの speech 表記ゆれ検出（コード・データとも編集しない検出のみ）
検索: `"speaker":`（`docs/drama/stage1.json` / `stage2.json` / `stage3.json`）／ `"type": "speech"`（同3ファイル）
やる: DL-2の統一書式「speaker:「text」」前提で、text側に話者名・引用符が混入する行／speaker欠落行／narrationとの混在をgrepで洗い出し、ファイル名＋シーンID＋行内容の一覧を報告のみ（修正はDL-6）
成功条件: build不要 / test-forms ALL OK相当のgrep再現手順つき一覧 / shot不要（検出対象は `docs/drama/stage1.json`・`stage2.json`・`stage3.json` の3件と明記）
失敗時: ゆれゼロが確認できない場合は「検出漏れの可能性あり」としてDL-6へ進めない
依存: DL-2

### DL-5: midbattle / fx は初回「検証のみ」（表示・fx適用は実装しない）
検索: `"phase": "midbattle"`（`docs/drama/stage1.json`）／ `"fx":`（同ファイル）
やる: ローダがmidbattleシーンと `fx.flash/shake` をパース・範囲検証（0.0〜1.0）できるようにし、不正値は警告1行に留める。オーバーレイ表示とfx適用はコードに入れない。50行以内想定
成功条件: build OK / test-forms ALL OK / shot不要（midbattle・fxが画面に出ないこと、かつ検証警告が1行出ること）
失敗時: 検証で落ちる場合はDEBRIEF表示（DL-1〜DL-3）を優先しmidbattle検証を無効化して継続
依存: DL-1

### DL-6: DL-4一覧に基づくJSONデータのみの表記ゆれ修正（コードと分離）
検索: `speaker`（`docs/drama/stage1.json` / `stage2.json` / `stage3.json`、DL-4一覧のシーンID）
やる: 一覧対象行のみ text側の話者名・余分な引用符を取り除き「speaker:「text」」表示と両立する形へ直す。修正対象は `docs/drama/stage1.json`・`docs/drama/stage2.json`・`docs/drama/stage3.json` のみ（コード編集禁止）
成功条件: build OK / test-forms ALL OK / shot `g1_debrief`（修正後も勝利時表示がDL-2書式のまま崩れない）
失敗時: 意味の変わる修正に見える行は直さず一覧へ戻し、DL-4へ差し戻す
依存: DL-4

## 保留（今回チケットにしない・後続タスクで別途定義）

- midbattle のオーバーレイ表示（決着直前の1画面／必殺演出への重畳）と `fx.flash/shake` の恒常適用（DL-5は検証のみ。表示先・適用範囲は未定義のため）
- `wait` による行単位送り・自動送り（DL-1は未使用で保持のみ）
- 名前プレート式チャットUI（DL-2は既存UI寄りの「speaker:「text」」で代替）
- 敗北用 debriefing シーンのJSON新設（物語正本に無いため。DL-3で現行維持が確定方針）

## 裁定待ち（人間判断4件・チケット化しない）

| # | 論点（メモ§） | 推奨案（採用は人間裁定） | 裁定後に影響するチケット |
| --- | --- | --- | --- |
| 1 | 背景割当 §2.3: HANDOFF固定 `bg_space_rich` かJSON優先（stage2/3=`bg_nebula`）か | A) JSONの `bg` を優先し話ごとに背景保持。固定にするなら「検証のみ・描画に使わない」旨を仕様に明記 | DL-1（背景テクスチャ保持の要否） |
| 2 | スコープ §2.5: DEBRIEFのみか STORY/briefing も同一チケットか | A) ローダ共通化のため同一化するが、本チケット群はDEBRIEF先行で申告済み。拡大は裁定後にDL-7以降として追加 | DL-1（適用先の拡張） |
| 3 | 昇格時期 §2.6: 未登録 `cg_*`/`boss_*` 等をいつ・どの品質で `assets.json` 実在マップへ昇格するか | A) 初回は昇格せず実在マップのみで完結。昇格は品質確認＋assets.json改訂の別タスク。cg_*使用はスキーマ拡張裁定が前提 | DL-1（参照検証の厳しさ） |
| 4 | rival表示 §2.7: debriefingでJSON `chars[]` のrival（right）を表示するかrinaのみか | A) JSON通りに表示（STORY描画と同座標規則）。現行踏襲するなら「chars[]を意図的に無視」の例外を明記 | DL-2（DEBRIEF描画に追加発生） |
