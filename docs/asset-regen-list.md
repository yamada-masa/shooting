# 再生成リスト（ASSET-INV-1）

- 作成: 2026-12-13 / 本ファイルはリストのみ。生成は行わない（ComfyUI実行禁止）。
- 凡例: 優先度 高=現行結線済みで画面に直接出る不適合、中=予備結線/次回DRAMA結線時に必要、低=低頻度・将来用。
- 音声は Stable Audio、画像は ComfyUI。プロンプトは英語40語以内、ネガティブ20語以内。

| # | 対象パス | 現状の問題（何が見えたか） | 目的 | 生成プロンプト案（英語40語以内） | ネガティブ（20語以内） | 生成レーン | 優先度 |
|---|---|---|---|---|---|---|---|
| R1 | raylib_proto/assets/img/bg_fortress.png | 砂漠の要塞外観と人影。内部・警報灯・モニターが無い。768x432と小さい。 | 2話 要塞内部背景 | fortress citadel interior, thick armored walls, red emergency lights, turret silhouettes, giant twin monitor at back, dark sci-fi, cinematic, 16:9, no text | text, watermark, desert, exterior, people, bright colors, cartoon | ComfyUI | 高 |
| R2 | raylib_proto/assets/img/boss_central_persona.png | フードの黒シルエット＋緑回路線背景。顔が無く背景焼き込みで合成時に浮く。 | 3話 中枢人格顔グラ | anime portrait, central persona fused with rival red uniform, mechanical humanoid, black purple cracks, glowing eyes, angry expression, front bust, transparent background, no text | text, watermark, hood, silhouette, circuit background, cute, cartoon | ComfyUI | 高 |
| R3 | raylib_proto/assets/img/boss_cruiser_captain.png | 黒長髪・赤軍服の若い男でライバルと同一人物。初老・髭・傷が無い。 | 1話 巡洋艦長顔グラ | anime portrait, elderly cruiser captain, gray streaked beard, scarred face, proud stern military uniform, front bust, transparent background, no text | text, watermark, young, long black hair, red uniform, smiling, cartoon | ComfyUI | 高 |
| R4 | raylib_proto/assets/img/boss_twin_ai.png | 実写寄りの生顔2つの並び。機械顔でもアニメ調でもなく世界観が合わない。 | 2話 双子管制AI顔グラ | anime portrait, twin control AIs, two glowing mechanical faces side by side, blue circuits, synchronized eyes, front bust, transparent background, no text | text, watermark, realistic, human skin, photographic, cute, cartoon | ComfyUI | 高 |
| R5 | raylib_proto/assets/img/bullet_foe_v2.png | ピンク発光球だがギザギザ・黒い縁・マゼンタ残存6149px。256px過大。 | 敵弾 | 16-bit pixel art enemy bullet, magenta plasma orb, bright white core, soft pink glow, single orb centered, transparent background, no text | text, watermark, square, pixel blocks, black border, multiple orbs | ComfyUI | 中 |
| R6 | raylib_proto/assets/img/bullet_self_v2.png | 黄色ブロックが途切れて散り、単一の弾として読めない。 | 自弾 | 16-bit pixel art player bullet, elongated yellow energy bolt, white core, orange glow, horizontal, single bolt centered, transparent background, no text | text, watermark, broken, scattered blocks, multiple bolts, black background | ComfyUI | 中 |
| R7 | raylib_proto/assets/img/cg_ending_starsea.png | 海に浮かぶ帆船隊。SF戦場の決着・エンディングに合わない。 | 3話 ENDING CG | CG calm star sea after space battle, scattered stars breathing softly, distant returning fighter, peaceful dark blue nebula, cinematic, no text | text, watermark, sailing ship, ocean, moon bright, cartoon, explosion | ComfyUI | 中 |
| R8 | raylib_proto/assets/img/cg_s2_kokushi_flash.png | 金色麻雀牌の寄せ集めで漢字が文字化け。戦場の閃光になっていない。 | 2話 決着CG | CG blinding formation strike sweeping away interceptor boss and barrage, thirteen glowing digits converging into one flash, dark space battlefield, cinematic, no text | text, watermark, mahjong tiles, letters, hands, bright colors, cartoon | ComfyUI | 中 |
| R9 | raylib_proto/assets/img/cg_s3_core_pierce.png | 金色の岩状抽象図。コア貫通が読めない。 | 3話 決着CG | CG heavenly strike piercing giant pulsing void core, black purple sphere cracking with shockwave, star graveyard, dark sci-fi climax, cinematic, no text | text, watermark, rock, gold mountain, abstract shape, bright colors, cartoon | ComfyUI | 中 |
| R10 | raylib_proto/assets/img/hp_bar_v2.png | ほぼ白色一色の薄いバー。意図の緑発光充填として読めない。 | HP残量バー | sci-fi health bar fill, bright green gradient glowing horizontal bar, pixel art, full width thin strip, transparent background, no text | text, watermark, white bar, empty, red, thick bar | ComfyUI | 高 |
| R11 | raylib_proto/assets/img/select_frame_v2.png | 金装飾枠だが右辺内側にマゼンタ残り列。唐草模様が過剰。 | 選択枠（金） | pixel art single hollow rectangular gold frame border only, thick beveled edges, empty transparent center, frame edge to edge, transparent background, no text | text, watermark, collage, multiple frames, filled center, magenta, objects inside | ComfyUI | 高 |
| R12 | raylib_proto/assets/img/select_frame_w_v2.png | 白銀装飾枠だが右辺に灰色残り。STEP6予定残存。 | 選択枠（白） | pixel art single hollow rectangular white chrome frame border only, thick beveled edges, empty transparent center, frame edge to edge, transparent background, no text | text, watermark, collage, multiple frames, filled center, gray residue, objects inside | ComfyUI | 高 |
| R13 | raylib_proto/assets/se/se_showdown.wav | 全SE同一0.500秒。決戦SEが長めという意図と不一致（実測0.500秒）。 | 決戦SE | dramatic showdown sting, rising synth swell and impact chord, 1.5 seconds, no loop, arcade sci-fi, no vocals | silence, long intro, vocals, lyrics, clipping, distortion, noise | Stable Audio | 中 |

## 要透過化（再生成までは不要・透過化のみで足りるもの）

次はα必要種別なのにRGBだが、現行は矩形パネル内で完結表示のため実害がない。DRAMAローダで背景透過合成する場合は透過化（切り抜き）が必要になる。ここでは再生成リストに含めず、透過化タスクとして記録する。

- op_rina_normal.png / op_rina_smile.png / op_rina_angry.png / op_rina_sad.png / rival_normal.png / rival_angry.png（顔グラ6件、RGB 512x768）。いずれも112-639行の画面で矩形描画されている。
- boss_flagship.png（RGB）は boss_flagship_soft.png（RGBA）が代替結線済みのため不要。
- panel_dark_comfy.png（RGB）は panel_dark.png が代替結線済みのため不要。
- title_logo.png（RGB）は全面絵として描画されるため不要。

## 備考（再生成には含めない条件付き・運用注意）

- ground_strip_comfy.png: 俯瞰タイル床で横スクロール側面地面としては視点が合わない。現行結線済みのため低優先の作り直し候補に留める（リスト外）。
- panel_dark.png: ほぼ単色だが全面敷き用として適合扱い。角丸透過化は任意。
- se_bomb.wav / se_laser.wav: 音自体は非無音で適合だが再生箇所が無い（未結線）。再生成ではなく結線側で対応する。
