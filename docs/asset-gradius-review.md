# アセット グラディウス適性監査（差し替え対象の確定）

- 監査日: 2026-12-12
- 目的: 全アセットを「グラディウス的横スクロールSTG」にふさわしいか目視監査し、差し替え対象と生成順を確定する（本ドキュメントは分析・整理のみ。画像生成は行っていない）。
- 目視アセット数: **39件**（`raylib_proto/assets/img/*.png` 全件）
- 目視画面数: **shot 11枚 / 画面状態 10種**（TITLE、STORY×3ページ、DRAFT、ACTION、BOSSSTG、BOSS戦、SHOWDOWN、DEBRIEF）
- 差し替え対象: **23件**（優先度 高8 / 中7 / 低8）
- 維持（差し替え不要）: **16件**

## 1. 評価基準（5段階）

各アセットを次の5軸で1〜5評価し、総合を5段階で付けた。UI・人物画など軸が該当しないものは「－」。

1. メカ/兵器として読めるか（単なる図形・単色でないか）
2. ドット絵または精緻なSFグラフィックとして成立しているか
3. 横スクロールSTGの画面で背景・敵・自機として馴染むか
4. 情報量（テクスチャの細かさ）が十分か
5. 色が暗すぎ/単色すぎないか（彩度・コントラスト含む）

判定: 総合4以上=維持、3=条件付き維持または低優先、2以下=差し替え。

## 2. 全アセット評価表（39件）

| # | アセット | メカ/兵器 | ドット/精緻 | STG馴染 | 情報量 | 色 | 総合 | 判定 |
|---|---|---|---|---|---|---|---|---|
| 1 | band_blue.png | 1 | 2 | 2 | 2 | 3 | 2 | 差替(中) |
| 2 | band_dark.png | 1 | 2 | 2 | 2 | 2 | 2 | 差替(中) |
| 3 | beam.png | 1 | 2 | 3 | 1 | 4 | 2 | 差替(高) |
| 4 | bg_nebula.png | 1 | 3 | 2 | 4 | 2 | 3 | 差替(高) |
| 5 | bg_space_rich.png | 1 | 3 | 2 | 4 | 2 | 3 | 差替(低) |
| 6 | boss_back.png | 1 | 1 | 2 | 1 | 1 | 1 | 差替(高) |
| 7 | boss_battle.png | 2 | 2 | 3 | 1 | 2 | 2 | 差替(高) |
| 8 | boss_flagship.png | 5 | 5 | 4 | 5 | 4 | 5 | 維持 |
| 9 | boss_flagship_soft.png | 5 | 5 | 4 | 5 | 4 | 5 | 維持 |
| 10 | bullet_foe.png | 2 | 2 | 3 | 1 | 4 | 2 | 差替(中) |
| 11 | bullet_self.png | 2 | 2 | 3 | 1 | 4 | 2 | 差替(中) |
| 12 | cap_ring.png | 1 | 2 | 2 | 1 | 4 | 2 | 差替(中) |
| 13 | enemy_0.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(高) |
| 14 | enemy_1.png | 1 | 1 | 1 | 1 | 2 | 1 | 差替(高) |
| 15 | enemy_2.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(高) |
| 16 | gauge_bar.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(中) |
| 17 | gauge_bg.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(中) |
| 18 | glow_dot.png | 1 | 2 | 4 | 1 | 4 | 3 | 維持(汎用) |
| 19 | ground_strip.png | 1 | 2 | 2 | 2 | 1 | 1 | 差替(低) |
| 20 | ground_strip_comfy.png | 3 | 3 | 2 | 3 | 2 | 3 | 差替(低) |
| 21 | hp_back.png | 1 | 1 | 2 | 1 | 2 | 1 | 差替(低) |
| 22 | hp_bar.png | 1 | 1 | 2 | 1 | 4 | 2 | 差替(低) |
| 23 | op_rina_angry.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 24 | op_rina_normal.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 25 | op_rina_sad.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 26 | op_rina_smile.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 27 | panel_dark.png | 1 | 2 | 2 | 1 | 2 | 2 | 差替(低) |
| 28 | rival_angry.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 29 | rival_normal.png | － | 5 | － | 5 | 5 | 5 | 維持 |
| 30 | select_frame.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(低) |
| 31 | select_frame_w.png | 1 | 2 | 2 | 1 | 3 | 2 | 差替(低) |
| 32 | self_fighter.png | 2 | 2 | 3 | 1 | 3 | 2 | 差替(高) |
| 33 | star.png | － | 2 | 4 | 1 | 4 | 3 | 維持(汎用) |
| 34 | tile_blue.png | － | 3 | 3 | 2 | 2 | 3 | 維持(意図的UI) |
| 35 | tile_green.png | － | 3 | 3 | 2 | 2 | 3 | 維持(意図的UI) |
| 36 | tile_purple.png | － | 3 | 3 | 2 | 2 | 3 | 維持(意図的UI) |
| 37 | tile_red.png | － | 3 | 3 | 2 | 2 | 3 | 維持(意図的UI) |
| 38 | title_logo.png | － | 4 | 4 | 3 | 4 | 4 | 維持 |
| 39 | vignette.png | － | 3 | 3 | 1 | 1 | 3 | 維持(汎用) |

## 3. 画面ごとの指摘（shot 11枚）

| shot | 画面 | グラディウス的でない箇所 | 関連する差し替え対象 |
|---|---|---|---|
| g1_title | TITLE | 背景の紫緑ネビュラが彩度過剰。中央が無地ネイビー帯でメカ要素ゼロ。上部5ゲージが空の灰色箱で計器に見えない。 | bg_nebula, band_blue, band_dark, gauge_bg, gauge_bar |
| g1_story | STORY 1/3 | 顔グラは良好だが、中央パネルが単色ネイビーで情報量ゼロ。背景ネビュラが文字・顔と彩度で競合。艦船/格納庫の状況画像がない。 | bg_nebula, band_blue, band_dark |
| g1_story2 | STORY 2/3 | 同レイアウト。パネルが画面の大半を占め、のっぺり。上部ゲージの空枠が目立つ。 | bg_nebula, band_blue, band_dark |
| g1_story3 | STORY 3/3 | 同レイアウト。3ページ同一で「出撃前の艦橋/格納庫」感がない。 | bg_nebula, band_blue, band_dark |
| g1_draft | DRAFT | 牌が赤/青/緑/紫のベタ＋漢字で試作カード。画面の8割が無地ネイビー。選択枠が単純矩形。 | band_dark, select_frame, select_frame_w, bg_nebula |
| g1_action | ACTION | 自機が青白い紙飛行機風。敵が赤い魚（目玉2つ）/オレンジ錠剤/紫矢印リングでメカに見えない。弾が10x14の牌チップで小さい。レーザーが画面幅のベタ橙バー。背景ネビュラが明るすぎて視認性を下げ、地面/基地の層がない。右上の旗艦がEarth背景ごと箱に貼られた絵。 | self_fighter, enemy_0, enemy_1, enemy_2, beam, bullet_self, bullet_foe, cap_ring, bg_nebula, boss_back |
| g1_bossstg | BOSSSTG | 自機・敵ウェーブはACTIONと同一問題。右のボスが扁平な赤ダイヤ＋3目玉で重装甲艦に見えない。背景に奥行きがなく基地/地上がない。 | boss_battle, boss_back, bg_nebula, self_fighter, enemy_0/1/2 |
| g1_boss1 | BOSS戦 1/3 | 左右の陣形パネルが無地ネイビー＋単色牌で試作感。右上旗艦insetは精緻だがEarth背景込みの貼り絵。背景が暗く決戦の場の情報がない。 | band_dark, band_blue, select_frame, bg_nebula（旗艦はマスク結線） |
| g1_boss2 | BOSS戦 2/3 | 回戦表示以外はboss1と同一。同上。 | 同上 |
| g1_showdown | SHOWDOWN | 決着画面なのに旗艦が暗部に埋没して見えず、自機も矩形直描き（self_fighter未使用）。赤い敗北テキスト以外の演出情報が少ない。パネル/牌は単色。 | bg_nebula, boss_flagship（視認性）, band_dark, select_frame |
| g1_debrief | DEBRIEF | 顔グラは良好。パネル単色、背景ネビュラ飽和、戦果を示す機体/艦船ビジュアルがない。 | bg_nebula, band_dark |

## 4. 差し替え対象リスト（23件・全項目記載）

> プロンプトは英語40語以内。共通トーン: 16-bit arcade pixel art / Gradius-style / side view / transparent background。

| # | アセット名 | 現状の問題 | 評価点 | 優先度 | 推奨生成プロンプト（英語40語以内） | 使用箇所（画面名） |
|---|---|---|---|---|---|---|
| 1 | self_fighter.png | 青白い紙飛行機風のベタベクター。コックピット・砲口・装甲の情報がなく自機に見えない。 | 2 | 高 | 16-bit pixel art side-view space fighter, Vic Viper style, white and blue hull, orange engine glow, twin lasers, sharp nose, transparent background, crisp pixels, 256x256 | ACTION / BOSSSTG 自機 |
| 2 | enemy_1.png | オレンジの錠剤に茶色矩形。完全な仮図形で兵器に見えない。 | 1 | 高 | 16-bit pixel art side-view enemy drone, brass armored shell, red sensor eye, small thruster, Gradius Bacterion style, transparent background, high detail, 256x256 | ACTION / BOSSSTG 敵kind1 |
| 3 | enemy_0.png | 赤い魚に目玉2つ。コミカルで宇宙兵器に見えない。 | 2 | 高 | 16-bit pixel art side-view alien fighter, red carapace, mechanical wings, single glowing eye, Gradius enemy style, transparent background, crisp detail, 256x256 | ACTION / BOSSSTG 敵kind0 |
| 4 | enemy_2.png | 紫のリング＋矢印。図形の組み合わせで、機体構造がない。 | 2 | 高 | 16-bit pixel art side-view enemy interceptor, purple armored ring hull, arrow fins, cyan engine flame, Gradius style, transparent background, 256x256 | ACTION / BOSSSTG 敵kind2 |
| 5 | boss_battle.png | 扁平な赤ダイヤ＋3目玉＋四角。重装甲艦の情報量ゼロ。 | 2 | 高 | 16-bit pixel art giant battleship boss, side view, dark red armor, three glowing core eyes, cannon turrets, Gradius Big Core style, transparent background, 512x256 | ACTION / BOSSSTG ボス本体 |
| 6 | boss_back.png | 無地ネイビーの矩形。ボス背枠が背景に溶け、枠として読めない。 | 1 | 高 | sci-fi HUD boss frame panel, dark steel plate, red warning lights, rivets, angular border, pixel art, transparent center, 380x120 | ACTION / BOSSSTG ボス背枠 |
| 7 | beam.png | 白黄の縞のみ。画面幅に伸ばすとベタ橙バーになり、発光層・コアがない。 | 2 | 高 | 16-bit pixel art horizontal laser beam, layered white core, cyan and magenta glow, energy pulse, seamless tileable, transparent background, 64x16 | ACTION / BOSSSTG 必殺レーザー |
| 8 | bg_nebula.png | 紫緑に飽和したネビュラ。明るすぎて機体/弾の視認性を下げ、Gradiusの暗い宇宙＋惑星/基地の面構成と不合。 | 3 | 高 | 16-bit pixel art space background, dark starfield, distant planet, subtle purple nebula, parallax layers, Gradius stage backdrop, low saturation, 1280x720 | 全画面背景（TITLE/STORY/DRAFT/ACTION/BOSSSTG/SHOWDOWN/DEBRIEF） |
| 9 | bullet_self.png | 黄色の平たい楕円。エネルギー弾のコア/尾を感じない（通常はtile_redで代用）。 | 2 | 中 | 16-bit pixel art player bullet, bright yellow energy bolt, white core, glow, horizontal, transparent background, 16x8 | ACTION / BOSSSTG 自弾 |
| 10 | bullet_foe.png | 紫の平たい楕円。敵弾が小さい牌チップ代用で、弾幕の意匠がない。 | 2 | 中 | 16-bit pixel art enemy bullet, magenta plasma orb, white core, glow, transparent background, 16x16 | ACTION / BOSSSTG 敵弾 |
| 11 | cap_ring.png | 黄色の輪のみ。オプション/吸引リングとしてのメカ構造がない。 | 2 | 中 | 16-bit pixel art glowing option ring, orange and yellow energy circle, segmented metal, transparent background, 36x36 | ACTION 自機オプション/吸引 |
| 12 | band_blue.png | 青の単純グラデ帯。HUDの金属枠・発光・リベットがない。 | 2 | 中 | sci-fi HUD horizontal band, blue gradient metal, cyan glow edge, pixel art, seamless 1280x260 | TITLE/STORY/DRAFT/BOSS パネル帯 |
| 13 | band_dark.png | 紺の帯に黄線1本。パネル下地が完全に単色。 | 2 | 中 | sci-fi HUD horizontal band, dark steel, gold accent line, subtle rivets, pixel art, seamless 1280x120 | STORY/ACTION/DEBRIEF パネル帯・BOSSSTG帯 |
| 14 | gauge_bg.png | 紺の空箱。5灯ゲージの枠が計器に見えない。 | 2 | 中 | sci-fi HUD gauge slot, dark metal inset, cyan border, pixel art, 190x26 | 全画面 上部ゲージ枠 |
| 15 | gauge_bar.png | 水色のベタ5pxバー。点灯時の発光がない。 | 2 | 中 | sci-fi energy gauge fill, bright cyan gradient, glow, pixel art, 190x5 | 全画面 上部ゲージ点灯 |
| 16 | bg_space_rich.png | bg_nebulaと同系の彩度過剰ネビュラ。未使用の予備。 | 3 | 低 | 16-bit pixel art space background, dark blue starfield, faint magenta nebula, layered parallax, Gradius style, low saturation, 1280x720 | 未使用（予備背景） |
| 17 | ground_strip.png | ほぼ黒の暗いネビュラ帯。地面/構造物として読めない。未使用。 | 1 | 低 | 16-bit pixel art side-view metallic ground strip, dark blue steel plates, rivets, warning stripes, seamless horizontal tiling, 1280x140 | 未使用（下部背景の予備） |
| 18 | ground_strip_comfy.png | 遠近感のある3D金属床。横スクロールの側面地面としては視点が合わない。未使用。 | 3 | 低 | 16-bit pixel art side-view base floor, gray metal panels, pipes, glowing conduits, seamless horizontal strip, Gradius fortress stage, 1280x140 | 未使用（地面の予備） |
| 19 | panel_dark.png | 紺の角丸矩形＋細枠。パネル下地として情報量ゼロ。未使用。 | 2 | 低 | sci-fi HUD panel, dark navy metal, thin cyan border, rivets, subtle texture, pixel art, seamless, 512x512 | 未使用（予備パネル） |
| 20 | hp_back.png | 暗赤のベタ帯。HP枠としての金属/目盛りがない。 | 1 | 低 | sci-fi HUD health bar frame, dark red metal inset, pixel art, 240x12 | ACTION/BOSSSTG/全画面 HP枠 |
| 21 | hp_bar.png | 緑のベタ帯。発光/グラデがない。 | 2 | 低 | sci-fi health bar fill, bright green gradient, glow, pixel art, 240x12 | ACTION/BOSSSTG/全画面 HPバー |
| 22 | select_frame.png | 金の単純矩形枠。選択状態の装飾がない。 | 2 | 低 | pixel art selection frame, gold angular border, corner brackets, transparent center, 170x140 | DRAFT / SHOWDOWN 選択枠（金） |
| 23 | select_frame_w.png | 白の単純矩形枠。同上。 | 2 | 低 | pixel art selection frame, white angular border, corner brackets, transparent center, 170x140 | DRAFT / SHOWDOWN 選択枠（白） |

### 差し替え対象の内訳
- 優先度 高: **8件**（self_fighter, enemy_0, enemy_1, enemy_2, boss_battle, boss_back, beam, bg_nebula）
- 優先度 中: **7件**（bullet_self, bullet_foe, cap_ring, band_blue, band_dark, gauge_bg, gauge_bar）
- 優先度 低: **8件**（bg_space_rich, ground_strip, ground_strip_comfy, panel_dark, hp_back, hp_bar, select_frame, select_frame_w）
- 合計 **23件**

## 5. 維持アセット（16件・理由）

| アセット | 理由 |
|---|---|
| boss_flagship.png / boss_flagship_soft.png | 情報量・装甲ディテールとも最良。艦自体は差し替え不要。ただし Earth 背景が焼き込まれており、箱に入れると貼り絵になるため、マスク/切り抜き結線が必要（コード側課題）。 |
| op_rina_angry / normal / sad / smile.png | 精緻なアニメ調顔グラ。STORY/DEBRIEFの主役として適合。 |
| rival_angry.png / rival_normal.png | 同上。 |
| title_logo.png | ネオンロゴとして完成度が高く、綴りも正常。 |
| tile_red / blue / green / purple.png | 麻雀牌UIとしての意図的デザイン。STG scene assetではなく、Gradius意匠へ寄せるとUIが破綻するため維持。 |
| star.png / glow_dot.png / vignette.png | 汎用パーティクル/グロー/周辺減光。単体の意匠性は不要。 |

## 6. 生成順序（GPU直列・一度に1枚）

優先度の高いシーン資産から作り、最後にUIへ落とす。各生成後に shot へ即時反映して目視確認する。

| 順 | アセット | 優先度 | 理由 |
|---|---|---|---|
| 1 | self_fighter.png | 高 | 自機は画面の主役。最初にGradiusらしさを決める。 |
| 2 | enemy_1.png | 高 | ACTIONで最も多い仮図形。最優先で解消。 |
| 3 | enemy_0.png | 高 | 魚型の違和感が強い。 |
| 4 | enemy_2.png | 高 | 3種目の敵意匠を揃える。 |
| 5 | boss_battle.png | 高 | ボス戦の中心。 |
| 6 | boss_back.png | 高 | ボス本体と同時に枠を整える。 |
| 7 | beam.png | 高 | 画面幅レーザーのベタ感を解消。 |
| 8 | bg_nebula.png | 高 | 全画面の土台。彩度を落とし視認性を確保。 |
| 9 | bullet_self.png | 中 | 自弾のエネルギー感。 |
| 10 | bullet_foe.png | 中 | 敵弾の弾幕意匠。 |
| 11 | cap_ring.png | 中 | オプション/吸引リング。 |
| 12 | band_dark.png | 中 | パネル下地の金属化。 |
| 13 | band_blue.png | 中 | 上部帯の金属化。 |
| 14 | gauge_bg.png | 中 | 計器枠。 |
| 15 | gauge_bar.png | 中 | 計器点灯。 |
| 16 | bg_space_rich.png | 中 | 予備背景を同トーンで統一。 |
| 17 | ground_strip.png | 低 | 下部地面の予備。 |
| 18 | ground_strip_comfy.png | 低 | 側面視点の地面へ作り直し。 |
| 19 | panel_dark.png | 低 | 予備パネル。 |
| 20 | hp_back.png | 低 | HP枠。 |
| 21 | hp_bar.png | 低 | HPバー。 |
| 22 | select_frame.png | 低 | 金選択枠。 |
| 23 | select_frame_w.png | 低 | 白選択枠。 |

## 7. 正しさ検査

- 目視アセット数: **39**（`raylib_proto/assets/img` のPNG全件と一致）
- 目視画面数: **11 shot / 10 画面状態**
- 差し替え対象件数: **23**（内訳 高8・中7・低8）
- 差し替えリストの必須項目欠け: **0件**（23件すべてに アセット名／問題／評価点／優先度／プロンプト／使用箇所 を記載）
- プロンプト語数: 全件40語以内
- TASK_QUEUE.md: FB残件節末尾へ1行追記のみ。Done節（L14-21）は無変更。

## 8. 目的達成検査（ユーザー原文との突合）

- 「スクショをもっと解析して」→ **達成**。shot 11枚すべてを目視し、第3節「画面ごとの指摘」に11行の指摘を記載。
- 「グラディウスにはふさわしくないようなアセットがあったらすべて差し替える」→ **達成**。39件を全件評価し、不適格23件を第4節に漏れなく列挙（高8・中7・低8）。維持16件は第5節に理由付きで明記。

## 9. 申送り（コード結線側）

- SHOWDOWN の自機は `g1_side.cpp` 内で矩形直描き（`TexSolid`）されており、`self_fighter.png` が使われていない。差し替え後も見えないため、jcode側で結線が必要。
- 通常弾は `tile_red` / `tile_purple` を芯に使用しており、`bullet_self` / `bullet_foe` はフォールバック。弾を差し替える場合は描画側の参照先変更が必要。
- `boss_flagship.png` は Earth 背景込みの1024x576。箱表示では背景ごと貼り付くため、切り抜き版またはマスク描画が望ましい。
- `bg_space_rich` / `ground_strip` / `ground_strip_comfy` / `panel_dark` / `boss_flagship_soft` は現行コードから参照されていない（未使用）。
