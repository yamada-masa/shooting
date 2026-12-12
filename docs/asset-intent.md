# アセット意図マップ（どこに・どう使うか・正しさの基準）

最終更新: 2026-12-11 / R2アセットロール用・shot+ソース突合の正本
> 注記(2026-12-11 DOC-1): 2026-12-11 TEX-1/ASSET-1で `boss_battle.png` 結線とプリミティブAPI 0件化は確認済み（commit `2f9745c`, HANDOFF）。ただしVIS-1（TEX-2〜4）で見た目NGが残るため、下表の「意図」は維持しつつ「現行未解決」として扱う。
> 注記(2026-12-12 統合): `asset-gradius-review.md`（39件評価）を本台帳へ統合。実物41件（監査後に追加された `band_blue_tex.png` / `band_dark_tex.png` を含む）を1行ずつ登録した。既存記述は削除せず、旧画像表（グループ7行）は原文のまま下の「## 画像」節に残置している。

## 全アセット台帳（実物41件）

| ファイル名 | 種別 | 使用箇所（画面名） | 意図 | グラディウス評価（1-5） | 差し替え優先度（高/中/低/維持） |
|---|---|---|---|---|---|
| band_blue.png | UI | TITLE / STORY / DRAFT / BOSS 上部パネル帯 | 青グラデのHUD帯。パネル下地として情報を沈める | 2 | 中 |
| band_blue_tex.png | UI | 未使用（band_blue差し替え用の予備テクスチャ・コード未参照） | 青い回路格子のシームレステクスチャ。帯の金属・発光表現の素材 | 4 | 維持 |
| band_dark.png | UI | STORY / ACTION / DEBRIEF パネル帯・BOSSSTG帯 | 紺の暗色帯＋金ライン。下部・側面パネルの下地 | 2 | 中 |
| band_dark_tex.png | UI | 未使用（band_dark差し替え用の予備テクスチャ・コード未参照） | 暗色八角プレートのシームレステクスチャ。パネル下地の素材 | 4 | 維持 |
| beam.png | エフェクト | ACTION / BOSSSTG 必殺レーザー | 白黄の縞を横に伸ばす発光レーザー。画面幅のビーム | 2 | 高 |
| bg_nebula.png | 背景 | 全画面背景（TITLE / STORY / DRAFT / ACTION / BOSSSTG / BOSS / SHOWDOWN / DEBRIEF） | 星雲の奥行き。地形・敵・自機の後ろに沈む | 3 | 高 |
| bg_space_rich.png | 背景 | drama 1話ブリーフィング/デブリーフィング（assets.json）／g1_side未使用の予備背景 | 暗色宇宙の予備背景。bg_nebulaと同系の奥行き | 3 | 低 |
| boss_back.png | UI | ACTION / BOSSSTG ボス背枠 | ボス本体の背後に敷くHUD枠。ボスを画面の主役として縁取る | 1 | 高 |
| boss_battle.png | 敵 | BOSSSTG / BOSS戦 ボス本体 | ボス戦の主役として視認できる。背景に馴染む | 2 | 高 |
| boss_flagship.png | 敵 | FLY / ACTIONボス本体・SHOWDOWN旗艦・BOSS接近予告 | 旗艦と分かる船体＋赤ビーム。ACTION時は中央寄り大型 | 5 | 維持 |
| boss_flagship_soft.png | 敵 | 未使用（旗艦の切り抜き/軟調版の予備） | 旗艦の軟調版。Earth背景の焼き込みを避ける切り抜き候補 | 5 | 維持 |
| bullet_foe.png | 弾 | ACTION / BOSSSTG 敵弾 | 敵弾の弾幕意匠。紫のプラズマ弾 | 2 | 中 |
| bullet_self.png | 弾 | ACTION / BOSSSTG 自弾 | 自弾のエネルギー感。黄色のボルト | 2 | 中 |
| cap_ring.png | エフェクト | ACTION 自機オプション/吸引リング | オプション/吸引リングとしてのメカ構造 | 2 | 中 |
| enemy_0.png | 敵 | ACTION / BOSSSTG 敵kind0 | 赤い敵機。メカ翼と単眼で兵器として読ませる | 2 | 高 |
| enemy_1.png | 敵 | ACTION / BOSSSTG 敵kind1 | 装甲ドローン。真鍮の殻と赤センサー | 1 | 高 |
| enemy_2.png | 敵 | ACTION / BOSSSTG 敵kind2 | 紫の迎撃機。リング胴と矢羽根の機体構造 | 2 | 高 |
| gauge_bar.png | UI | 全画面 上部ゲージ点灯 | 点灯時の水色発光バー。5灯ゲージの計器表示 | 2 | 中 |
| gauge_bg.png | UI | 全画面 上部ゲージ枠 | 5灯ゲージの空枠。計器として読める金属インセット | 2 | 中 |
| glow_dot.png | エフェクト | 全画面 弾・爆発・星のグロー | 汎用グロー。光点を柔らかく滲ませる | 3 | 維持 |
| ground_strip.png | 背景 | 未使用（下部背景の予備） | 横スクロール下部の地面/構造物帯 | 1 | 低 |
| ground_strip_comfy.png | 背景 | 未使用（地面の予備） | 基地床の側面地面。横スクロール視点の金属床 | 3 | 低 |
| hp_back.png | UI | ACTION / BOSSSTG / 全画面 HP枠 | HPバーの暗赤インセット枠 | 1 | 低 |
| hp_bar.png | UI | ACTION / BOSSSTG / 全画面 HPバー | HP残量の緑発光バー | 2 | 低 |
| op_rina_angry.png | キャラ | STORY 2/3（リナ怒り） | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 5 | 維持 |
| op_rina_normal.png | キャラ | STORYブリーフィング左・DEBRIEF左（既定顔） | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 5 | 維持 |
| op_rina_sad.png | キャラ | DEBRIEF敗北（リナ悲顔） | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 5 | 維持 |
| op_rina_smile.png | キャラ | STORY 3/3・DEBRIEF勝利（リナ笑顔） | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 5 | 維持 |
| panel_dark.png | UI | 未使用（予備パネル） | 紺の角丸パネル下地。情報量のあるHUD下地 | 2 | 低 |
| rival_angry.png | キャラ | STORY 3話（決戦用） | 黒長髪・赤軍服のボス。angryは決戦用（将来） | 5 | 維持 |
| rival_normal.png | キャラ | STORYブリーフィング右（既定） | 黒長髪・赤軍服のボス。angryは決戦用（将来） | 5 | 維持 |
| select_frame.png | UI | DRAFT / SHOWDOWN 選択枠（金） | 金の選択枠。選択状態を装飾で示す | 2 | 低 |
| select_frame_w.png | UI | DRAFT / SHOWDOWN 選択枠（白） | 白の選択枠。非選択/副次選択を示す | 2 | 低 |
| self_fighter.png | 自機 | ACTION / BOSSSTG 自機（SHOWDOWNは矩形直描きで未使用） | 右向き戦闘機。コックピット・砲口・装甲を持つ自機 | 2 | 高 |
| star.png | エフェクト | 全画面 星パーティクル | 8x8の星点。背景の瞬きに使う | 3 | 維持 |
| tile_blue.png | UI | DRAFT牌・ACTION 自機フォールバック | 光沢タイル。αで角が抜けて矩形感が消える | 3 | 維持 |
| tile_green.png | UI | DRAFT牌・ACTION 補給カプセル（P文字） | 光沢タイル。αで角が抜けて矩形感が消える | 3 | 維持 |
| tile_purple.png | UI | DRAFT牌・ACTION 敵弾芯 | 光沢タイル。αで角が抜けて矩形感が消える | 3 | 維持 |
| tile_red.png | UI | DRAFT牌・予備（自弾芯は視認性のため廃止） | 光沢タイル。αで角が抜けて矩形感が消える | 3 | 維持 |
| title_logo.png | UI | TITLE中央 | 綴りSOARER/SHOOTER。帯文言と重ならない | 4 | 維持 |
| vignette.png | エフェクト | 全画面 周辺減光 | 画面四隅を落として中央へ視線を集める | 3 | 維持 |

> 台帳サマリ: 41行 = `raylib_proto/assets/img/*.png` 実ファイル41件。優先度内訳は 高8 / 中7 / 低8 / 維持18。評価1-5は `asset-gradius-review.md` の39件に準拠し、未掲載の `band_blue_tex.png` / `band_dark_tex.png` は本統合時に同一基準で評価した（4=維持）。

> 旧表マーカー(2026-12-12): 以下の「## 画像」節は2026-12-11版の原文保持（グループ表記7行）。現行の正本は上の「全アセット台帳（実物41件）」。既存記述の削除はしていない。

## 画像（raylib_proto/assets/img/）
| ファイル | モード/サイズ | 使う場所 | 意図（どう見えるべきか） | 正しさの基準 |
|---|---|---|---|---|
| bg_nebula.png | RGB 1280x720 | 全画面背景（スクロールなし・透過160で重ね） | 星雲の奥行き。地形・敵・自機の後ろに沈む | 矩形ベタ塗りが見えないこと |
| title_logo.png | RGB 1024x576 | TITLE中央 | 綴りSOARER/SHOOTER。帯文言と重ならない | typoなし・重なりなし（shot目視） |
| boss_flagship.png | RGB 1024x576 | FLY/ACTIONボス本体・SHOWDOWN旗艦・BOSS接近予告 | 旗艦と分かる船体＋赤ビーム。ACTION時は中央寄り大型 | 右端切れ端のみはNG |
| boss_battle.png | （画像） | ST_BOSS戦闘表示（TEX-1/ASSET-1で結線） | ボス戦の主役として視認できる。背景に馴染む | 矩形切り取り跡・無地帯が見えないこと（VIS-1で再確認） |
| op_rina_normal/smile/angry/sad.png | RGB 512x768 | STORYブリーフィング左・DEBRIEF左 | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 現状normalのみ結線・他3種は未結線（残件） |
| rival_normal/angry.png | RGB 512x768 | STORYブリーフィング右 | 黒長髪・赤軍服のボス。angryは決戦用（将来） | 現状normalのみ結線・angryは未結線（残件） |
| tile_red/blue/green/purple.png | RGBA 256x352（αあり隅透明） | 自機・チップ・敵・弾の置換用 | 光沢タイル。αで角が抜けて矩形感が消える | 矩形直描き残存はNG・α無視貼付けはNG |

> superseded(2026-12-11): 「残す矩形はUI装飾として許容」前提は見直し。TEX-1でプリミティブAPIは0件化済みだが、VIS-1で下部無地暗色帯・旗艦矩形切り取り跡・bossstg灰色小矩形がNG。正しさ基準はAPI有無ではなく画面の見た目（黒ベタ禁止/切り取り跡なし）で判定する。

## 音声（raylib_proto/assets/se/・bgm/）
| ファイル | 使う場所 | 意図 | 正しさの基準 |
|---|---|---|---|
| se_decide/draft/laser/bomb/showdown.wav | 決定/ドラフト/レーザー/ボム/決戦 | 操作・戦果の手応え | 無音はNG（実機確認・shotでは起動のみ） |
| bgm_stage_5min.ogg（正） | 全編通しBGM | 306秒フェードなし通し | shot起動OK・実機鳴動はCY-2範囲 |
| bgm_battle.ogg（予備） | 旧BGM | 予備・現行は5min版 | 削除しない |
| bgm_main.wav（土台） | 旧土台 | 予備・現行は5min版 | 削除しない |

## 未結線残件（R2の検出対象）
- tile4枚: 自機（青）のみ使用。チップ・敵・弾は矩形直描きのまま → 要置換
- rina smile/angry/sad・rival angry: 未結線 → 場面対応は将来、現状は残件として明示
- 顔グラ・旗艦・ロゴ・背景はRGB（αなし）のため角丸抜き不可 → 矩形のまま貼る場合は背景帯と馴染ませること
> 2026-12-11追記: TEX-1/ASSET-1で `boss_battle.png` は結線済み。VIS-1未解決（TEX-2〜4）は「結線済みだが見た目NG」の扱いで、R2再判定対象。
> 2026-12-12追記: `asset-check.md` では tile_green（補給カプセル）・tile_purple（敵弾芯）は結線済み、表情差分もSTORY 2/3・3/3・DEBRIEF敗北で確認済み。未使用は `bg_space_rich` / `ground_strip` / `ground_strip_comfy` / `panel_dark` / `boss_flagship_soft` / `band_blue_tex` / `band_dark_tex`。

## R2チェック手順
1. shot各画面で上表の「使う場所」どおりに表示されているか目視
2. 矩形直描き残存（DrawRectangleのみで描かれた自機・敵・チップ・弾）をソースGrepで検出
3. αあり画像がFade/白ベタで潰されていないかソース確認
4. NGは「ファイル名・画面・あるべき姿」を1行で報告

## 未制作アセット（TODO）

統合元: `docs/drama/assets.json` の `todo`（9件）＋ `asset-gradius-review.md` の差し替え対象（23件）。合計32件、全件に英語プロンプト案（40語以内）を記載。

### A. グラディウス差し替え（23件）

| # | アセット名 | 種別 | 優先度 | 使用箇所（画面名） | 英語プロンプト案（40語以内） |
|---|---|---|---|---|---|
| A1 | self_fighter.png | 自機 | 高 | ACTION / BOSSSTG 自機 | 16-bit pixel art side-view space fighter, Vic Viper style, white and blue hull, orange engine glow, twin lasers, sharp nose, transparent background, crisp pixels, 256x256 |
| A2 | enemy_1.png | 敵 | 高 | ACTION / BOSSSTG 敵kind1 | 16-bit pixel art side-view enemy drone, brass armored shell, red sensor eye, small thruster, Gradius Bacterion style, transparent background, high detail, 256x256 |
| A3 | enemy_0.png | 敵 | 高 | ACTION / BOSSSTG 敵kind0 | 16-bit pixel art side-view alien fighter, red carapace, mechanical wings, single glowing eye, Gradius enemy style, transparent background, crisp detail, 256x256 |
| A4 | enemy_2.png | 敵 | 高 | ACTION / BOSSSTG 敵kind2 | 16-bit pixel art side-view enemy interceptor, purple armored ring hull, arrow fins, cyan engine flame, Gradius style, transparent background, 256x256 |
| A5 | boss_battle.png | 敵 | 高 | ACTION / BOSSSTG ボス本体 | 16-bit pixel art giant battleship boss, side view, dark red armor, three glowing core eyes, cannon turrets, Gradius Big Core style, transparent background, 512x256 |
| A6 | boss_back.png | UI | 高 | ACTION / BOSSSTG ボス背枠 | sci-fi HUD boss frame panel, dark steel plate, red warning lights, rivets, angular border, pixel art, transparent center, 380x120 |
| A7 | beam.png | エフェクト | 高 | ACTION / BOSSSTG 必殺レーザー | 16-bit pixel art horizontal laser beam, layered white core, cyan and magenta glow, energy pulse, seamless tileable, transparent background, 64x16 |
| A8 | bg_nebula.png | 背景 | 高 | 全画面背景（TITLE/STORY/DRAFT/ACTION/BOSSSTG/SHOWDOWN/DEBRIEF） | 16-bit pixel art space background, dark starfield, distant planet, subtle purple nebula, parallax layers, Gradius stage backdrop, low saturation, 1280x720 |
| A9 | bullet_self.png | 弾 | 中 | ACTION / BOSSSTG 自弾 | 16-bit pixel art player bullet, bright yellow energy bolt, white core, glow, horizontal, transparent background, 16x8 |
| A10 | bullet_foe.png | 弾 | 中 | ACTION / BOSSSTG 敵弾 | 16-bit pixel art enemy bullet, magenta plasma orb, white core, glow, transparent background, 16x16 |
| A11 | cap_ring.png | エフェクト | 中 | ACTION 自機オプション/吸引 | 16-bit pixel art glowing option ring, orange and yellow energy circle, segmented metal, transparent background, 36x36 |
| A12 | band_blue.png | UI | 中 | TITLE/STORY/DRAFT/BOSS パネル帯 | sci-fi HUD horizontal band, blue gradient metal, cyan glow edge, pixel art, seamless 1280x260 |
| A13 | band_dark.png | UI | 中 | STORY/ACTION/DEBRIEF パネル帯・BOSSSTG帯 | sci-fi HUD horizontal band, dark steel, gold accent line, subtle rivets, pixel art, seamless 1280x120 |
| A14 | gauge_bg.png | UI | 中 | 全画面 上部ゲージ枠 | sci-fi HUD gauge slot, dark metal inset, cyan border, pixel art, 190x26 |
| A15 | gauge_bar.png | UI | 中 | 全画面 上部ゲージ点灯 | sci-fi energy gauge fill, bright cyan gradient, glow, pixel art, 190x5 |
| A16 | bg_space_rich.png | 背景 | 低 | 未使用（予備背景）／drama 1話 | 16-bit pixel art space background, dark blue starfield, faint magenta nebula, layered parallax, Gradius style, low saturation, 1280x720 |
| A17 | ground_strip.png | 背景 | 低 | 未使用（下部背景の予備） | 16-bit pixel art side-view metallic ground strip, dark blue steel plates, rivets, warning stripes, seamless horizontal tiling, 1280x140 |
| A18 | ground_strip_comfy.png | 背景 | 低 | 未使用（地面の予備） | 16-bit pixel art side-view base floor, gray metal panels, pipes, glowing conduits, seamless horizontal strip, Gradius fortress stage, 1280x140 |
| A19 | panel_dark.png | UI | 低 | 未使用（予備パネル） | sci-fi HUD panel, dark navy metal, thin cyan border, rivets, subtle texture, pixel art, seamless, 512x512 |
| A20 | hp_back.png | UI | 低 | ACTION/BOSSSTG/全画面 HP枠 | sci-fi HUD health bar frame, dark red metal inset, pixel art, 240x12 |
| A21 | hp_bar.png | UI | 低 | ACTION/BOSSSTG/全画面 HPバー | sci-fi health bar fill, bright green gradient, glow, pixel art, 240x12 |
| A22 | select_frame.png | UI | 低 | DRAFT / SHOWDOWN 選択枠（金） | pixel art selection frame, gold angular border, corner brackets, transparent center, 170x140 |
| A23 | select_frame_w.png | UI | 低 | DRAFT / SHOWDOWN 選択枠（白） | pixel art selection frame, white angular border, corner brackets, transparent center, 170x140 |

> 補足: `band_blue.png` / `band_dark.png` は、実在する `band_blue_tex.png` / `band_dark_tex.png`（512x256シームレス）を結線する案を優先検討してよい。その場合も本表の意図（金属枠・発光・リベット）を満たすこと。

### B. drama新規制作（assets.json の todo・9件）

| # | ID | 種別 | 由来 | 英語プロンプト案（40語以内） |
|---|---|---|---|---|
| B1 | bg_fortress | 背景 | drama todo | 16-bit pixel art side-view fortress interior, thick armor walls, red alarm lights, cannon silhouettes, twin AI monitors in back, dark sci-fi, cinematic, 16:9, no text |
| B2 | bg_void_core | 背景 | drama todo | 16-bit pixel art void core background, star graveyard, giant pulsing black-purple sphere, swirling digital light streaks, orbiting debris, dark sci-fi, cinematic, 16:9, no text |
| B3 | boss_cruiser_captain | キャラ | drama todo | anime portrait, veteran cruiser captain, gray-streaked beard, scarred uniform, proud expression, normal and angry variants, front bust, transparent background, no text |
| B4 | boss_twin_ai | キャラ | drama todo | anime portrait, twin control AIs, two glowing mechanical faces side by side, blue circuits, synchronized eyes, normal and angry variants, front bust, transparent background, no text |
| B5 | boss_central_persona | キャラ | drama todo | anime portrait, central persona fused with rival red uniform, mechanical humanoid, black-purple cracks, glowing eyes, crumbling human outline, angry expression, front bust, transparent background, no text |
| B6 | rina_serious | キャラ | drama todo（表情差分） | anime portrait, Rina serious expression, silver hair, pilot suit, slightly furrowed brows, firm mouth, same composition and lighting as op_rina_normal, transparent PNG, no text |
| B7 | bgm_boss | 音声（BGM） | drama todo | boss battle BGM, heavy synth bass, tense arpeggios, 80-100 BPM, loopable, 30-60 seconds, dark sci-fi arcade style, no vocals |
| B8 | se_alert | 音声（SE） | drama todo | short two-tone warning beep, high frequency, 0.5 seconds, no loop, arcade sci-fi UI sound |
| B9 | se_victory | 音声（SE） | drama todo | victory jingle, bright rising synth chords, 1.5 seconds, no loop, arcade sci-fi style |

> TODO検査: 32件（A23 + B9）、英語プロンプト案の欠け 0件、全件40語以内。重複なし（AとBに同一ID/ファイル名はない）。
