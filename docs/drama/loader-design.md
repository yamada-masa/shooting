# DRAMA-1 ローダコア設計パケット（裁定不変部分の先行設計）

- 作成日: 2026-12-12
- 位置付け: **設計文書（実装ではない）**。Claude の R1-R8 裁定は未着。裁定後に即着手できるよう、裁定に依存しない loader core の契約を凍結し、裁定依存の分岐点を「差し替え点」として明示する。
- 編集対象外（本書作成時に不接触）: `raylib_proto/src/g1_side.cpp`（hibiscus が CY-2 で直列占有中）、`HANDOFF.md`、`TASK_QUEUE.md`、stage/commit 禁止。
- 根拠: `docs/drama-schema.md`（本書では schema.md と呼ぶ実体はこれ）、`docs/drama/stage1.json` / `stage2.json` / `stage3.json`、`docs/drama/assets.json`、`docs/drama/qa-checklist.md`（C1-C4/P1-P4）、`docs/drama-pending-decisions.md`（R1-R8 原文）、`docs/drama/asset-orders.md` / `llm-template.md` / `short-story.md`。
- コードアンカーは作成時点の実測（下記 §0）。実装着手時に hibiscus が再 grep して再検証すること（作業ツリー漂流リスクは既知：g1_side.cpp は未コミット変更あり）。

---

## 0. 現行アンカー（実測・2026-12-12）

`raylib_proto/src/g1_side.cpp`（行番号は本書作成時点。実装時は再検証必須）

| 対象 | 行 | 備考 |
|---|---|---|
| インクルード | L5-L15 | `raylib.h` / `jp.hpp` / `pad.hpp` + `<algorithm> <cmath> <cstdio> <cstring> <filesystem> <random> <string> <vector>`。JSON ライブラリなし → 手書き DOM パーサが前提 |
| 既存 struct 群 | L21-L26, L34, L227 | `Bullet/Enemy/Particle/Star/Cap/FloatText`, `GameState`, `FormResult` → Drama 構造体はこの直後に置ける |
| `enum State` | L29 | `ST_STORY` / `ST_DEBRIEF` 等。新規 State は追加しない（§3） |
| `int main` | L532 | ローダ呼び出し位置の親 |
| `texBg` ロード | L586-L595 | `bg_v2.png` 3候補。`bg_space_rich.png` / `bg_nebula.png` は**未ロード**（R3 差し替え点の根拠） |
| 顔グラ ロード | L630-L645 | `texRina/texRival/texRinaSmile/texRinaAngry/texRinaSad/texRivalAngry` の6枚を個別に 3候補ロード → `DramaFaceTex` の裏付けは既存テクスチャ再利用で足りる（§2.4） |
| `loadOne` ラムダ | L665-L686 | GRADIUS テクスチャ用。Drama とは別系統（参照しない） |
| 実行状態変数 | L768-L772 | `storyPage`, `debriefT`, `debriefPage`, `stageNo`(1..3) |
| `showWin` / `goGameOver` 確定 | L1019 | `resolveBattle` 内。DEBRIEF ゲートの入力 |
| STORY 更新 | L1073-L1085 | `storyPage < 2`（L1078/L1083）、shot は 1.2s 自動送り |
| SPECIAL → DEBRIEF | L1482 | `specialT > 1.5f` で `debriefPage=0` → `ST_DEBRIEF` |
| DEBRIEF 更新 | L1483-L1497 | `debriefPage < 1`（L1488/L1495）、shot は 0.8s 自動送り、stage1 打ち切り |
| `showEnt` ホワイトリスト | L1639 | C2 で確定。DEBRIEF は実体非描画側 → パネル内描画はガード変更不要 |
| STORY 描画 | L1808-L1843 | ハードコード文言（L1814-L1815 stageName/bossName、L1825-L1839 本文）→ Slice 2 の差し替え対象 |
| DEBRIEF 描画 | L1999-L2019 | ハードコード文言（L2010-L2014）。顔は rina のみ左（L2005-L2008）→ Slice 1b の差し替え対象 |
| shot 保存 | L2064-L2067 | `g1_story/story2/story3`, `g1_debrief`（`debriefT>0.5f`） |
| テクスチャ解放 | L2080-L2088 | `texBg` / 顔6枚。bg_nebula 追加時はこの隣 |

**不変条件**: 上記いずれも「裁定が決まればここを差し替える」点以外は不変。loader core は新規コードの追加のみで構成し、既存行の意味変更は §5 の差し替え点に限定する。

---

## 1. loader core の担当範囲（裁定不変）

### 1.1 範囲に含めるもの（R1-R8 の結果に依存しない）

1. **JSON DOM パーサ**（手書き、UTF-8 透過）: object/array/string/number/bool/null の構造化パース。文字列スクレイピングは禁止（LLM 再生成でキー順が変わるため。pending §3 と同根拠）。
2. **ファイル読込**: `LoadFileText`（raylib）で `docs/drama/stageN.json` 等を読み、候補パスを複数試す（実行ディレクトリ依存の吸収）。失敗時は空を返し、警告1行のみ（REQ-090-07 相当）。
3. **検証（schema §5 の 1-16 をコード側で担保）**: 必須フィールド存在、enum/range の clamp と警告、参照 ID の実在チェック（assets 実在マップのみ）、`todo` ID は参照切れとして扱う。
4. **データ保持**: 起動時に1回だけロードし、`dramaOk[3]` + シーン配列を保持。以後の描画は保持データを参照するのみ（毎フレームのファイル読込なし）。
5. **テクスチャ解決**: `chars[].id/expr` → 既存の6枚テクスチャへの写像（§2.4）。bg は R3 差し替え点（§5.2）で、未裁定の間は検証のみ。
6. **フォールバック契約**: ロード失敗・検証失敗（必須欠落）時は当該ステージの `dramaOk` を false とし、描画側は**現行ハードコード分岐をそのまま**使う。1シーンだけ壊れても他シーンは使えるよう、欠落はシーン単位で落とす（§2.6）。

### 1.2 範囲に含めないもの（裁定依存 or 後続 Slice）

| 項目 | 扱い | 根拠 |
|---|---|---|
| STORY/briefing 描画 | **Slice 2 に分離**（§3）。loader core は briefing シーンもパース・検証するが描画はしない | R5 差し替え点。Slice 1b のブロッカーにしない |
| midbattle オーバーレイ表示・fx 適用 | パース・検証・保持のみ。表示は後続（R4） | pending §4.4 推奨と一致 |
| BGM 切替 | しない（REQ-090-05）。`bgm` は検証のみ | pending §3 手順2 |
| 行単位送り・`wait` の消費 | 保持のみ。消費は R1 差し替え点 | §5.1 |
| 敗北時 JSON 流用 | ゲートは R2 差し替え点。未裁定の間は win のみ有効化する形で実装する（推奨 A を既定に置く。裁定で変わる場合は差し替え） | §5.1 |
| 未登録アセット昇格 | しない（R6）。実在マップ16件のみ解決対象 | §1.3 検証結果 |
| rival 立ち絵の DEBRIEF 表示可否 | `chars[]` 通り描画するコードを書く。hide は R7 差し替え点（フィルタ1条件） | §5.3 |
| speech の表示書式 | `speaker:「text」` の書式化1箇所に閉じる。プレート化は R8 差し替え点 | §5.3 |

### 1.3 DEBRIEF 描画へのデータ経路（Slice 1b）

```
起動時 (main, テクスチャロード直後)
  LoadDramaAssets()        → assets 実在マップ (bg / chars / bgm / se) の ID→path
  LoadDramaStage(1..3)     → StageData { id, title, boss, scenes[] } ×3
  dramaOk[n]               → true/false（必須欠落時は false、シーン単位で落とした分は欠落リスト付き）

ST_DEBRIEF 描画 (L1999-2019)
  scene = DramaFindScene(stageNo, "debriefing", debriefPage)   // index = debriefPage+1
  if (useJsonDebrief)  // ゲートは §5.1 (R2/R1 の合成条件)
      bg 描画      : scene.bg → DramaBgTex()  [R3 差し替え点。未裁定時は texBg のまま]
      立ち絵       : scene.chars[] を DramaFaceTex(id, expr) で解決し pos 別に描画
      本文         : scene.lines[] を積み上げ描画 (書式は §5.3 / R8)
  else
      現行ハードコード (L2005-2014) を変更なしで実行
```

- `useJsonDebrief` の既定（未裁定時）: `dramaOk[stageNo-1] && showWin && scene != null`。
- フォールバックは「ステージ丸ごと」ではなく「シーン単位」: 当該シーンが検証で落ちていればそのページだけハードコード。ただし現行ハードコードは2ページ固定文言であり、ページ数不一致時はページ数自体をハードコード側に合わせる（§5.1 の R1 差し替え点で一般化）。
- 描画座標・パネル・フッタ・「決定で次へ」・ページカウンタは**既存コードを流用**し、差し替えるのは「立ち絵の解決」と「本文の行生成」の2点だけにする。

---

## 2. 関数シグネチャと疑似コード（loader core）

配置方針: 既存 struct 群（L21-L26）の直後〜`enum State`（L29）の前後に Drama 構造体とパーサを置き、`main` 内のテクスチャロード部（L586 付近）にロード呼び出しを足す。描画ヘルパーは描画ブロックの直前（`SaveShot` L525 付近）に置く。いずれも既存行の意味は変えない。

### 2.1 データ型

```cpp
// ---- DRAMA-1 loader core (裁定不変) ----
struct DramaChar { std::string id, expr, pos; };              // schema §3-4
struct DramaLine { std::string type, speaker, text; float wait = 0; }; // §3-5
struct DramaScene {
    std::string id, phase, bg, bgm;
    int index = 0, total = 0;
    float fxFlash = 0, fxShake = 0;                            // §3-3 (保持のみ, R4)
    std::vector<DramaChar> chars;                              // §3-4
    std::vector<DramaLine> lines;                              // §3-5
    bool dropped = false;                                      // 検証落ち時のマーカ
};
struct DramaStage {
    std::string id, title, boss;
    std::vector<DramaScene> scenes;
    bool ok = false;                                           // 必須欠落時は false
};
```

- `lines[].wait` は保持するが消費しない（R1 差し替え点で消費側を足す）。
- `fx` も保持するが適用しない（R4 差し替え点で SPECIAL 描画に配線）。
- `speaker` は narration では空文字（schema 上 narration に speaker は無い）。

### 2.2 JSON DOM パーサ（手書き・UTF-8 透過）

```cpp
struct JsonVal {
    enum Kind { Null, Bool, Num, Str, Arr, Obj } kind = Null;
    bool b = false; double num = 0;
    std::string s;                       // Str: UTF-8 バイト列そのまま (エスケープは \uXXXX のみ変換)
    std::vector<JsonVal> arr;
    std::vector<std::pair<std::string, JsonVal>> obj;
    const JsonVal* find(const char* key) const;  // Obj 専用。無ければ nullptr
};
struct JsonParser {
    const char* p; const char* end;
    bool skipWs();
    bool parseValue(JsonVal& out);       // object/array/string/number/true/false/null
    bool parseString(std::string& out);  // \" \\ \/ \b \f \n \r \t \uXXXX(→UTF-8)
    bool parseNumber(double& out);
};
bool JsonParse(const char* text, JsonVal& out); // 失敗時は false (例外なし)
```

- 文字列は UTF-8 バイト透過。`\uXXXX` のみ UTF-8 コードポイントへ変換し、サロゲートペアは連結する（日本語テキストは現行 JSON では直書き UTF-8 のため必須ではないが、LLM 再生成時のエスケープ混入に備える）。
- 数値範囲チェックはパーサでは行わず、検証段（§2.3）で clamp する（パーサを汎用に保つ）。
- 見積り: DOM + パーサで約120-160行。

### 2.3 ローダ本体

```cpp
// assets.json の実在マップ (backgrounds / characters / bgm / se の exists:true のみ)
struct DramaAssets {
    std::vector<std::string> bgIds, bgmIds;                    // 解決対象の ID 一覧
    // charId -> 許容 expr 一覧
    std::vector<std::pair<std::string, std::vector<std::string>>> charExprs;
};
bool LoadDramaAssets(DramaAssets& out);              // docs/drama/assets.json 読込+検証
bool LoadDramaStage(int no, DramaStage& out);        // no=1..3 → docs/drama/stageN.json
const DramaScene* DramaFindScene(const DramaStage& st, const char* phase, int index1based);
```

`LoadDramaStage` 疑似コード:

```
for candidate in ["docs/drama/stageN.json", "drama/stageN.json", "stageN.json"]:
    text = LoadFileText(candidate)  // 存在すれば採用、無ければ次候補
if text == null: TraceLog 警告1行; out.ok=false; return false

root = JsonParse(text) or fail → out.ok=false; return false
必須: root.id / root.title / root.boss / root.scenes(array) 欠落 → out.ok=false; return false
out.id/title/boss を代入

for each sceneVal in root.scenes:
    scene を構築 (id, phase, index, total, bg, bgm, fx, chars[], lines[])
    検証 (§2.6 の規則):
      phase ∉ {briefing, midbattle, debriefing}           → scene.dropped = true (警告)
      index/total 非整数 or !(1<=index<=total)            → dropped
      bg ∉ assets.backgrounds                             → dropped
      bgm ∉ assets.bgm                                    → dropped
      chars[].id/expr ∉ assets.characters                 → 当該 char のみ除去 (警告)
      chars[].pos ∉ {left, center, right}                 → 当該 char のみ除去
      fx.flash/shake ∉ [0,1]                              → clamp (警告)
      lines[] 空                                          → dropped
      lines[].type ∉ {narration, speech}                  → 当該 line のみ除去
      lines[].text 空                                     → 当該 line のみ除去
      speech に speaker 空                                → 当該 line のみ除去
      lines[].wait ∉ [0,3]                                → clamp (警告)
      scene.id 重複                                       → 後勝ちシーンを dropped
    除去後 lines が空                                        → dropped
out.ok = (1シーンでも dropped でないものがある)   // 全滅時のみ false
return out.ok
```

- `todo` 配下の ID は実在マップに無いため自動的に参照切れ（§1.3）になる。昇格は R6 差し替え点（assets.json 改訂 + マップ拡張）で対応し、ローダコードは変えない。
- speech の speaker と chars の同名対応は「推奨」警告に留め、落とさない（schema §5-14）。

### 2.4 テクスチャ解決

```cpp
// 既存テクスチャ (L630) の再利用のみ。新規ロードはしない (R6 既定)
Texture2D DramaFaceTex(const char* id, const char* expr, bool& has);
//   rina/normal→texRina, rina/smile→texRinaSmile, rina/angry→texRinaAngry, rina/sad→texRinaSad
//   rival/normal→texRival, rival/angry→texRivalAngry
//   それ以外 (todo/未登録) → has=false (描画側はキャラを描かない。テキストは描く)

// [R3 差し替え点] 現行は未ロード。裁定=JSON優先なら bg_nebula を3候補ロードする1箇所だけ増える
Texture2D DramaBgTex(const char* bgId, bool& has);
//   bg_space_rich → texBg (既存), bg_nebula → texNebula (新規は差し替え点), それ以外 → has=false
```

- `DramaFaceTex` は「無い表情を要求されても has=false + 描画スキップ」で安全に落とす。rina/sad は JSON 未使用だが lose 経路の既存描画（L2007）とは独立に解決可能にしておく。
- `DramaBgTex` は**グローバル `texBg` を上書きしない**（毎フレーム描画 L1609 に影響させない）。シーン描画時のみ draw-local で使う（§5.2）。

### 2.5 描画ヘルパー（DEBRIEF 用）

```cpp
// DEBRIEF パネル内 (L1999) から呼ばれる。既定書式は R8 差し替え点
void DramaDrawChars(const DramaScene& sc, bool allowRival); // allowRival は R7 差し替え点
void DramaDrawLines(const DramaScene& sc, Font& font, int x0, int y0, float dy);
```

`DramaDrawLines` 疑似コード（既定 = 推奨 §5.3）:

```
y = y0
for line in sc.lines:
    if line.type == "speech":
        jp::TextC(font, TextFormat("%s:「%s」", speaker, text), W/2, y, 20, WHITE)
    else: // narration
        jp::TextC(font, text, W/2, y, 18, LIGHTGRAY)
    y += dy
```

### 2.6 フォールバック規則（loader core の不変契約）

| 失敗レベル | 動作 |
|---|---|
| ファイル不在 / パース失敗 | `dramaOk=false`。そのステージは全てハードコード |
| トップレベル必須欠落 | 同上 |
| シーン単位の検証落ち | そのシーンのみ `dropped`。同ステージの他シーンは有効 |
| 参照切れ char/line | 当該要素のみ除去。シーン自体は（line が残れば）有効 |
| 範囲外数値 | clamp + 警告。シーンは有効 |
| `todo` ID 参照 | 実在マップに無いので参照切れとして除去（§1.3 と一致） |

- 警告は起動時ロード時のみ `TraceLog` に1行ずつ。描画時には出さない（毎フレーム防止）。
- **致命傷にしない**: ローダのいずれの失敗もゲーム進行を止めない。`dramaOk=false` は描画分岐の条件に吸収される。

### 2.7 サイズ見積り（loader core + Slice 1b）

| 区分 | 行数目安 |
|---|---|
| DOM + パーサ | 120-160 |
| `LoadDramaAssets` / `LoadDramaStage` / `DramaFindScene` | 150-200 |
| `DramaFaceTex` / `DramaBgTex` | 20-30 |
| DEBRIEF 描画分岐（Slice 1b 本体） | 60-78 |
| ページ境界の一般化 | 数行 |
| **合計（Slice 1bまで）** | **約350-470** |

- 旧見積り（pending §3 の 250-350）はパーサ+検証を同一に数えたもので、本書は検証の細分化分だけ厚く見積もっている。実実装時の差は検証規則の取捨で吸収可能。

---

## 3. Slice 境界（DEBRIEF=1b / STORY=2 の分離）

### 3.1 Slice 1b（ローダ + DEBRIEF 描画）— 最初に出せる最小単位

- loader core（§2）+ DEBRIEF へのデータ経路（§1.3）。
- STORY 描画（L1808-L1843）は**変更しない**。
- `midbattle` はパース・検証・保持のみ（描画しない。R4）。
- 判定・操作・shot の既存タイミングは不変（`g1_debrief.png` は page1 の JSON 全行積み上げを写す）。

### 3.2 Slice 2（STORY/briefing 描画）— 分離する境界

- 触る場所は STORY 描画ブロック（L1808-L1843）と STORY 更新のページ境界（L1078/L1083）のみ。
- `stageName` / `bossName`（L1814-L1815）は `stage.title` / `stage.boss` から供給する形に置換可能にするが、置換は Slice 2 の判断（既定は `dramaOk` 時のみ置換、失敗時は現行 ternary を流用）。
- `storyPage` は briefing シーンの `index-1` と対応付ける（既存 0/1/2 と JSON の 1/2/3）。
- Slice 1b が先行しても Slice 2 の追加コストは描画分岐のみで、ローダの再設計は不要（これが分離の不変条件）。

### 3.3 分離を壊さないための規則

1. ローダは phase を知らない。phase 別の扱いは描画側の分岐に置く（loader core が briefing/debriefing を区別しないことで Slice 2 の追加が描画側だけで完結する）。
2. ページ数をハードコードする箇所は、Slice 1b では DEBRIEF 更新部（L1488/L1495）の `<1` だけを一般化し、STORY 更新部（L1078/L1083）の `<2` は Slice 2 まで触らない。
3. 描画ヘルパー（§2.5）は phase 非依存に書く（`DramaDrawChars`/`DramaDrawLines` はシーンを受け取るだけ）。Slice 2 はこのヘルパーを STORY 側から呼ぶだけで足りる。

---

## 4. JSON のスキーマ適合検証（実測・変更なし）

検証は本書作成時に再実行した（読取専用）。**JSON 自体の編集は行っていない。逸脱ゼロのため変更不要**（「変更する場合は理由を報告」に対する報告として、変更なしを明記する）。

### 4.1 実行した検証（schema §5 / qa C1-C4・構造検査に対応）

| 検査 | 方法 | 結果 |
|---|---|---|
| C1 パース | `json.load`（stage1-3） | OK（各6シーン） |
| C2 参照切れ | `bg`/`bgm`/`chars.id`/`chars.expr` が実在マップに存在するか | `broken_scene_refs= []`（0件） |
| C3 表情 | rina（normal/smile/angry/sad）/ rival（normal/angry）以外は無いか | 違反0件 |
| C4 wait 範囲 | 全 `lines[].wait ∈ [0,3]` | 違反0件 |
| 構造 | id 一意 / `1<=index<=total` / lines≥1 / fx∈[0,1] / text 非空 / type∈{narration,speech} / pos∈{left,center,right} | `briefing=3, midbattle=1, debriefing=2`（全ファイル同一）|
| アセット実在 | assets.json の `exists:true` 全パスがディスクに存在するか | 16/16 実在（bg2 + chars6 + bgm3 + se5）|

### 4.2 逸脱一覧

**逸脱なし。** 補足として記録する設計上の注意（逸脱ではないがローダが注意すべき点）:

1. `rina/sad` と `pos=center` は JSON 内で未使用。ローダは許容集合として扱い、未使用を理由に落とさないこと（§2.3 の検証は「実在マップに存在」基準であり「JSON 使用実績」基準ではない）。
2. `todo` 配下（`bg_fortress` / `bg_void_core` / `boss_*` 3件 / `rina_serious` / `bgm_boss` / `se_alert` / `se_victory`）は stage JSON から参照されていない。ファイルがディスクにあっても（bg_fortress 等）ローダは解決しない（§1.1-5、§2.3）。
3. `assets.json` の実在マップは16件で全てディスク実在。パスの表記はリポジトリルート相対（`raylib_proto/assets/...`）であり、ローダは `asset_root` を起点に解決する（実行ディレクトリに依存しないよう §2.3 の候補パスで吸収）。

### 4.3 JSON 変更の要否

- **変更不要**。今後台本を変える場合は schema §7 の順序（`short-story.md` → JSON → 表示）を守り、本書のローダ契約（§2）は変更しない。

---

## 5. 裁定差し替え点（R1-R8 → コードの1箇所を指す）

裁定が決まれば「ここを差し替える」だけが変わる箇所を、裁定番号ごとに1行で特定する。未裁定の間は下記の既定（推奨）で実装し、裁定結果への追随は差し替え点のみで完結する設計にした。

### 5.1 ゲート合成（R1 / R2 / R5）

```cpp
// DEBRIEF 描画の入り口 (L1999 直後) に置く1条件
bool useJsonDebrief = dramaOk[stageNo-1] && /* R2 */ showWin
                      && (scene = DramaFindScene(stage, "debriefing", debriefPage+1)) != nullptr;
```

| # | 既定（推奨・未裁定） | 差し替え点 | 覆った場合の変更 |
|---|---|---|---|
| R1 | シーン＝1ページ、全行積み上げ、`wait` 未使用。ページ境界は `debriefPage < sceneCount-1` に一般化（L1488/L1495 の `<1` を置換） | DEBRIEF 更新部のページ境界2箇所 + 描画の行展開（§2.5） | 行単位なら `dramaLineIdx` 状態を DEBRIEF 更新部に足し、`wait` をタイマに配線。shot 自動送り（L1493-1497）の再設計が連動する |
| R2 | win のみ JSON。lose は現行ハードコード（sad 顔 + 敗因 L2007/L2011）維持 | 上記 `useJsonDebrief` の `showWin` 条件1箇所 | lose JSON 化なら条件を外し、代わりに敗北用 debriefing シーンを JSON に追加（台本作業）+ lose 描画分岐を JSON 化 |
| R5 | STORY は Slice 2 に分離（本書 §3.2） | STORY 描画ブロック（L1808-L1843）への同型分岐の追加有無 | 同一チケット化なら §2.5 ヘルパーを STORY 側にも呼ぶだけ（ローダ不変） |

### 5.2 背景（R3）

| # | 既定（推奨・未裁定） | 差し替え点 | 覆った場合の変更 |
|---|---|---|---|
| R3 | JSON 優先。stage1=`bg_space_rich`、stage2/3=`bg_nebula` | `DramaBgTex`（§2.4）の `bg_nebula` 解決 + DEBRIEF/STORY 描画内の draw-local 全面描画1点（`texBg` は上書きしない）+ 解放を L2080 の隣に追加 | HANDOFF 固定なら `DramaBgTex` を常に `texBg` に短絡させるだけ（bg_nebula ロードを削除）。stage1 はどちらの裁定でも同一見た目になる（制御） |

### 5.3 描画詳細（R4 / R6 / R7 / R8）

| # | 既定（推奨・未裁定） | 差し替え点 | 覆った場合の変更 |
|---|---|---|---|
| R4 | midbattle は検証・保持のみ。表示なし | `DramaScene.fxFlash/fxShake` の保持まで。表示配線は無い | オーバーレイ化なら SPECIAL 描画（L1730-1741 付近）への重畳 + fx 適用を追加。ローダ不変 |
| R6 | 昇格なし。実在マップ16件のみ解決 | `LoadDramaAssets` の解決対象（実在マップのみ） | 昇格する ID が決まれば `assets.json` を改訂するだけ。ローダの検証規則は不変（マップに入れば自動で解決可能になる） |
| R7 | `chars[]` 通り表示（rina 左 / rival 右） | `DramaDrawChars` のフィルタ条件1箇所 | rival 非表示なら `id=="rina"` でフィルタ。`s*_debrief_2` は元々 rina のみなので見た目不変（制御） |
| R8 | speech = `speaker:「text」`、narration = 無地（薄色） | `DramaDrawLines` の書式1箇所（§2.5） | プレート化なら描画ヘルパー内のレイアウトだけを置換。本文・フッタ・パネルは不変 |

### 5.4 差し替え点が閉じていることの確認

- R1-R8 の8件は上表の8行に1対1で対応し、いずれも loader core（パーサ・検証・保持）には触れない。
- したがって **裁定は Slice 1b の実装を止めない**。推奨既定で先行実装し、裁定後に該当行だけを差し替える運用が可能。
- ただし R2/R3/R1 は見た目（shot）に直接出るため、先行実装する場合は「推奨既定で実装した」ことをコミットメッセージと shot 証跡で明示すること（裁定なしの先行マージは裁定の代替にならない）。

---

## 6. 検証ゲート（Slice 1b 完了条件）

実装完了の判定に使う。すべて通過して初めて「裁定後に即着手できる状態を維持したまま Slice 1b が終わった」と言える。

| ゲート | 内容 | 合格条件 |
|---|---|---|
| G1 ビルド | 既存手順でビルド | 終了コード0 |
| G2 既存検査 | `test-forms` 等の既存検査 | 14/14（既存基準）|
| G3 shot | shotMode で11枚取得 | `g1_debrief.png` が JSON 本文（積み上げ）になっていること。`g1_story*.png` はハードコードのまま不変であること（Slice 2 未着手の証跡）|
| G4 フィクスチャ | 合成JSON F1-F8（§6.1） | 全て期待動作 |
| G5 QA | qa-checklist C1-C4 / P1-P4 | 全て PASS（§4 の結果が維持されること）|
| G6 フォールバック | stage JSON を一時退避して起動 | ハードコード描画に戻り、クラッシュしないこと |

### 6.1 フィクスチャ F1-F8（loader core の単体検証用）

| # | 入力 | 期待動作 |
|---|---|---|
| F1 | 正常な stage1.json | `dramaOk=true`、debriefing 2シーン解決可能 |
| F2 | ファイル不在 | `dramaOk=false`、ハードコード描画、クラッシュなし |
| F3 | 必須フィールド欠落（title） | `dramaOk=false`、ハードコード描画 |
| F4 | `bg=bg_fortress`（todo ID） | 当該シーン dropped（bg 参照切れ）。他シーンは有効 |
| F5 | `chars[].expr=rina_serious`（todo 表情） | 当該 char のみ除去。line は描画される |
| F6 | `wait=5.0` / `fx.flash=2.0` | clamp され、シーンは有効（落とさない） |
| F7 | 敗北状態で正常 JSON あり | JSON 本文は出ず、sad 顔 + 敗因（L2007/L2011）がそのまま出る（R2 既定の証跡）|
| F8 | シーン id 重複 | 後勝ちシーンを dropped し、先勝ちを保持 |

---

## 7. 残ブロッカー（Claude 裁定項目）

本書のloader coreは裁定なしでも実装可能だが、以下は **見た目の確定に裁定が必要** な項目。優先順の理由は「データの有無 → テクスチャ → 描画意味」の順に上流だから（裁定パケット §TOP-3 と同一の並び）。

| 順 | # | 項目 | ブロッカーの性質 | 既定で進めた場合の扱い |
|---|---|---|---|---|
| 1 | R2 | 敗北時に JSON を使うか | **データブロッカー**: 使うなら敗北用台本の新規作成が前提作業になる（コードでは解消できない） | win のみ JSON で先行可。lose はハードコード維持 |
| 2 | R3 | 背景は JSON 優先か固定か | **見た目ブロッカー**: `bg_nebula` のロード有無と stage2/3 の shot が決まる | JSON 優先で先行可（§5.2 の差し替え点で固定化も可能） |
| 3 | R1 | シーン単位か行単位か（`wait` の扱い） | **状態ブロッカー**: 行単位にすると `dramaLineIdx` と shot タイミングの再設計が要る（唯一、後付けコストが大きい） | シーン＝1ページで先行可。ただし裁定が「行単位」だった場合は DEBRIEF 更新部の手直しが必要 |
| 4 | R5 | STORY を同一チケットに含めるか | スコープブロッカー（Slice 2 の有無のみ） | 分離したまま先行可（§3.2） |
| 5-8 | R4/R6/R7/R8 | midbattle 表示 / 昇格 / rival 表示 / 書式 | いずれも描画ヘルパー内の局所差し替えで吸収可能（§5.3） | 推奨既定で先行可 |

**結論**: loader core + Slice 1b は裁定前に着手可能（§5.4）。裁定が来れば §5 の8行を差し替えるだけで追随できる。ただし R1 が「行単位」に覆った場合だけは、既定実装（シーン単位）の描画・更新部に手直しが入るため、R1 の裁定確認を推奨既定での着手前に挟むことを勧める。

---

## 8. 付記

- 本書は新規ファイルとしてのみ作成された。`HANDOFF.md` / `TASK_QUEUE.md` / `raylib_proto/src/g1_side.cpp` / `docs/drama/*.json` への変更は一切含まない。
- アンカー行番号は作成時点の実測であり、実装着手時に再 grep で再検証すること（§0）。
- 裁定の記録形式は `docs/drama-pending-decisions.md` §5 のチェックリスト欄に一本化する（本書には転記しない）。
