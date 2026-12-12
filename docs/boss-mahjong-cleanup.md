# BOSS-4 ボス麻雀パートへの敵艦混入 — 撤去仕様メモ

- 対象ファイル: `raylib_proto/src/g1_side.cpp`（本メモは新規作成のみ。既存ファイルは変更しない）
- 行番号の基準: **HEAD版（コミット済み）**を主基準とし、作業ツリー（WT）の未コミット差分がある箇所は併記する。実装者（jcode）は作業開始時点のファイルで検索文字列により再特定すること（行番号はずれる）。
- 状態列挙（`enum State`、WT/HEAD共通 L29）:
  `ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_SPECIAL, ST_DISCARD, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER`
  ※ `ST_SHOWDOWN` は存在しない。決着演出は `ST_SPECIAL`。麻雀パートは `ST_DRAFT`（ドラフト）と `ST_DISCARD`（捨て→引き）、決着表示は `ST_SPECIAL`。

## §0 目的

> 「ボスの麻雀パートにも敵戦艦らしきものが動いて紛れ込んでくるんだけど(演出のつもりだろうけど演出になっていない)あれもやめてほしい」

ボス戦の麻雀パート（`ST_DISCARD` の盤面、`ST_DRAFT`、`ST_SPECIAL` の決着表示）に、STG側の敵艦・旗艦・弾・自機といった実体スプライトが紛れ込んで動いて見える。演出として意図されたものではないため撤去する。

達成条件（§2で定義）: **「ボスの麻雀パートに敵戦艦らしきものが紛れ込まない」**。麻雀パートは盤面UI（牌・手牌・文字）のみとし、ボス本体（敵旗艦）の表示は専用STG `ST_BOSS` のみとする。

## §1 混入箇所の一覧

### 1.1 証拠: shots 目視結果

| ファイル | 画面 | 内容 | 判定 |
|---|---|---|---|
| `shots/g1_bossstg.png` | `ST_BOSS`（専用STG） | 右側に赤い敵旗艦（`boss_battle_v2`）・自機・弾・Pカプセルが表示される。正しい表示 | 混入なし（保持すべき基準画面） |
| `shots/g1_discard1.png` | `ST_DISCARD`（麻雀） | 牌14枚＋文字のみ。敵艦スプライトは見えない。ただし半透明パネル（約85%不透明）の下に背景全面テクスチャ＋下部地面帯が透けて見え、上部HUD帯にもSTG背景が残る | 敵艦の混入は画面上なし。背景の透けは §1.3-C |
| `shots/g1_discard2.png` | `ST_DISCARD`（麻雀） | discard1 と同内容（捨て後の手牌）。敵艦スプライトなし | 同上 |
| `shots/g1_special.png` | `ST_SPECIAL`（決着） | 半透明暗転（約47%不透明）の下に背景＋地面帯＋自機/弾等の実体が透けて見える可能性がある構造（§1.3-B）。現行shotでは判別困難なため要再撮影で確認 | 構造上の混入経路あり |
| `shots/g1_draft.png` | `ST_DRAFT`（麻雀） | 牌9枚＋手牌のみ。敵艦なし。ただし全面パネルがほぼ不透明で背景は見えない | 混入なし |
| `shots/g1_boss1.png` / `g1_boss2.png` / `g1_showdown.png` | — | **ファイルが存在しない**（`ls shots/` で不存在を確認）。本仕様書依頼文のファイル名は現行shotsに無い。相当画面は `g1_bossstg.png`（ST_BOSS）／`g1_special.png`（ST_SPECIAL相当）で代替確認する | — |

補足: 現行shotsは未コミット差分込みのビルドで撮影されている可能性があり、上記「混入なし」は現行描画結果の話である。仕組み上の混入条件（§1.2）はHEAD版コードで確定する。

### 1.2 混入箇所（HEAD版・行番号つき全数）

根本原因は1つ: **実体描画ゲート `showEnt` が「除外リスト（ブラックリスト）」定義であり、麻雀画面 `ST_DRAFT` / `ST_DISCARD` / `ST_SPECIAL` が除外対象に入っていない**こと。加えて `ST_BOSS → ST_DISCARD` 遷移時に弾・カプセルが消去されず残留する（動き続ける）こと。

| # | 画面 | HEAD行 | WT行 | 何が描画されているか / 条件 |
|---|---|---|---|---|
| 1 | ゲート定義 | L1636 `bool showEnt = !(st == ST_DEBRIEF \|\| st == ST_ENDING \|\| st == ST_TITLE \|\| st == ST_STORY \|\| st == ST_GAMEOVER);` | L1639 | 除外は5画面のみ。`ST_DRAFT`/`ST_DISCARD`/`ST_SPECIAL` では `showEnt = true` になり、以下の 2〜5 が全部描かれる |
| 2 | `ST_DISCARD` 等すべて（showEnt時） | L1637 `if (showEnt) for (auto &c : caps)` 〜L1647 | L1640〜1650 | カプセル（Pチップ）が移動しながら描画される。`caps` はカプセル生成（L1413等）で追加され、`ST_DISCARD` 中は更新も描画も止まらないため、ST_BOSSから持ち越したカプセルが画面上に静止/残留表示される |
| 3 | `ST_DISCARD` 等すべて（showEnt時） | L1648 `if (showEnt) for (auto &e : enemies)` 〜L1681 | L1651〜1684 | **敵艦スプライトそのもの**（`enemy_0/1/2_v2` またはタイル代替＋枠＋目玉＋HPバー）。`ST_BOSS` 突入時（L1315-1318）`enemies.clear()` されるため通常は空だが、`ST_BOSS` 中に敵が出現する経路を作るとそのまま麻雀画面に持ち越される。ゲート上は混入可能 |
| 4 | `ST_DISCARD` 等すべて（showEnt時） | L1682 `if (showEnt) for (auto &b : bullets)` 〜L1694 | L1685〜1697 | 自弾・敵弾スプライト。`ST_BOSS → ST_DISCARD` 遷移（L1414-1416）で `bullets` が消去されないため、ST_BOSS終端の弾幕が麻雀画面に残り描画される（ユーザーの言う「動いて紛れ込む」主流） |
| 5 | `ST_DISCARD` 等すべて（showEnt時） | L1742 `if (showEnt) {`（自機描画）〜L1763頃 | L1745〜1766 | 自機スプライト（`self_fighter_v3` 等）＋エンジン炎/グロー。麻雀画面の上に自機が残る |
| 6 | 遷移条件（残留の発生源） | L1414-1416: `if (stateT >= bossDurNow) { … st = ST_DISCARD; }` | L1416 | `ST_BOSS` 時間切れ→`ST_DISCARD` 遷移時に `bullets`/`caps`/`enemies` の消去なし。`bossActive` も `true` のまま残る（描画側は `st == ST_BOSS` でガードされるためボス本体は出ないが、状態は残留） |
| 7 | 遷移条件（残留の発生源） | L1021-1022付近 `resolveBattle` → `st = ST_SPECIAL`（HEAD L1021） | L1022-1024 | `ST_SPECIAL` 突入時（HEAD）にも弾等の消去なし。WTでは L1024 に `bullets.clear(); enemies.clear(); caps.clear();` が未コミットで追加済み（§1.4参照） |

### 1.3 混入ではないが「紛れ込み」に見える構造（撤去対象に含めるか実装時に判断）

| # | HEAD行 | WT行 | 内容 |
|---|---|---|---|
| A | L1606 `if (hasBg) DrawTexture(texBg, 0, 0, …)` | L1609 | 背景全面テクスチャは全画面共通で常時描画。HEADでは `bg_space_rich.png`（星雲絵。敵艦・戦艦は含まれないことを目視確認済み）、WTでは `bg_v2.png`（星空のみ、戦艦なし）に差し替え未コミット。麻雀画面ではパネルの下に背景が透ける（§1.1 discard1/2）。「敵戦艦らしきもの」そのものではないため必須撤去対象外。ただし§2の方針どおり麻雀画面は盤面UIのみが理想であり、背景の全面描画を止めるかは任意（任意項目として§3に記載） |
| B | `ST_SPECIAL` 暗転 | L1732 | HEAD: `TexSolid(0,0,W,H,{0,0,0,120})`（alpha 120/255 ≒ 47%不透明）の後に実体描画が来るため、残留した自機・弾・敵が暗転の下で透けて見える。WTでは `gT_Beam` 経由に変更済みだが不透明度は同じ構造。§1.2-1のゲート修正で `ST_SPECIAL` も除外されれば解消する |
| C | L1620（地面帯） | L1623 `TexDraw(gT_Ground, 0, 620, W, 100, …)` | 下部地面帯（y=620-720）は全画面共通。discard1/2の下端にも見える。艦船スプライトではないため混入には当たらない |
| D | L1697 `if (st == ST_BOSS && bossActive)` | L1700 | **ボス本体描画は既に `ST_BOSS` のみガード済みで、麻雀画面には出ない**（疑いの検証結果: 混入経路なし）。`bossActive` が `ST_DISCARD` 中も `true` のまま残るのは状態の残留であり（L1416参照）、描画には影響しない。撤去対象ではない |
| E | L1764〜 `for (auto &p : parts)` / `ftexts` | L1767〜/L1784 | パーティクル・フローティングテキストは全画面で描画更新される（`ST_DISCARD` 中は `rawDt` で減衰更新、L1599-1601）。爆発の残り火花であり艦船ではない。対象外 |

### 1.4 作業ツリーの未コミット差分との関係（重要）

作業開始時点で `raylib_proto/src/g1_side.cpp` には未コミットの変更があり、その中に本件に効く差分が既に含まれている:

- `showEnt` がブラックリスト（HEAD L1636）からホワイトリスト `bool showEnt = (st == ST_FLY || st == ST_ACTION || st == ST_BOSS);`（WT L1639、コメント「BOSS-4: 実体描画はホワイトリスト FLY/ACTION/BOSS のみ（麻雀画面 DRAFT/DISCARD/SPECIAL 除外）」）に変更済み。
- `resolveBattle`（WT L1024）に `bullets.clear(); enemies.clear(); caps.clear();` 追加済み。
- `endDiscardCycle`（WT L1438）に `bullets.clear(); caps.clear();` 追加済み（ただし `enemies.clear()` は無い）。
- 背景差し替え（`bg_space_rich` → `bg_v2`、WT L590-594）等も未コミット。

つまり本仕様の「撤去方針（§2）」の大半はWT差分として既に存在するが、コミットもビルドもshot再撮影もされていないため、**未確定**である。本メモはその差分を正として固定する仕様であり、実装者は §3 の検索文字列で現行ファイルの状態を確認したうえで、不足分（§2-3の `enemies.clear()` 追加、§2-4の確認）だけを足すこと。既存のWT差分を巻き戻してはいけない。

## §2 撤去方針

原則: **麻雀パートは盤面UIのみ。ボス本体の表示は `ST_BOSS`（専用STG）のみ。**

1. **実体描画ゲートをホワイトリスト化する**: `showEnt` は `ST_FLY` / `ST_ACTION` / `ST_BOSS` のときだけ `true`。`ST_DRAFT` / `ST_DISCARD` / `ST_SPECIAL`（および既存除外5画面）では `false`。これにより §1.2 の #2（caps）#3（enemies）#4（bullets）#5（自機）の全描画が麻雀・決着画面で止まる。描画コード自体は削除せず、ゲート条件だけを変更する（ST_BOSS側の表示は不変）。
2. **ボス本体描画は現行どおり維持する**: `if (st == ST_BOSS && bossActive)`（HEAD L1697 / WT L1700）＝ `gT_BossBack` 背景＋`texBossBattle`/`texBoss` 本体＋HPバーは `ST_BOSS` でのみ描画される。麻雀画面には出さない（現状どおり）。この分岐への変更は不要。
3. **遷移時の残留実体を消去する**（ゲートで見えなくするだけでなく、再突入時のゴミ残留も防ぐ）:
   - `ST_BOSS → ST_DISCARD` 遷移時（HEAD L1414-1416）: `bullets.clear(); caps.clear(); enemies.clear();` を追加。
   - `ST_DISCARD → ST_BOSS` 復帰時（`endDiscardCycle`、HEAD L1437）: `bullets.clear(); caps.clear(); enemies.clear();` とする（WT L1438 は `enemies` 欠落のため1つ追加）。
   - `resolveBattle` → `ST_SPECIAL` 突入時（HEAD L1021-1022）: `bullets.clear(); enemies.clear(); caps.clear();` を追加（WT L1024 に既存）。
4. **背景テクスチャ（§1.3-A）は任意**: 現行 `bg_v2.png` は星空のみで艦船を含まないため撤去必須ではない。麻雀画面で背景を完全に止めたい場合は `ST_DISCARD`/`ST_DRAFT`/`ST_SPECIAL` 時に `DrawTexture(texBg…)` をスキップするガードを追加してよいが、その場合もパネルの半透明の下地として背景が要る画面（タイトル等）には影響させないこと。判断は実装者。既定は「背景は現状維持」。
5. **判定・ゲーム進行への影響なし**: 本件は描画ゲートと遷移時消去のみ。`EvalForm`・捨て/引き・弾幕生成条件・被弾判定には触れない。特に `ST_BOSS` 中の弾幕生成（L1383-1392）・命中判定（L1394-1408）・`bossActive` のライフサイクル（生成L1315、KO時L1401で `false`）は変更しない。

ST_BOSS側を壊さない根拠: 変更は (a) `showEnt` の真理値が変わるのは `ST_DRAFT`/`ST_DISCARD`/`ST_SPECIAL` の3画面のみで、`ST_BOSS` では従来どおり `true`、(b) 遷移時消去は画面遷移の境界でのみ実行され `ST_BOSS` 滞在中の `bullets`/`caps` には影響しない。よって `g1_bossstg.png` 相当の表示（ボス本体・自機・弾幕・カプセル）が維持される。

## §3 実装メモ（jcode向け）

前提: 行番号は作業開始時点の基準。実装時は下の**検索文字列**で現ファイルから再特定すること。WT差分が入っている場合は「済み」項目をスキップし、不足分だけ適用する。コード編集は描画ゲート1行＋遷移時消去の追加のみ。描画ブロックの削除はしない。

### 3.1 検索文字列と対応

| 対象 | 検索文字列 | 対応 |
|---|---|---|
| ゲート定義 | `bool showEnt =` | HEAD版ならブラックリスト定義をホワイトリスト `bool showEnt = (st == ST_FLY \|\| st == ST_ACTION \|\| st == ST_BOSS);` に置換し、直前コメントを `// BOSS-4: 実体描画はホワイトリスト FLY/ACTION/BOSS のみ（麻雀画面 DRAFT/DISCARD/SPECIAL 除外）。背景・UIは不変` にする。WT版（L1638-1639）なら既に済み。確認のみ |
| ST_BOSS→DISCARD遷移 | `st = ST_DISCARD;` を含む行（`discardTurnsLeft = 3` のある行） | そのブロック直後に `bullets.clear(); caps.clear(); enemies.clear();` を追加 |
| DISCARD→BOSS復帰 | `endDiscardCycle` ラムダ内の末尾 / `bullets.clear(); caps.clear();` | `enemies.clear();` を追加して3点セットにする（WT L1438参照） |
| SPECIAL突入 | `resolveBattle` ラムダ内 `st = ST_SPECIAL;` の行 | 直後に `bullets.clear(); enemies.clear(); caps.clear();` を追加（WT L1024参照） |
| ボス本体（変更禁止の確認） | `if (st == ST_BOSS && bossActive)` | このガードはそのまま。削除・条件変更をしない |

### 3.2 やらないこと

- `enemies`/`bullets`/`caps` の描画ループ自体の削除（ゲートで制御する）。
- `ST_BOSS` の弾幕生成・ボス接近/停滞ロジック（`bossX > 950` 等）・HPバー描画への変更。
- 背景テクスチャの差し戻しや削除（§2-4の任意ガード以外）。
- `ST_DRAFT`/`ST_DISCARD`/`ST_SPECIAL` の盤面UI描画（牌・文字・パネル）への変更。

## §4 検証観点（shotで確認すべき点）

ビルドとshot実行は実装フェーズで行う。本仕様の検証観点は以下:

1. `g1_discard1.png` / `g1_discard2.png`（`ST_DISCARD`）: 牌と文字のみ。敵艦・自機・弾・カプセルのスプライトが画面内に**1つも無い**こと（従来のST_BOSS残留弾が見えていた条件で再撮影）。
2. `g1_bossstg.png`（`ST_BOSS`）: 敵旗艦スプライト・自機・弾幕・カプセルが従来どおり表示されること（撤去で壊れていないことの対照）。
3. `g1_special.png`（`ST_SPECIAL`）: 暗転の下に自機・弾・敵艦が透けて見えないこと。
4. `g1_draft.png`（`ST_DRAFT`）: 従来どおり牌9枚＋手牌のみで、実体が紛れ込んでいないこと。
5. 循環の完走: `ST_BOSS`（時間切れ）→`ST_DISCARD`（捨て3回）→`ST_BOSS` 復帰、および陣形完成→`ST_SPECIAL`→`ST_DEBRIEF` が正常に遷移し、復帰後の `ST_BOSS` で弾幕が従来どおり発生すること（消去が次サイクルの生成を阻害していないこと）。
6. 存在しないファイル名（`g1_boss1.png` 等）での代替確認をしないこと。shot名は現行コードの `SaveShot` 呼び出し（WT L2078-2081: `g1_bossstg.png` / `g1_discard1.png` / `g1_discard2.png` / `g1_special.png`）に合わせる。
