# ドラマJSONスキーマ（docs/drama/*.json）

最終更新: 2026-12-12 / 対象: `docs/drama/stage1.json` `stage2.json` `stage3.json` `assets.json`

## 1. 目的

ストーリーを短編小説（`docs/drama/short-story.md`）として先に書き、そこからキャラ劇だけを JSON に抜き出す。ゲーム本体（`g1_side.cpp`）に台詞を直書きせず、LLM が生成した JSON を読み込んで再生する体制にするためのデータ契約を定める。

- 正本の順序: 短編小説 → シーンJSON → 表示。
- 本スキーマは jcode がそのままローダ／再生器を実装できる粒度で書く。
- テキスト長の制限は設けない。代わりに「1 `lines` 要素＝画面の1表示行」という表示ルールだけを守る。

## 2. ファイル構成

| ファイル | 役割 |
| --- | --- |
| `docs/drama/short-story.md` | 物語の正本。3話を通した短編小説。 |
| `docs/drama/stage1.json` | 1話のシーンデータ。 |
| `docs/drama/stage2.json` | 2話のシーンデータ。 |
| `docs/drama/stage3.json` | 3話のシーンデータ。 |
| `docs/drama/assets.json` | 背景・キャラ・表情・BGM・SE の ID→パス対応。 |
| `docs/drama/llm-template.md` | LLM に台本 JSON を書かせる指示文の雛形。 |
| `docs/drama/qa-checklist.md` | 正しさ検査・目的達成検査のチェックリスト。 |

## 3. ステージファイル（stage1〜3.json）

### 3-1. トップレベル

```json
{
  "id": "stage1",
  "title": "1話:前衛艦隊突破",
  "boss": "巡洋艦長",
  "scenes": []
}
```

| フィールド | 型 | 必須 | 説明 |
| --- | --- | --- | --- |
| `id` | string | yes | `stage1` / `stage2` / `stage3`。ファイル名と一致させる。 |
| `title` | string | yes | 話タイトル。`N話:...` 形式。 |
| `boss` | string | yes | ボス名。`巡洋艦長` / `双子管制AI` / `中枢人格`。 |
| `scenes` | array | yes | シーン配列。表示順に並べる。 |

### 3-2. シーン

```json
{
  "id": "s1_brief_1",
  "phase": "briefing",
  "index": 1,
  "total": 3,
  "bg": "bg_space_rich",
  "bgm": "bgm_stage_5min",
  "fx": { "flash": 0.0, "shake": 0.0 },
  "chars": [
    { "id": "rina", "expr": "normal", "pos": "left" }
  ],
  "lines": [
    { "type": "narration", "text": "君は戦闘機で出撃し、ボスを倒すんだ。", "wait": 0.6 },
    { "type": "speech", "speaker": "リナ", "text": "生きて返しな！", "wait": 0.8 }
  ]
}
```

| フィールド | 型 | 必須 | 制約 |
| --- | --- | --- | --- |
| `id` | string | yes | ファイル内で一意。`s{話}_{phase}_{連番}` を推奨。 |
| `phase` | string | yes | `briefing` / `midbattle` / `debriefing` のいずれか。 |
| `index` | integer | yes | 同一 phase 内の 1 始まりの番号。 |
| `total` | integer | yes | 同一 phase 内の総数。`1 <= index <= total`。 |
| `bg` | string | yes | `assets.json` の `backgrounds` に実在する ID のみ。 |
| `bgm` | string | yes | `assets.json` の `bgm` に実在する ID のみ。 |
| `fx` | object | yes | `flash` / `shake`（後述）。 |
| `chars` | array | yes | 0 件以上。各要素は `{id, expr, pos}`。 |
| `lines` | array | yes | 1 件以上。表示順。 |

### 3-3. `fx`

```json
{ "flash": 0.0, "shake": 0.0 }
```

| フィールド | 型 | 範囲 | 説明 |
| --- | --- | --- | --- |
| `flash` | number | 0.0〜1.0 | 画面フラッシュ強度。0 で無効。 |
| `shake` | number | 0.0〜1.0 | 画面振動強度。0 で無効。 |

### 3-4. `chars[]`

```json
{ "id": "rina", "expr": "normal", "pos": "left" }
```

| フィールド | 型 | 必須 | 制約 |
| --- | --- | --- | --- |
| `id` | string | yes | `assets.json` の `characters` に実在する ID のみ（現行: `rina` / `rival`）。 |
| `expr` | string | yes | そのキャラの `expressions` に存在するキーのみ。 |
| `pos` | string | yes | `left` / `center` / `right` のいずれか。 |

現行の表情定義:

| キャラ | 使用可能な `expr` |
| --- | --- |
| `rina` | `normal` / `smile` / `angry` / `sad` |
| `rival` | `normal` / `angry` |

### 3-5. `lines[]`

`lines` の 1 要素は「画面の 1 表示行」に対応する。長い台詞は 1 要素に詰め込まず、意味の切れ目で複数要素に分割する。

#### narration（地の文）

```json
{ "type": "narration", "text": "数字を奪い合い、有利な陣形を作ってボスを追い詰める。", "wait": 0.8 }
```

| フィールド | 型 | 必須 | 制約 |
| --- | --- | --- | --- |
| `type` | string | yes | `"narration"`。 |
| `text` | string | yes | 空文字不可。 |
| `wait` | number | yes | 0.0〜3.0 秒。表示後の待ち時間。 |

#### speech（台詞）

```json
{ "type": "speech", "speaker": "リナ", "text": "生きて返しな！", "wait": 1.0 }
```

| フィールド | 型 | 必須 | 制約 |
| --- | --- | --- | --- |
| `type` | string | yes | `"speech"`。 |
| `speaker` | string | yes | 表示名。`chars[]` に同名キャラがいることを推奨（現行: `リナ` / `ライバル`）。 |
| `text` | string | yes | 空文字不可。 |
| `wait` | number | yes | 0.0〜3.0 秒。 |

### 3-6. phase と画面の対応

| `phase` | 画面 | 想定枚数（目安） |
| --- | --- | --- |
| `briefing` | 出撃前ブリーフィング | 3 |
| `midbattle` | 戦闘中の無線／決戦演出 | 1 |
| `debriefing` | 戦闘後デブリーフィング | 2 |

## 4. アセットファイル（assets.json）

### 4-1. 構造

```json
{
  "version": 1,
  "asset_root": "raylib_proto/assets",
  "backgrounds": {},
  "characters": {},
  "bgm": {},
  "se": {},
  "todo": {}
}
```

| フィールド | 型 | 説明 |
| --- | --- | --- |
| `version` | integer | スキーマ版。現行 `1`。 |
| `asset_root` | string | パスの基準ディレクトリ。 |
| `backgrounds` | object | 背景 ID → `{path, exists, note}`。 |
| `characters` | object | キャラ ID → `{name, exists, expressions}`。`expressions` は表情 ID → パス。 |
| `bgm` | object | BGM ID → `{path, exists, note}`。 |
| `se` | object | SE ID → `{path, exists, note}`。 |
| `todo` | object | 未制作アセット。`status: "TODO"` と `prompt` を持つ。 |

### 4-2. 参照ルール

- stage JSON の `bg` は `backgrounds` の実在キーのみ参照できる。
- stage JSON の `chars[].id` は `characters` の実在キーのみ参照できる。
- stage JSON の `chars[].expr` は、そのキャラの `expressions` の実在キーのみ参照できる。
- stage JSON の `bgm` は `bgm` の実在キーのみ参照できる。
- `todo` 配下の ID は **stage JSON から参照してはならない**。制作後に実在マップへ移動し、`exists: true` と実パスを設定してから使う。

### 4-3. パスの流儀

- `path` はリポジトリルートからの相対パスで書く（例: `raylib_proto/assets/img/bg_space_rich.png`）。
- 実在確認は `Test-Path`（PowerShell）または `os.path.exists`（Python）で行う。
- `exists: true` のエントリは、パス先のファイルが実在しなければならない。

## 5. バリデーション規則（実装必須）

1. JSON パース: 3ファイルすべて `json.load` でエラーなく読めること。
2. 必須フィールド: 上表の必須フィールドがすべて存在すること。
3. `phase`: `briefing` / `midbattle` / `debriefing` のいずれか。
4. `index` / `total`: 整数かつ `1 <= index <= total`。
5. `chars[].id`: `assets.json.characters` に存在。
6. `chars[].expr`: そのキャラの `expressions` に存在。
7. `chars[].pos`: `left` / `center` / `right`。
8. `bg`: `assets.json.backgrounds` に存在。
9. `bgm`: `assets.json.bgm` に存在。
10. `fx.flash` / `fx.shake`: 0.0〜1.0。
11. `lines[].type`: `narration` / `speech`。
12. `lines[].text`: 空文字でない。
13. `lines[].wait`: 0.0〜3.0。
14. `speech` の `speaker`: `chars[]` に同名がいることを推奨（警告扱い）。
15. シーン `id`: ファイル内で一意。
16. `lines`: 各シーン 1 件以上。

## 6. 最小完全例

```json
{
  "id": "stage1",
  "title": "1話:前衛艦隊突破",
  "boss": "巡洋艦長",
  "scenes": [
    {
      "id": "s1_brief_1",
      "phase": "briefing",
      "index": 1,
      "total": 3,
      "bg": "bg_space_rich",
      "bgm": "bgm_stage_5min",
      "fx": { "flash": 0.0, "shake": 0.0 },
      "chars": [
        { "id": "rina", "expr": "normal", "pos": "left" },
        { "id": "rival", "expr": "normal", "pos": "right" }
      ],
      "lines": [
        { "type": "narration", "text": "君は戦闘機で出撃し、ボスを倒すんだ。", "wait": 0.6 },
        { "type": "speech", "speaker": "リナ", "text": "生きて返しな！", "wait": 0.8 }
      ]
    }
  ]
}
```

## 7. 変更時のルール

- 文言を変えるときは、先に `short-story.md` を直し、そこから JSON へ抜き直す。
- アセットを追加するときは、先に `assets.json` の実在マップへ登録する。
- `todo` から実在マップへ移すときは、`status` を消し、`exists: true` と実パスを設定する。
- 本スキーマを変えるときは、`llm-template.md` と `qa-checklist.md` も同時に更新する。
