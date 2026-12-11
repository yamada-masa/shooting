# R2レビュー: アセットロール (意図突合・矩形・typo)

立場: 独立レビュー R2 / アセット監査。コード読取のみ、修正なし。
日時: 2026-12-11 / 対象リポジトリ: `C:/Users/mys05/project/shooting/shooting`

## 対象
- `docs/fb-tasks.md` T3 (線色全廃テクスチャ化) DoD: R2が「線色直描き残存なし」と判定＋shot8枚
- `docs/asset-intent.md` (意図マップ正本) / `docs/asset-check.md` (2026-12-06 18:30 ALL OK) / `docs/review-matsuyama.md` NG3・NG5
- `shots/g1_*.png` 10枚
- `raylib_proto/src/g1_side.cpp`: `DrawChipTile` (L78-96)、背景/自機/敵/弾/帯描画 (L1393-1902)、`DrawRectangle/DrawCircle/DrawTriangle/DrawCircleGradient` 残存箇所
- test-forms: 直実行なし (コード無接触・ビルド禁止のため `asset-check.md` 記載を引用)

## 1. asset-intent突合
| アセット | 意図 | shot所見 | 判定 |
|---|---|---|---|
| `bg_nebula.png` RGB 1280x720 | 全画面背景、矩形ベタなし | 全10枚で星雲＋星スクロール確認 | OK |
| `title_logo.png` RGB 1024x576 | 綴りSOARER/SHOOTER、帯文言と重ならない | `g1_title.png` 綴り正、重なりなし。裏に自機透けは帯αの問題でロゴ自体はOK | OK (帯透けは別項) |
| `boss_flagship.png` RGB 1024x576 | FLY/ACTION本体・SHOWDOWN旗艦・接近予告。中央寄り大型、右端切れのみNG | `g1_action.png` 右に旗艦大型表示、`g1_boss1/2/showdown.png` 右上に旗艦。切れ端のみではない | OKだが馴染ませNG (後述) |
| `op_rina_normal/smile/angry` | STORY左・DEBRIEF左、場面対応 | `story=normal / story2=angry / story3=smile` で切替確認。story.md表情表と1話範囲で一致 | OK |
| `op_rina_sad` | DEBRIEF敗北 | `g1_debrief.png` (敗北) 左顔グラ表示あり。sad固有の泣き表現までは本解像度で断定不可 | 条件付OK (要拡大確認) |
| `rival_normal` | STORY右既定 | story/story2/story3全て右に黒長髪赤軍服確認 | OK |
| `rival_angry` | STORY 3話 | 今回shotは1話のみ。3話証跡なし | 未確認 (残件) |
| `tile_red/blue/green/purple` RGBA | 光沢タイル、αで角抜け | `g1_draft.png` 9枚＋手牌4枚で色帯＋英字/漢字表示。矩形感なし | OK |
| `self_fighter.png` RGBA 256 | 自機 | `g1_action.png` 中央左に青色系自機＋グロー確認 | OK |
| `enemy_0.png` | 敵kind0 赤ドローン目玉 | `g1_action.png` 右端赤丸目玉×2確認 | OK |
| `enemy_1/2` | kind1/2 | 出現タイミング次第で今回shotなし | 未shot (asset-check残件どおり、ブロッカー外) |
| SE×5 / `bgm_stage_5min.ogg` | 結線ずみ・無音NG | shot起動のみ。実機鳴動はCY-2範囲 | OK (shot範囲) |

## 2. 矩形残存 (T3 DoD判定)
- `DrawChipTile` (L78-96): `gHasTile` あり時は `DrawTexturePro` でテクスチャ貼付け。なし時のみ `DrawRectangle` フォールバック。現行shotではタイル表示のためテクスチャ経路と判断。フォール백自体の削除までは求めない。
- UI帯の `DrawRectangle` は仕様として許容 (`asset-check.md` テクスチャ全面化の定義: DRAFT/SHOWDOWN牌・チップ、ゲージ・HPバー、STORY/DEBRIEF帯、弾グロー等のUI装飾は意図的矩形)。T3の「線色全廃」は自機・敵・弾・旗艦・顔グラの仮矩形を指すと解釈する。
- その解釈での仮矩形残存:
  - 自機フォールバック矩形 (L1519-1521): `sprited` 時は通らない。shotではスプライト表示のためOK。
  - 敵本体矩形＋目玉 `DrawCircle` (L1452-1460): kind0はスプライト＋発光縁で意匠化ずみ。目は意匠のためOK。ただしコード上に矩形経路自体は残る。
  - 敵弾芯 `tile_purple` 化ずみ (asset-check OK)。自弾は視認性のため発光のみ。矩形脱却維持。
  - SHOWDOWN簡易ボス/自機 (L1770-1781 `DrawRectangleGradientH` 等): `g1_boss1/2/showdown.png` では旗艦画像右上で表示され、簡易矩形は使われていない模様。コード経路は残るがshot上はNGなし。
- よって「自機・敵・弾・旗艦・顔グラが矩形直描きで表示される」残存はshot上なし。T3 DoDの文言どおり「線色直描き残存なし」は **shot判定としては可**。ただしコードGrepでは `DrawRectangle/DrawCircle/DrawTriangle` が多数残るため、「全廃 (Grepゼロ)」の字面では不可。DoD運用は asset-check定義 (UI矩形は仕様) に合わせるべき。

## 3. 松山NG3 (旗艦・閃光) 残存
- `g1_action.png`: 旗艦は大型表示だが、画像矩形の上下辺が星雲と切り分けられ、黒帯状の縁が見える。`asset-intent.md`「矩形のまま貼る場合は背景帯と馴染ませる」に照らし馴染ませ不十分。NG継続。
- 同画面中央の白横線レーザー＋赤帯は露出高め。`flash` 白ベタ (L1536) 上限議論の対象。`pv_check2` ほどの完全ホワイトアウトではないが、旗艦・自機・弾の視認を落とす。NG継続 (P1)。

## 4. typo・重なり・デバッグ帯 (松山NG5)
- typo: TITLE `SPACE SOARER / ARCADE SHOOTER` 正。DRAFT/SHOWDOWNの漢字・英字 (B/D/F/G、一〜九・指令) に誤字なし。
- 重なり: TITLE帯文言とロゴの重なりなし。DRAFT牌の選択枠 (`DrawRectangleLines` GOLD/WHITE) は意図的で可読性を損なわない。
- デバッグ残存 (R2としてNG):
  - 全10枚右下 `SHOT f=… st=… dr=…` (L1902 `shotMode`)。出荷・審査shot分離なし。
  - STORY/DEBRIEF帯中央 `記録中…`。
  - STORY/DEBRIEF中も上部 `SPEED/MISSILE/DOUBLE/LASER/OPTION`＋HPバー残留。HUDレイヤー分離なし。
  - TITLE帯裏の自機透け (帯α不足)。
- これらはアセット欠陥ではなく出荷体裁欠陥だが、R2の「商品に乗る異物」としてNG。

## 総括
テクスチャ化自体は進んだ (顔グラ差分・旗艦・自機・敵・チップ)。typo・重なりもなし。T3の実質 (仮矩形の置換) はshot上達成。だが旗艦馴染ませ・閃光上限・デバッグ帯・HUD分離が残り、松山NG3・NG5は未解消。T3 DoDを「Grepゼロ」と読めば不可、「shot上仮矩形なし」と読めば可のため、DoD文言の明確化も必要。

総合判定: FB対応完了と言えない（残課題: 旗艦帯馴染ませ・閃光上限・SHOT記録中帯の出荷分離・STORY時HUD非表示・TITLE帯不透明化・rival_angry3話証跡・T3-DoD文言明確化）
