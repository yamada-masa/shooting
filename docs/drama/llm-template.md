# LLM台本生成テンプレート

最終更新: 2026-12-12 / 対象: `docs/drama/stage*.json` を LLM に書かせるための指示文雛形

## 1. 使い方

1. 下の「2. 指示文テンプレート」をコピーする。
2. `{SHORT_STORY}` に `docs/drama/short-story.md` の本文を入れる。
3. `{SCHEMA}` に `docs/drama-schema.md` の第3章〜第5章を入れる。
4. `{ASSETS}` に `docs/drama/assets.json` の実在マップ（`todo` を除く）を入れる。
5. `{STAGE}` に `stage1` / `stage2` / `stage3` のいずれかを入れる。
6. 出力された JSON を `docs/drama/{STAGE}.json` として保存する。
7. `docs/drama/qa-checklist.md` の検査を実行する。

## 2. 指示文テンプレート

```text
あなたはゲームのキャラ劇データ編集者です。
以下の短編小説から、{STAGE} のシーンデータを JSON で抜き出してください。

# 入力1: 短編小説（物語の正本）
{SHORT_STORY}

# 入力2: スキーマ（必ず従う）
{SCHEMA}

# 入力3: 使用可能アセット（このID以外は参照禁止）
{ASSETS}

# 出力
- JSON オブジェクト1つだけを出力する。前後に説明文を付けない。
- トップレベルは { "id", "title", "boss", "scenes" }。
- scenes は次の6件を基本構成とする。
  1. briefing 1/3（目的）
  2. briefing 2/3（ボスとの駆け引き・数字と陣形）
  3. briefing 3/3（操作説明）
  4. midbattle 1/1（戦闘中の掛け合い／決戦）
  5. debriefing 1/2（勝利の主旨）
  6. debriefing 2/2（次話案内または帰投）
- 1つの lines 要素は画面の1表示行。長い台詞は複数要素に分割する。
- 地の文は type="narration"、台詞は type="speech" と speaker を使う。
- bg / bgm / chars[].id / chars[].expr は、入力3に実在するIDのみ使う。
- expr はキャラの表情定義の範囲内（rina: normal/smile/angry/sad、rival: normal/angry）。
- wait は 0.0〜3.0。fx.flash / fx.shake は 0.0〜1.0。
- 各シーンに最低1行、必ず入れる。

# 必須の内容
- 「君は戦闘機で出撃し、ボスを倒すんだ」という目的が briefing 1/3 に含まれること。
- 「ボスは一筋縄ではいかない」「ボスとこちらのチームの駆け引き」「数字を奪い合い有利な陣形を作る」が briefing 2/3 に含まれること。
- 1話の debriefing 1/2 は「うまくやったね！」を主旨とすること。
- 短編小説にない設定・キャラ・固有名詞を追加しないこと。
- 麻雀用語（タンヤオ・ピンフ等）を画面テキストに出さないこと。

# 自己検査（出力前に確認）
[ ] JSON としてパースできる（末尾カンマ・コメントなし）
[ ] 参照した bg / bgm / char id / expr がすべて入力3に存在する
[ ] wait がすべて 0.0〜3.0
[ ] fx がすべて 0.0〜1.0
[ ] 各シーンに lines が1件以上
[ ] 必須の内容4点が入っている
```

## 3. 出力後の検証チェックリスト

| # | 検査 | 合格条件 |
| --- | --- | --- |
| 1 | JSON パース | `python -I -c "import json; json.load(open(path, encoding='utf-8'))"` がエラーなし |
| 2 | トップレベル必須 | `id` / `title` / `boss` / `scenes` が存在 |
| 3 | シーン数 | 6件（briefing 3 + midbattle 1 + debriefing 2） |
| 4 | 参照切れ | `bg` / `bgm` / `chars[].id` / `chars[].expr` の参照切れ 0 件 |
| 5 | 表情 | キャラの表情定義外の `expr` 0 件 |
| 6 | wait | 範囲外 0 件 |
| 7 | fx | 範囲外 0 件 |
| 8 | 空行 | `text` が空の行 0 件 |
| 9 | 必須内容 | 目的・駆け引き・数字と陣形・「うまくやったね！」が該当シーンに存在 |
| 10 | 既存ファイル | `docs/story.md` / `docs/scenario.md` / `design.md` / `HANDOFF.md` / `TASK_QUEUE.md` を変更していない |

詳細な実行手順と判定は `docs/drama/qa-checklist.md` を正とする。

## 4. 修正ループ

検査で1件でも不合格なら、LLM に次の形で差し戻す。

```text
以下の検査で不合格でした。該当箇所だけを修正し、JSON 全体を再出力してください。
- 不合格項目: {項目}
- 該当シーンID: {scene_id}
- 参照切れ/範囲外の値: {value}
- 修正方針: {schema の該当制約}
```

修正後は必ず `qa-checklist.md` の全項目を再実行する。
