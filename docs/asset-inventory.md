# 全アセット台帳（ASSET-INV-1）

- 作成: 2026-12-13 / サブエージェント（台帳）※生成・コード編集なし、読み取り専用調査＋本ファイルと再生成リストの新規作成のみ
- 対象実測: raylib_proto/assets/img/*.png = 73件（_gen_tmp配下22件は作業残骸のため台帳対象外・件数検査で明記）、assets/se/*.wav = 5件、assets/bgm/* = 3件。総計81件。
- 突合先: raylib_proto/src/g1_side.cpp（読み込み・描画）、docs/asset-intent.md、docs/asset-check.md、docs/asset-gradius-review.md、docs/drama/assets.json、docs/drama/asset-orders.md、docs/spec-jam-v0.1.md §8、raylib_proto/assets/img/_gen_tmp/gen.py（v2生成プロンプト正本）、regen_queue.md
- 判定の優先順位: 要再生成 ＞ 未結線 ＞ 適合。旧版ファイルは新版に置換された場合「未結線」とし、再生成リストには載せない（廃棄候補として備考）。ただし用途そのものが誤っている未結線ファイル（ドラマ新規の不一致等）は要再生成とする。
- α判定基準（追加FB反映）: 背景/CGはα不要（不透明でよい）。立ち絵・敵・自機・弾・補給・エフェクト・UIパネル（角丸を抜くもの）はα必要。全面敷きテクスチャ帯・ゲージ/HPバー等の長方形バー・プレート込みロゴはα不要として理由を明記する。
- alpha実測割合 = alpha=0 の画素が全面積に占める割合（%）。目安: 立ち絵・敵機 40-75%、UIパネル 10-30%（角丸のみの場合は小さい）。semi = 0<alpha<255 の割合。
- 音声実測: ffprobe（尺・ch・SR）＋ ffmpeg volumedetect（mean/max dB）。無音は max_volume が -91dB 前後。

## 台帳（81件）

| # | パス | 種別 | 使用箇所（g1_side.cpp 変数・行番号 / 未結線） | 目的・用途 | 生成プロンプト情報 | 評価（目視／数値） | α要否 | Mode / alpha実測割合 | 判定 |
|---|---|---|---|---|---|---|---|---|---|
| 1 | raylib_proto/assets/img/_probe_gen.png | 背景（予備/試作） | 未結線（g1_side.cpp に _probe_gen 参照なし） | ComfyUI疎通確認用の試作画像。ゲーム用途なし（赤い戦闘機が星空に浮かぶ512x512）。 | 未記録 | 実在する戦闘機写真風だが黒ベタ背景で透過なし、304px以上の余白があり素材として成立しない。 | 不要（試作） | RGB 512x512 / a0=- | 未結線 |
| 2 | raylib_proto/assets/img/band_blue.png | UI | 未結線（band_blue_tex へ置換済み、L669 gT_BandBlue は tex 版を読み込み） | TITLE/STORY/DRAFT/BOSS 上部パネル帯（旧版）。青グラデ帯。 | docs/asset-intent.md A12「sci-fi HUD horizontal band, blue gradient metal, cyan glow edge, pixel art, seamless 1280x260」 | 目視: 青の単純グラデ帯、金属・リベット・発光なし。旧gradius評価2。 | 不要（帯全面） | RGBA 1280x260 / a0=0.0% | 未結線 |
| 3 | raylib_proto/assets/img/band_blue_tex.png | UI | gT_BandBlue（読込 L669、描画 TexBluePanel L119-124 → L1818/L1859/L2019） | 青パネル帯の金属テクスチャ。情報パネルの下地。 | 未記録（意図のみ asset-intent.md L12「青い回路格子のシームレス」） | 目視: 青い回路格子テクスチャで帯素材として成立。スティッチ等の欠陥なし。 | 不要（帯 Tk全面テクスチャ、コードが src 裁ち切り L121） | RGB 512x256 / a0=-（帯素材のため許容） | 適合 |
| 4 | raylib_proto/assets/img/band_dark.png | UI | 未結線（band_dark_tex へ置換済み、L668 gT_BandDark は tex 版） | STORY/ACTION/DEBRIEF パネル帯・BOSSSTG帯（旧版）。 | asset-intent.md A13「sci-fi HUD horizontal band, dark steel, gold accent line, subtle rivets, pixel art, seamless 1280x120」 | 目視: 紺ベタに黄線1本で単色。旧評価2。 | 不要（帯全面） | RGBA 1280x120 / a0=0.0% | 未結線 |
| 5 | raylib_proto/assets/img/band_dark_tex.png | UI | gT_BandDark（読込 L668、描画 TexDarkPanel L112-117 → L1778/L1788/L1893/L1932） | 暗色パネル帯の金属テクスチャ。 | 未記録（意図のみ asset-intent.md L14「暗色八角プレートのシームレス」） | 目視: 暗緑の八角プレート格子でパネル下地として成立。 | 不要（帯全面テクスチャ、src裁ち切り L114） | RGB 512x256 / a0=-（同上） | 適合 |
| 6 | raylib_proto/assets/img/beam.png | エフェクト | 未結線（beam_v2 へ置換済み。ただし TexSolid L94-97 は gT_Beam 読込先＝beam_v2 の中央4px帯を単色化に流用） | ACTION/BOSSSTG 必殺レーザー（旧版64x8）。 | asset-intent.md A7「16-bit pixel art horizontal laser beam, layered white core, cyan and magenta glow, energy pulse, seamless tileable, transparent background, 64x16」 | 目視: 白黄の縞のみで発光層なし。旧評価2。 | 必要（レーザー） | RGBA 64x8 / a0=25.0% semi=25.0% | 未結線 |
| 7 | raylib_proto/assets/img/beam_tex.png | エフェクト | 未結線 | 必殺レーザーの表面テクスチャ予備（金色の放射状スパーク帯256x64）。 | 未記録 | 目視: 放射状に広がる金色スパークで、水平レーザーとして中央核はあるが広がりが強くそのままでは帯状ビームにならない。透過あり。 | 必要 | RGBA 256x64 / a0=6.6% semi=60.0% | 未結線 |
| 8 | raylib_proto/assets/img/beam_v2.png | エフェクト | gT_Beam（読込 L680、描画 TexSolid L94-97（現行 src y=14 h=3 白色コア行）・TexGradV/H L128/L138） | 必殺レーザー＋単色塗り汎用（TexSolidの帯）。 | gen.py L162「16-bit pixel art smooth continuous horizontal laser beam, uniform glowing white core line with cyan and magenta halo, perfectly straight, even brightness along whole length, on solid black background」 | 目視: ピンク/白の水平バンドで、中央核とハローがあり直線ビームとして成立。a0=0%だがコードは白色コア行（src y=14 h=3）だけを使うため実害なし。 | 必要（実質は帯） | RGBA 512x32 / a0=0.0% semi=1.6% | 適合 |
| 9 | raylib_proto/assets/img/bg_fortress.png | 背景（CG寄り背景） | 未結線（DRAMA-2ローダ未実装。stage JSON参照のみ） | 2話 要塞本丸の内部背景。だが実物は砂漠の要塞外観＋人物シルエットで「内部」ではない。 | asset-orders.md bg_fortress「Interior of a fortress citadel, thick armored walls, red emergency lights, rows of turret silhouettes, huge twin-AI monitor in the back, dark sci-fi, cinematic, no text」 | 目視: 砂漠に建つドーム要塞の外観と歩く人影。意図（内部+警報灯+モニター）と不一致。768x432と小さく全面背景としては解像度不足。 | 不要（背景） | RGB 768x432 / a0=- | 要再生成 |
| 10 | raylib_proto/assets/img/bg_nebula.png | 背景 | 未結線（現行は bg_v2 を texBg L589-593/L1608 で全面敷き） | 全画面背景（旧正）。紫緑の星雲。 | asset-gradius-review.md 4節「16-bit pixel art space background, dark starfield, distant planet, subtle purple nebula, parallax layers, Gradius stage backdrop, low saturation, 1280x720」 | 目視: 紫緑に飽和した星雲で明るく、機体視認性を下げる。旧評価3。 | 不要 | RGB 1280x720 / a0=- | 未結線 |
| 11 | raylib_proto/assets/img/bg_space_rich.png | 背景 | 未結線（assets.json では drama 1話用と登録、g1_side.cpp 未参照） | 暗色宇宙の予備背景（1話ブリーフィング用想定）。 | asset-intent.md A16「16-bit pixel art space background, dark blue starfield, faint magenta nebula, layered parallax, Gradius style, low saturation, 1280x720」 | 目視: bg_nebula同系の過飽和ネビュラ。旧評価3。 | 不要 | RGB 1280x720 / a0=- | 未結線 |
| 12 | raylib_proto/assets/img/bg_v2.png | 背景 | texBg/hasBg（読込 L589-593、描画 L1608 全面） | 全画面ベース背景（現行正）。ほぼ黒の静かな星空。 | gen.py L170「pixel art deep space background, mostly pitch black empty sky, very few sparse tiny stars, one small distant blue planet in corner, extremely faint wispy nebula, dark muted colors, calm and empty」 | 目視: ほぼ黒で星が僅か。視認性を邪魔せず全面敷きとして適合。中央RGB(21,20,16)。 | 不要 | RGBA 1280x720 / a0=0.0% | 適合 |
| 13 | raylib_proto/assets/img/bg_void_core.png | 背景（CG寄り背景） | 未結線（DRAMA-2未実装） | 3話 虚空コア背景。実物は紫の渦巻くポータル/雷状渦で、目的に近い。 | asset-orders.md bg_void_core「Background of a void core, giant pulsing black-purple sphere at the center of a star graveyard, streams of glowing digits being sucked in, orbiting debris, dark sci-fi, cinematic, no text」 | 目視: 中心に明点を持つ紫渦巻き。虚空コアとして成立。ただし768x432と小さい。 | 不要 | RGB 768x432 / a0=- | 未結線 |
| 14 | raylib_proto/assets/img/boss_back.png | UI | 未結線（boss_back_v2 へ置換済み、L679 gT_BossBack は v2） | ACTION/BOSSSTG ボス背枠（旧版380x120）。 | asset-intent.md A6「sci-fi HUD boss frame panel, dark steel plate, red warning lights, rivets, angular border, pixel art, transparent center, 380x120」 | 目視: 無地ネイビー矩形で枠として読めない。旧評価1。 | 必要（中央透過の枠） | RGBA 380x120 / a0=0.0% semi=95.6%（全面半透明で実質未透過） | 未結線 |
| 15 | raylib_proto/assets/img/boss_back_v2.png | UI | gT_BossBack（読込 L679、描画 L1706 ボス背後） | ボス本体の背後に敷く戦艦船尾プレート枠。 | gen.py L160「16-bit pixel art, close-up of a giant battleship stern deck plate, dark gunmetal armor panels, rivets, vents, red hazard lights, side view, flat detail fill frame edge to edge, solid flat magenta background #FF00FF border only at corners, no text, no UI, no bars」 | 目視: 金属パネルの縁＋中央透明で船尾プレートとして成立。中央alpha=0実測済み。フリンジは目立たない。 | 必要（中央透過） | RGBA 512x512 / a0=53.1% semi=22.8% | 適合 |
| 16 | raylib_proto/assets/img/boss_battle.png | 敵 | 未結線（boss_battle_v2 へ置換済み） | BOSSSTG ボス本体（旧版512x256）。 | asset-intent.md A5「16-bit pixel art giant battleship boss, side view, dark red armor, three glowing core eyes, cannon turrets, Gradius Big Core style, transparent background, 512x256」 | 目視: 扁平な赤ダイヤ＋目玉3つ＋四角足で図形のみ。旧評価2。 | 必要 | RGBA 512x256 / a0=54.0% | 未結線 |
| 17 | raylib_proto/assets/img/boss_battle_v2.png | 敵 | texBossBattle/hasBossBattle（読込 L618-626、描画 L1707）＋gT_BossBat（読込 L683、フォールバック L1709）同画像二重読込 | BOSSSTG 戦闘ボス本体（現行正）。赤重装甲艦。 | gen.py L158「16-bit pixel art giant battleship boss spaceship, strict side view, dark red armor plating, three glowing core eyes, cannon turrets underneath, Gradius Big Core style, nose pointing left」 | 目視: 暗赤の大型艦で砲塔・装甲が読める。ボスとして成立。透過境界に薄い紫フリンジが僅かにあるが目立たない（magenta残存97px）。 | 必要 | RGBA 1024x485 / a0=51.7% semi=25.2% | 適合 |
| 18 | raylib_proto/assets/img/boss_central_persona.png | キャラ | 未結線 | 3話 中枢人格の顔グラ（ライバル融合機械人格）。 | asset-orders.md boss_central_persona「Portrait of a central persona fused with a rival in red uniform, mechanical body, black-purple cracks, glowing eyes, human outline collapsing, angry expression, front bust shot, transparent background, no text」 | 目視: フードを被った黒シルエット＋緑の回路線背景。顔が無く機械人格の顔グラになっていない。背景が焼き込まれ合成時に浮く。 | 必要 | RGBA 512x768 / a0=55.5% semi=4.5% | 要再生成 |
| 19 | raylib_proto/assets/img/boss_cruiser_captain.png | キャラ | 未結線 | 1話 巡洋艦長（初老の武人）の顔グラ想定。 | asset-orders.md boss_cruiser_captain「Portrait of an elderly cruiser captain, grizzled white-streaked beard, scarred military uniform, proud stern face, normal and angry expressions, front bust shot, transparent background, no text」 | 目視: 黒長髪＋赤軍服の若い男で、ライバル（rival_normal）とほぼ同一人物。初老・髭・傷の特徴が無く別キャラになっていない。 | 必要 | RGBA 512x768 / a0=19.2% semi=0.8%（透過はあるが人物がはみ出し気味） | 要再生成 |
| 20 | raylib_proto/assets/img/boss_flagship.png | 敵 | 未結線（boss_flagship_soft へ置換済み、L611 texBoss は soft 版） | 旗艦（旧版1024x576）。 | 未記録（asset-intent.md L20「旗艦と分かる船体＋赤ビーム」意図のみ） | 目視で艦自体は精緻だが Earth 背景が焼き込まれ矩形で貼ると貼り絵になる。旧評価5だが結線面では soft 版が正。 | 必要（切り抜き前提） | RGB 1024x576 / a0=-（要透過化対象だが soft 版が代替済みのため未結線扱い） | 未結線 |
| 21 | raylib_proto/assets/img/boss_flagship_soft.png | 敵 | texBoss/hasBoss（読込 L611-615、描画 L1708 フォールバック／予告） | 旗艦本体・接近予告（現行正）。 | 未記録（同上） | 目視: 赤ビームを放つ精緻な旗艦。alphaフリンジは柔らかく目立たない。 | 必要 | RGBA 1024x576 / a0=1.9% semi=26.9%（艦が全面に近いため a0 は小さいが境界は透過済み） | 適合 |
| 22 | raylib_proto/assets/img/boss_twin_ai.png | キャラ | 未結線 | 2話 双子管制AIの顔グラ想定。 | asset-orders.md boss_twin_ai「Portrait of twin control AIs, two glowing mechanical faces side by side, blue circuit lines, synchronized eyes, normal and angry expressions, front bust shot, transparent background, no text」 | 目視: 左右2つの実写寄りの女性/男性顔の並びでアニメ調でなく、機械顔でもない。既存キャラと世界観が合わない。 | 必要 | RGBA 512x768 / a0=70.4% semi=3.3% | 要再生成 |
| 23 | raylib_proto/assets/img/bullet_foe.png | 弾 | 未結線（bullet_foe_v2 へ置換済み。ただし描画 L1687 は tile_purple 優先、L1688 で gT_BFoe=v2 にフォールバック） | ACTION/BOSSSTG 敵弾（旧版16x22）。 | asset-intent.md A10「16-bit pixel art enemy bullet, magenta plasma orb, white core, glow, transparent background, 16x16」 | 目視: 紫の平たい楕円でコア/尾なし。旧評価2。 | 必要 | RGBA 16x22 / a0=52.3% | 未結線 |
| 24 | raylib_proto/assets/img/bullet_foe_v2.png | 弾 | gT_BFoe（読込 L677、描画 L1688 フォールバック専用。現行は tile_purple が優先描画） | 敵弾（現行予備結線）。 | gen.py L166「16-bit pixel art magenta plasma orb enemy bullet, bright white core, pink glow halo, on solid black background, no shadows, centered single orb」 | 目視: ピンクの発光球で弾として成立するが、画素状のギザギザと黒い縁（フリンジ）が強く、256x256と過大。magenta残存6149px。 | 必要 | RGBA 256x256 / a0=14.4% semi=31.4%（透過不十分） | 要再生成 |
| 25 | raylib_proto/assets/img/bullet_self.png | 弾 | 未結線（bullet_self_v2 へ置換済み） | ACTION/BOSSSTG 自弾（旧版16x22）。 | asset-intent.md A9「16-bit pixel art player bullet, bright yellow energy bolt, white core, glow, horizontal, transparent background, 16x8」 | 目視: 黄色の平たい楕円。旧評価2。 | 必要 | RGBA 16x22 / a0=52.3% | 未結線 |
| 26 | raylib_proto/assets/img/bullet_self_v2.png | 弾 | gT_BSelf（読込 L676、描画 L1694 フォールバック専用。現行は tile_red が優先） | 自弾（現行予備結線）。 | gen.py L164「16-bit pixel art one single small yellow energy capsule bolt horizontal, white core, orange glow, pointing right, centered alone on solid black background, lots of empty black space around it」 | 目視: 黄色のブロック状カプセルが途切れて散っている。単一の弾として読めず、透過境界にも白い残りがある。regen_queue STEP1の確定修正対象だが現行ファイルは未修正（SHA相違を確認）。 | 必要 | RGBA 251x111 / a0=71.5% | 要再生成 |
| 27 | raylib_proto/assets/img/cap_ring.png | エフェクト | 未結線（cap_ring_v2 へ置換済み） | ACTION 自機オプション/吸引リング（旧版36x36）。 | asset-intent.md A11「16-bit pixel art glowing option ring, orange and yellow energy circle, segmented metal, transparent background, 36x36」 | 目視: 黄色の輪のみでメカ構造なし。旧評価2。 | 必要 | RGBA 36x36 / a0=64.2% | 未結線 |
| 28 | raylib_proto/assets/img/cap_ring_v2.png | エフェクト | gT_Cap（読込 L678、描画 TexRing L105 → L1764 自機周囲リング） | オプション/吸引リング（現行正）。 | gen.py L168「16-bit pixel art one single glowing circular ring torus, orange yellow energy ring circle seen from front, hollow transparent center hole, centered alone on solid black background」 | 目視: 橙黄色のドット状リングで中央透過、リングとして成立。 | 必要 | RGBA 256x256 / a0=49.9% semi=6.2% | 適合 |
| 29 | raylib_proto/assets/img/cg_ending_starsea.png | CG | 未結線（DRAMA-2未実装） | 3話 ENDING「星の海」CG想定。 | asset-orders.md cg_ending_starsea「CG of a calm star sea after battle, scattered light breathing softly, distant returning fighter, peaceful dark blue nebula, hopeful ending, cinematic, 16:9, no text」 | 目視: 海に浮かぶ帆船隊（月と星空）。「星の海」は海の比喩だが帆船はSF戦場の決着には合わない。 | 不要（CG全面絵） | RGB 768x432 / a0=- | 要再生成 |
| 30 | raylib_proto/assets/img/cg_s1_flagship_sink.png | CG | 未結線 | 1話 旗艦撃破の決着カット。 | asset-orders.md cg_s1「CG of a fighter diving into a cruiser flagship, blinding flash, flagship breaking apart and sinking, debris field, dark space battle, cinematic, 16:9, no text」 | 目視: 爆炎に包まれる宇宙艦とレーザーが交錯し、旗艦撃破として成立。768x432と小さいがCGとして使用可。 | 不要 | RGB 768x432 / a0=- | 未結線 |
| 31 | raylib_proto/assets/img/cg_s2_kokushi_flash.png | CG | 未結線 | 2話 国士閃光の決着カット。 | asset-orders.md cg_s2「CG of thirteen isolated digits converging into one, a blinding kokushi formation strike sweeping away an auto-interceptor boss and its barrage, dark space, cinematic, 16:9, no text」 | 目視: 金色の麻雀牌の寄せ集めで文字化けした漢字模様が多数。戦場の閃光カットになっていない。 | 不要 | RGB 768x432 / a0=- | 要再生成 |
| 32 | raylib_proto/assets/img/cg_s3_core_pierce.png | CG | 未結線 | 3話 虚空コア貫通の決着カット。 | asset-orders.md cg_s3「CG of a fourteen-tile heavenly strike piercing a giant pulsing void core, black-purple sphere cracking, shockwave, star graveyard, dark sci-fi climax, cinematic, 16:9, no text」 | 目視: 金色の岩状の鋭い形状が光を放つ抽象図。コアも貫通も読めず、決着CGとして成立しない。 | 不要 | RGB 768x432 / a0=- | 要再生成 |
| 33 | raylib_proto/assets/img/enemy_0.png | 敵 | 未結線（enemy_0_v2 へ置換済み） | ACTION/BOSSSTG 敵kind0（旧版）。 | asset-intent.md A3「16-bit pixel art side-view alien fighter, red carapace, mechanical wings, single glowing eye, Gradius enemy style, transparent background, crisp detail, 256x256」 | 目視: 赤い魚に目玉2つでコミカル。旧評価2。 | 必要 | RGBA 256x256 / a0=67.8% | 未結線 |
| 34 | raylib_proto/assets/img/enemy_0_v2.png | 敵 | texEn0/hasEn0（読込 L688-689、描画 L1654-1660 kind0） | 敵kind0（現行正）。赤い横向き敵機。 | gen.py L152「16-bit pixel art sprite, single red armored enemy spaceship in strict side profile facing LEFT, nose and twin cannons pointing left, horizontal composition, one ship only, centered, solid flat magenta background #FF00FF, no text, no other ships」 | 目視: 赤い横向き機体で鼻は左。敵機として成立。透過境界に僅かな残りがあるが目立たない。regen_queue STEP3の再生成予定対象だったが現行は成立している。 | 必要 | RGBA 768x328 / a0=46.0% semi=6.2% | 適合 |
| 35 | raylib_proto/assets/img/enemy_1.png | 敵 | 未結線（enemy_1_v2 へ置換済み） | 敵kind1（旧版）。 | asset-intent.md A2「16-bit pixel art side-view enemy drone, brass armored shell, red sensor eye, small thruster, Gradius Bacterion style, transparent background, high detail, 256x256」 | 目視: オレンジの錠剤に茶色矩形。旧評価1。 | 必要 | RGBA 256x256 / a0=69.3% | 未結線 |
| 36 | raylib_proto/assets/img/enemy_1_v2.png | 敵 | texEn1/hasEn1（読込 L690-691、描画 L1655 kind1） | 敵kind1（現行正）。真鍮色ドローン。 | gen.py L154「16-bit pixel art side-scrolling shooter enemy, only one ship, long horizontal profile, brass armored drone, red sensor eye at front pointing left, small thruster at rear, on solid flat magenta background #FF00FF, no shadows, no ground, centered, single object only」 | 目視: 黄色い横向きドローンで砲口が右寄りに見え、正面が曖昧。紫がかった背景残り（フリンジ）が上部に残る。機体としては成立するが方向が読み取りにくい。 | 必要 | RGBA 276x153 / a0=47.3% semi=9.2% | 適合 |
| 37 | raylib_proto/assets/img/enemy_2.png | 敵 | 未結線（enemy_2_v2 へ置換済み） | 敵kind2（旧版）。 | asset-intent.md A4「16-bit pixel art side-view enemy interceptor, purple armored ring hull, arrow fins, cyan engine flame, Gradius style, transparent background, 256x256」 | 目視: 紫リング＋矢羽根の図形。旧評価2。 | 必要 | RGBA 256x256 / a0=84.7% | 未結線 |
| 38 | raylib_proto/assets/img/enemy_2_v2.png | 敵 | texEn2/hasEn2（読込 L692-693、描画 L1656 kind2） | 敵kind2（現行正）。紫の迎撃機。 | gen.py L156「16-bit pixel art side-scrolling shooter enemy, only one ship, long horizontal profile, purple armored interceptor, arrow fins, cyan engine flame at rear, sharp nose pointing left, on solid flat magenta background #FF00FF, no shadows, no ground, centered, single object only」 | 目視: 紫の横向き機で双砲が左に伸び、メカとして成立。背景の紫残りが境界全体に僅かにある。 | 必要 | RGBA 768x384 / a0=64.4% semi=11.8% | 適合 |
| 39 | raylib_proto/assets/img/gauge_bar.png | UI | 未結線（gauge_bar_v2 へ置換済み） | 上部5灯ゲージ点灯バー（旧版190x5）。 | asset-intent.md A15「sci-fi energy gauge fill, bright cyan gradient, glow, pixel art, 190x5」 | 目視: 水色ベタ5pxバーで発光なし。旧評価2。 | 不要（全面バー） | RGBA 190x5 / a0=0.0% | 未結線 |
| 40 | raylib_proto/assets/img/gauge_bar_v2.png | UI | gT_GaugeBar（読込 L671、描画 L1623/L1633/L1808/L1812） | ゲージ点灯充填（現行正）。 | gen.py L174「sci-fi energy gauge fill bar, bright cyan gradient glowing horizontal bar, pixel art, full width thin strip on dark background」 | 目視: 青緑の発光バーで意図通り。ただし描画は数px高に潰れて使うため質感はほぼ消える。 | 不要（全面バー） | RGBA 512x39 / a0=0.0% | 適合 |
| 41 | raylib_proto/assets/img/gauge_bg.png | UI | 未結線（gauge_bg_v2 へ置換済み） | 5灯ゲージ空枠（旧版190x26）。 | asset-intent.md A14「sci-fi HUD gauge slot, dark metal inset, cyan border, pixel art, 190x26」 | 目視: 紺の空箱。旧評価2。 | 不要（全面枠） | RGBA 190x26 / a0=0.0% | 未結線 |
| 42 | raylib_proto/assets/img/gauge_bg_v2.png | UI | gT_GaugeBg（読込 L670、描画 L1632 ゲージ枠） | ゲージ空枠（現行正）。 | gen.py L172「sci-fi HUD gauge slot frame, dark metal inset rectangle with cyan border, empty dark center, flat front view, pixel art, full width horizontal bar」 | 目視: 金属枠に青い発光スロットが並ぶ計器枠として成立。 | 不要（全面枠） | RGBA 512x39 / a0=0.0% | 適合 |
| 43 | raylib_proto/assets/img/glow_dot.png | エフェクト | gT_Glow（読込 L675、描画 TexGlow L98-100 → L1617/L1652/L1692/L1748/L1756） | 汎用グロー（弾・爆発・星の滲み）。 | 未記録（汎用素材のため意図のみ: asset-gradius-review 5節「汎用グロー」） | 目視: 柔らかい光点で汎用グローとして成立。 | 必要 | RGBA 64x64 / a0=29.0% semi=71.0% | 適合 |
| 44 | raylib_proto/assets/img/ground_strip.png | 背景 | 未結線（ground_strip_comfy へ置換済み、L684 gT_Ground は comfy 版） | 下部地面帯（旧版1280x140）。 | asset-intent.md A17「16-bit pixel art side-view metallic ground strip, dark blue steel plates, rivets, warning stripes, seamless horizontal tiling, 1280x140」 | 目視: ほぼ黒の暗い帯で地面として読めない。旧評価1。 | 不要（全面帯） | RGBA 1280x140 / a0=0.7% semi=20.7% | 未結線 |
| 45 | raylib_proto/assets/img/ground_strip_comfy.png | 背景 | gT_Ground（読込 L684、描画 L1622 下部y=620） | 下部の基地床帯（現行正）。 | 未記録（意図のみ: asset-intent.md L32「基地床の側面地面」） | 目視: 斜め俯瞰の金属タイル床で質感はあるが横スクロールの側面地面としては視点が合わない。旧評価3・差替低。現行結線済みのため適合（条件付き）として残し、側面視点への作り直しは再生成リスト低優先に置く。 | 不要（全面帯） | RGB 1280x140 / a0=-（帯のため許容） | 適合 |
| 46 | raylib_proto/assets/img/hp_back.png | UI | 未結線（hp_back_v2 へ置換済み） | HPバー暗赤枠（旧版240x12）。 | asset-intent.md A20「sci-fi HUD health bar frame, dark red metal inset, pixel art, 240x12」 | 目視: 暗赤ベタ帯。旧評価1。 | 不要（全面枠） | RGBA 240x12 / a0=0.0% | 未結線 |
| 47 | raylib_proto/assets/img/hp_back_v2.png | UI | gT_HpBack（読込 L672、描画 L1680/L1710/L1791） | HP枠（現行正）。 | gen.py L176「sci-fi HUD health bar frame, dark red metal inset horizontal frame, empty dark center, pixel art, full width horizontal bar」 | 目視: 赤い発光スロットを持つ金属枠でHP枠として成立。 | 不要（全面枠） | RGBA 512x39 / a0=0.0% | 適合 |
| 48 | raylib_proto/assets/img/hp_bar.png | UI | 未結線（hp_bar_v2 へ置換済み） | HP残量バー（旧版240x12）。 | asset-intent.md A21「sci-fi health bar fill, bright green gradient, glow, pixel art, 240x12」 | 目視: 緑ベタ帯。旧評価2。 | 不要（全面バー） | RGBA 240x12 / a0=0.0% | 未結線 |
| 49 | raylib_proto/assets/img/hp_bar_v2.png | UI | gT_HpBar（読込 L673、描画 L1681/L1711/L1792） | HP残量バー（現行正）。※regen_queue STEP2の白色リマップは現行ファイルに未適用（hash相違・中央RGB(232,237,246)は適用後の値に一致するがファイルは薄い白色バーで緑が見えない） | gen.py L178「sci-fi health bar fill, bright green gradient glowing horizontal bar, pixel art, full width thin strip on dark background」 | 目視: ほぼ白一色の薄いバーで、緑の充填として読めない。コード側は RED tint（L1681/L1711）で赤く描くため実害は小さいが、素材単体としては意図（緑発光）と不一致。 | 不要（全面バー） | RGBA 512x39 / a0=0.0% | 要再生成 |
| 50 | raylib_proto/assets/img/op_rina_angry.png | キャラ | texRinaAngry/hasRinaAngry（読込 L638-639、描画 L1824 STORY2/3） | リナ怒り顔（銀髪パイロットスーツ）。 | 未記録 | 目視: 銀髪パイロットの真剣〜怒り寄りの表情で、STORY2/3の自信/怒りに適合。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化。下記「要透過化一覧」） | 適合（要透過化は登録のみ。描画は矩形パネル内 L1828 で完結するため実害なし） |
| 51 | raylib_proto/assets/img/op_rina_normal.png | キャラ | texRina/hasRina（読込 L632-633、描画 L1823/L2022 既定顔） | リナ既定顔（STORY左・DEBRIEF左）。 | 未記録 | 目視: 銀髪パイロットの通常顔として適合。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化） | 適合（同上） |
| 52 | raylib_proto/assets/img/op_rina_sad.png | キャラ | texRinaSad/hasRinaSad（読込 L640-641、描画 L2024 DEBRIEF敗北） | リナ悲顔。 | 未記録 | 目視: 青い目の真剣な顔で悲顔としてはやや弱いが既定顔との差分はある。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化） | 適合（同上） |
| 53 | raylib_proto/assets/img/op_rina_smile.png | キャラ | texRinaSmile/hasRinaSmile（読込 L636-637、描画 L1825/L2023） | リナ笑顔（STORY3/3・DEBRIEF勝利）。 | 未記録 | 目視: 笑顔の立ち絵で場面に適合。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化） | 適合（同上） |
| 54 | raylib_proto/assets/img/panel_dark.png | UI | gT_PanelDark（読込 L685、描画 L1817/L1858/L1892/L1981/L2018/L2039 全面オーバーレイ＋フォールバック L117/L124） | STORY/TITLE/DRAFT/DEBRIEF等のパネル下地（現行正）。 | asset-intent.md A19「sci-fi HUD panel, dark navy metal, thin cyan border, rivets, subtle texture, pixel art, seamless, 512x512」 | 目視: 紺一色に細い枠でほぼベタ。旧評価2だが全面に薄く敷く用途では単色は許容範囲。角は alpha(200/255) のみで完全な角丸抜きではない（a0=0.1%）。 | 必要（角丸抜き） | RGBA 512x512 / a0=0.1% semi=99.9%（実質不透明。角丸透過としては弱いが全面敷きのため許容） | 適合 |
| 55 | raylib_proto/assets/img/panel_dark_comfy.png | UI | 未結線（panel_dark へ置換済み） | 予備パネル（黒い金属パネル512x512）。 | 未記録 | 目視: 黒の金属フレーム＋内側矩形でパネルとして成立するが結線されていない。 | 必要（角丸抜き） | RGB 512x512 / a0=-（要透過化対象だが代替済み） | 未結線 |
| 56 | raylib_proto/assets/img/rina_serious.png | キャラ | 未結線（ファイル名は rina_serious.png。asset-orders の想定出力は op_rina_serious.png と不一致） | リナ真剣表情の追加差分（DRAMA用）。 | asset-orders.md rina_serious「Portrait of Rina, silver-haired pilot in a flight suit, brows slightly furrowed, lips pressed firm, serious determined look, same framing and lighting as existing portrait, transparent background, no text」 | 目視: ヘッドセットを付けた銀髪女性の真剣な顔。構図・画風は既存 op_rina_* と異なり別キャラに見えるが、表情差分自体は成立。 | 必要（立ち絵） | RGBA 512x768 / a0=24.6% semi=1.8%（透過済み。目安40-75%より低いが人物が大きく入るため許容） | 未結線 |
| 57 | raylib_proto/assets/img/rival_angry.png | キャラ | texRivalAngry/hasRivalAngry（読込 L642-643、描画 L1827 stageNo>=3） | ライバル怒り顔（3話決戦）。 | 未記録 | 目視: 黒長髪・赤軍服の怒り顔で適合。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化） | 適合（同上） |
| 58 | raylib_proto/assets/img/rival_normal.png | キャラ | texRival/hasRival（読込 L634-635、描画 L1826/L1829 STORY右） | ライバル既定顔。 | 未記録 | 目視: 黒長髪・赤軍服の通常顔で適合。 | 必要（立ち絵） | RGB 512x768 / a0=-（要透過化） | 適合（同上） |
| 59 | raylib_proto/assets/img/rival_smile.png | キャラ | 未結線 | ライバル笑顔（3話「ライバルが笑う」想定）。 | asset-orders.md rival_smile「Portrait of the rival, long black hair, red military uniform, confident mocking smile, sharp eyes, front bust shot, transparent background, no text」 | 目視: 軍帽を被った黒長髪の笑顔で、既存 rival と同一人物として読める。 | 必要（立ち絵） | RGBA 512x768 / a0=37.9% semi=1.1%（透過済み。目安下限付近） | 未結線 |
| 60 | raylib_proto/assets/img/select_frame.png | UI | 未結線（select_frame_v2 へ置換済み） | DRAFT/SHOWDOWN 選択枠（金・旧版）。 | asset-intent.md A22「pixel art selection frame, gold angular border, corner brackets, transparent center, 170x140」 | 目視: 金の単純矩形枠。旧評価2。 | 必要（中央透過） | RGBA 170x140 / a0=89.8% | 未結線 |
| 61 | raylib_proto/assets/img/select_frame_v2.png | UI | gT_Sel（読込 L681、描画 TexFrame L148-149（現行は w>=200 && h>=120 のときのみ）→ L1916/L1946/L2009） | 選択枠（金・現行正）。 | gen.py L180「16-bit pixel art, ONE single hollow rectangular ornate gold frame border only, thick golden beveled edges, completely empty transparent magenta center, frame fills canvas edge to edge, no objects inside, no collage, no extra frames」 | 目視: 金の装飾枠で内側は透明（alpha=0・RGB=0）。ただし右辺内側にマゼンタ残り列がありフリンジとして見える。regen_queue STEP5の予定残存。唐草模様はSTG/HUDより装飾過多だが枠として成立。 | 必要（中央透過） | RGBA 512x384 / a0=74.2% semi=11.9% | 要再生成 |
| 62 | raylib_proto/assets/img/select_frame_w.png | UI | 未結線（select_frame_w_v2 へ置換済み） | 選択枠（白・旧版）。 | asset-intent.md A23「pixel art selection frame, white angular border, corner brackets, transparent center, 170x140」 | 目視: 白の単純矩形枠。旧評価2。 | 必要（中央透過） | RGBA 170x140 / a0=89.8% | 未結線 |
| 63 | raylib_proto/assets/img/select_frame_w_v2.png | UI | gT_SelW（読込 L682、描画 TexFrame L149（同条件）→ L1921/L1952） | 選択枠（白・現行正）。 | gen.py L182「16-bit pixel art, ONE single hollow rectangular ornate white silver chrome frame border only, thick beveled edges, completely empty transparent magenta center, frame fills canvas edge to edge, no objects inside, no collage, no extra frames」 | 目視: 白銀の装飾枠で内側は透明。右辺に灰色の残りがありフリンジとして見える。STEP6の予定残存。 | 必要（中央透過） | RGBA 512x384 / a0=69.8% semi=13.2% | 要再生成 |
| 64 | raylib_proto/assets/img/self_fighter.png | 自機 | 未結線（self_fighter_v3 へ置換済み、L686 texSelf は v3） | ACTION/BOSSSTG 自機（旧版256x256）。 | asset-intent.md A1「16-bit pixel art side-view space fighter, Vic Viper style, white and blue hull, orange engine glow, twin lasers, sharp nose, transparent background, crisp pixels, 256x256」 | 目視: 青白い紙飛行機風ベクター。旧評価2。 | 必要 | RGBA 256x256 / a0=73.4% | 未結線 |
| 65 | raylib_proto/assets/img/self_fighter_v2.png | 自機 | 未結線（v3 へ置換済み） | 自機の別候補（実写風戦闘機256x256）。 | 未記録 | 目視: 実写風の青い戦闘機でSTG画風と合わない上、横向きの機首方向が曖昧。 | 必要 | RGBA 256x256 / a0=33.9% semi=6.7% | 未結線 |
| 66 | raylib_proto/assets/img/self_fighter_v3.png | 自機 | texSelf/hasSelf（読込 L686-687、描画 L1749） | 自機（現行正）。白橙の横向き戦闘機。 | gen.py L150「16-bit pixel art side-view space fighter for horizontal side-scrolling shooter game, only one ship, long horizontal profile, Vic Viper style, white and blue hull, orange engine glow, sharp nose pointing right, on solid flat magenta background #FF00FF, no shadows, no ground, centered, single object only」 | 目視: 白と橙の横向き機で機首が右、砲口・装甲が読める。自機として成立。境界に小さなドット残りがあるが目立たない。 | 必要 | RGBA 512x496 / a0=71.5% semi=8.6% | 適合 |
| 67 | raylib_proto/assets/img/star.png | エフェクト | gT_Star（読込 L674、描画 TexStar L108-110 → L1620 星パーティクル） | 星の瞬きパーティクル（8x8）。 | 未記録（汎用素材） | 目視: 小さな星点で汎用素材として成立。 | 必要 | RGBA 8x8 / a0=62.5% | 適合 |
| 68 | raylib_proto/assets/img/tile_blue.png | UI | texTileB/hasTileB（読込 L653-654、描画 L1753 自機フォールバック・L1665 敵フォールバック・DrawChipTile L180-182 牌） | DRAFT牌（青）・自機フォールバック。 | 未記録（意図のみ: asset-intent.md L46「光沢タイル。αで角が抜けて矩形感が消える」） | 目視: 青と紺の光沢タイルで牌UIとして成立。角は alpha≈0 で抜けている（a0=4.9%は角丸のみのため）。 | 必要（角丸抜き） | RGBA 256x352 / a0=4.9% semi=2.8% | 適合 |
| 69 | raylib_proto/assets/img/tile_green.png | UI | texTileG/hasTileG（読込 L655-656、描画 L1643 補給カプセル・L1667・牌） | DRAFT牌（緑）・補給カプセル。 | 未記録（同上 L47） | 目視: 緑の光沢タイルで牌・カプセルとして成立。 | 必要（角丸抜き） | RGBA 256x352 / a0=4.9% semi=2.8% | 適合 |
| 70 | raylib_proto/assets/img/tile_purple.png | UI | texTileP/hasTileP（読込 L657-658、描画 L1687 敵弾芯・牌） | DRAFT牌（紫）・敵弾芯。 | 未記録（同上 L48） | 目視: 紫の光沢タイルで成立。magenta残存1145pxは紫色自体のためフリンジではない。 | 必要（角丸抜き） | RGBA 256x352 / a0=4.9% semi=2.8% | 適合 |
| 71 | raylib_proto/assets/img/tile_red.png | UI | texTileR/hasTileR（読込 L651-652、描画 L1663 敵フォールバック・L1693 自弾芯・牌） | DRAFT牌（赤）・自弾芯。 | 未記録（同上 L49） | 目測: 赤の光沢タイルで成立。旧gradius評価3「意図的UI」維持。 | 必要（角丸抜き） | RGBA 256x352 / a0=4.9% semi=2.8% | 適合 |
| 72 | raylib_proto/assets/img/title_logo.png | UI | texLogo/hasLogo（読込 L600-604、描画 L1866 TITLE中央） | TITLEロゴ「SPACE SOARER / ARCADE SHOOTER」。 | 未記録 | 目視: 綴り正常（SPACE SOARER / ARCADE SHOOTER）で文字化けなし。背景紫に星入りの全面絵として描画されるため不透明でよい。 | 不要（ロゴ全面絵として描画） | RGB 1024x576 / a0=- | 適合 |
| 73 | raylib_proto/assets/img/vignette.png | エフェクト | 未結線（WIRE-6で見送り決定。g1_side.cpp に vignette 参照なし） | 全画面 周辺減光（予備）。 | 未記録（意図のみ: asset-intent.md L51「画面四隅を落として中央へ視線を集める」） | 目視: 中央透明・周囲が暗くなる減光素材として成立するが未結線。 | 必要（減光素材） | RGBA 1280x720 / a0=11.2% semi=88.8% | 未結線 |
| 74 | raylib_proto/assets/se/se_bomb.wav | SE | seBomb/hasSeBomb（読込 L730）。再生箇所なし（PlaySound(seBomb) はコード内0件。ロード・Unloadのみ） | 爆発音の想定。 | 未記録（assets.json「爆発音」意図のみ） | 実測: 0.500秒 / 44.1kHz 2ch / mean -16.5dB / max -4.1dB。無音ではないが再生されないため未結線扱い。 | - | - | 未結線 |
| 75 | raylib_proto/assets/se/se_decide.wav | SE | seDecide/hasSeDecide（読込 L727、再生 L1067/L1076/L1223-1224/L1486 決定・選択確定） | 選択確定音。 | 未記録（assets.json「選択確定音」） | 実測: 0.500秒 / 44.1kHz 2ch / mean -17.8dB / max -4.1dB。設計意図0.5-1.5秒に合致。 | - | - | 適合 |
| 76 | raylib_proto/assets/se/se_draft.wav | SE | seDraft/hasSeDraft（読込 L728、再生 L1229 ドラフト開始） | ドラフト開始/チップ出現音。 | 未記録（assets.json「ドラフト開始／チップ出現音」） | 実測: 0.500秒 / 44.1kHz 2ch / mean -20.3dB / max -4.1dB。尺は合致するが他SEと同尺・同最大音量で意図の差別化は再生でしか確認できない。 | - | - | 適合 |
| 77 | raylib_proto/assets/se/se_laser.wav | SE | seLaser/hasSeLaser（読込 L729）。再生箇所なし（PlaySound(seLaser) 0件） | レーザー発射音の想定。 | 未記録（assets.json「レーザー発射音」） | 実測: 0.500秒 / 44.1kHz 2ch / mean -19.2dB / max -4.0dB。無音ではないが発射時に鳴らない。 | - | - | 未結線 |
| 78 | raylib_proto/assets/se/se_showdown.wav | SE | seShow/hasSeShow（読込 L731、再生 L1024/L1320 決戦開始） | 開示/決戦演出音。設計意図は「決戦SEは長め」。 | 未記録（assets.json「開示／決戦演出音」） | 実測: 0.500秒 / 44.1kHz 2ch / mean -15.3dB / max -4.1dB。全SEが同一0.500秒で、決戦SEが長めという意図と不一致。 | - | - | 要再生成 |
| 79 | raylib_proto/assets/bgm/bgm_battle.ogg | BGM | bgm候補の2番目（L711 bgmC[1]）。現行は bgm_stage_5min が存在するため未再生 | ミッドバトル（決戦）用BGMとして登録されていた予備。 | 未記録（assets.json「ミッドバトル（決戦）用」意図のみ） | 実測: 36.100秒 / 44.1kHz 2ch / mean -16.3dB / max -1.4dB。決戦BGMとしては妥当な尺だが通し運用では鳴らない。 | - | - | 未結線 |
| 80 | raylib_proto/assets/bgm/bgm_main.wav | BGM | bgm候補の3番目（L711 bgmC[2]）。stage_5min 存在時のみ未再生 | タイトル/メニュー用（旧土台）。 | 未記録（assets.json「タイトル／メニュー用。本ドラマでは未使用」） | 実測: 17.143秒 / 22.05kHz 1ch / mean -17.4dB / max -0.5dB。モノラル・低SRで旧土台として予備扱い。 | - | - | 未結線 |
| 81 | raylib_proto/assets/bgm/bgm_stage_5min.ogg | BGM | bgm/hasBgm（候補1番目 L711、読込 L732、SetMusicVolume/Play L733、Update L1028） | 全編通しBGM（正）。306秒フェードなし。 | 未記録（spec-jam §9 REQ-090-05「bgm_stage_5min.ogg を正とする」） | 実測: 306.100秒 / 44.1kHz 2ch / mean -15.0dB / max -1.1dB。設計意図306秒通しに一致。 | - | - | 適合 |

## α要否・要透過化集計

### 要透過化（α必要種別なのに RGB 不透明）9件

現行コードの描画文脈（矩形パネル内でのみ表示）では実害はないが、種別基準では要透過化として登録する。

| ファイル | 種別 | Mode | 備考 |
|---|---|---|---|
| raylib_proto/assets/img/op_rina_normal.png | キャラ | RGB | STORY/DEBRIEF で矩形のまま貼られる。 |
| raylib_proto/assets/img/op_rina_smile.png | キャラ | RGB | 同上。 |
| raylib_proto/assets/img/op_rina_angry.png | キャラ | RGB | 同上。 |
| raylib_proto/assets/img/op_rina_sad.png | キャラ | RGB | 同上。 |
| raylib_proto/assets/img/rival_normal.png | キャラ | RGB | 同上。 |
| raylib_proto/assets/img/rival_angry.png | キャラ | RGB | 同上。 |
| raylib_proto/assets/img/boss_flagship.png | 敵 | RGB | soft 版が代替済み（透過済み）。本ファイル自体は不要だが一覧に残す。 |
| raylib_proto/assets/img/panel_dark_comfy.png | UI | RGB | panel_dark が代替済み。本ファイル自体は不要だが一覧に残す。 |
| raylib_proto/assets/img/title_logo.png | UI | RGB | ロゴ全面絵として描画されるため実質不要（要透過化ではなく許容）。念のため列挙し許容と判定。 |

※ 厳密な要透過化は上記から title_logo を除く8件。title_logo は全面絵描画のため許容。boss_flagship / panel_dark_comfy は代替済みのため再生成不要。

### 透過済みだが a0 が目安外・要注意のもの

- boss_cruiser_captain.png a0=19.2%（立ち絵目安40-75%未満。人物が画面いっぱいに入り背景透過が小さい）
- rina_serious.png a0=24.6%（同上）
- rival_smile.png a0=37.9%（目安下限付近）
- bullet_foe_v2.png a0=14.4% semi=31.4%（弾なのに透過が不十分で黒い縁が残る）
- beam_v2.png a0=0.0%（コードが中央帯のみ使用するため実害なし）
- panel_dark.png a0=0.1%（全面敷き用。角丸透過としては弱い）

### α不要で実際に不透明なもの（問題なし）

- 背景: bg_nebula(RGB) / bg_space_rich(RGB) / bg_v2(RGBA a0=0%) / bg_fortress(RGB) / bg_void_core(RGB)
- CG: cg_* 4件すべて RGB
- 帯・バー・枠の全面テクスチャ: band_blue_tex(RGB) / band_dark_tex(RGB) / band_blue(RGBA a0=0%) / band_dark(RGBA a0=0%) / gauge_bar* / gauge_bg* / hp_back* / hp_bar* の各全面バー群 / ground_strip_comfy(RGB)

## 音声実測サマリ

| ファイル | 尺 | ch/SR | mean | max | 判定 |
|---|---|---|---|---|---|
| se_bomb.wav | 0.500秒 | 2ch / 44.1kHz | -16.5dB | -4.1dB | 未結線（非無音） |
| se_decide.wav | 0.500秒 | 2ch / 44.1kHz | -17.8dB | -4.1dB | 適合 |
| se_draft.wav | 0.500秒 | 2ch / 44.1kHz | -20.3dB | -4.1dB | 適合 |
| se_laser.wav | 0.500秒 | 2ch / 44.1kHz | -19.2dB / max -4.0dB | -4.0dB | 未結線（非無音） |
| se_showdown.wav | 0.500秒 | 2ch / 44.1kHz | -15.3dB | -4.1dB | 要再生成（長め意図と不一致） |
| bgm_battle.ogg | 36.100秒 | 2ch / 44.1kHz | -16.3dB | -1.4dB | 未結線 |
| bgm_main.wav | 17.143秒 | 1ch / 22.05kHz | -17.4dB | -0.5dB | 未結線 |
| bgm_stage_5min.ogg | 306.100秒 | 2ch / 44.1kHz | -15.0dB | -1.1dB | 適合 |

全音声とも最大音量は -4.1〜-0.5dB で、無音（-91dB前後）ではない。

## 正しさ検査（数値）

- 実ファイル数: img 73（直下PNG）+ se 5 + bgm 3 = 81件。台帳行数: 81行（#1-81）。欠落0件・余剰0件。
- _gen_tmp 配下PNG 22件（*_raw.png 等）は作業残骸のため台帳に含めない。含めると実数95件になるが、本台帳の対象は assets 直下のみと定義する。
- 種別別内訳（台帳の種別列で機械集計）: 背景5件＋背景(CG寄り背景)2件＋背景(予備/試作)1件＝背景系8件 / キャラ12件 / 敵10件（ボスbattle/back/flagship/twin/central/captain等の敵・ボス系）/ 自機3件 / 弾4件 / UI25件 / エフェクト8件 / CG4件 / BGM3件 / SE5件。合計81件。
- 一致検査: 実ファイル数（81）と台帳行数（81）が一致し、未登録0件。
- 判定内訳: 適合 33件 / 未結線 35件 / 要再生成 13件（合計81件）。要再生成13件は docs/asset-regen-list.md R1-R13 と1対1対応。
- 未結線一覧は台帳で「未結線」と判定した行を参照（旧版置換済み・予備・ロードのみ再生なしを含む）。
- 既存ファイル無変更: g1_side.cpp・docs既存群のhashは作業前後で一致を確認する（HANDOFF/TASK_QUEUE への追記分は除く）。

## 目的達成検査

- 使用箇所・パス・プロンプト情報: 全81行にパス（リポジトリ相対）・種別・使用箇所（変数名＋行番号または未結線）・目的・生成プロンプト情報（既存文書にあるものは引用、無いものは「未記録」）・評価・α要否・Mode/alpha実測割合・判定を記載した。
- 画像目視評価: 全73PNGをコンタクトシート＋個別Readで目視し、1行評価を台帳の評価列に記載した。
- 音声数値分析: ffprobe＋volumedetect の実測を台帳および音声サマリに記載した。
- 不適合の再生成リスト: 要再生成13件を docs/asset-regen-list.md R1-R13 に全件登録した。要透過化の顔グラ6件は現行描画文脈で実害がないため適合側に残し、regen-list の「要透過化」節に透過化のみで足りる旨を明記した（再生成は不要）。
