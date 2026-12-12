# アセット再生成ジョブ順序表（ASSET-REGEN-JOBS）

- 作成: 2026-12-13 / 本ファイルは計画のみ。生成は行わない（ComfyUI / SSH / 画像生成は別タスク・VRAM解放完了後に直列実行）。
- 根拠: `docs/asset-regen-list.md`（R1-R13、`docs/asset-inventory.md` 81件台帳の「要再生成」13件と1対1対応）、`docs/design-weapon-growth.md` / `docs/design-boss-battle.md` の画面・仕様整合。
- 台帳のα要否・Mode実測は `docs/asset-inventory.md` L7-8（α判定基準）および各行の α要否 / Mode 列を正とし、本書のプロンプト・背景指定はそれと矛盾させない。

## 1. 優先順位（高→中→低）— 理由1行

凡例（再生成リスト L4）: 高=現行結線済みで画面に直接出る不適合、中=予備結線/次回DRAMA結線時に必要、低=低頻度・将来用。R1-R13 のうち低は無し（全件 高 or 中）。

| 順 | ID | 優先度 | 対象パス | 理由1行（どの画面で何が破綻しているか） |
|---|---|---|---|---|
| 1 | R5 | 高*(台帳=中) | `raylib_proto/assets/img/bullet_foe_v2.png` | ACTION/BOSSSTG 敵弾フォールバック（gT_BFoe L677/L1688）。ギザギザ・黒縁・マゼンタ残存6149pxで弾が毎フレーム汚れて見える。*下記注 |
| 2 | R6 | 高*(台帳=中) | `raylib_proto/assets/img/bullet_self_v2.png` | ACTION/BOSSSTG 自弾フォールバック（gT_BSelf L676/L1694）。黄色ブロックが途切れて単一の弾として読めず、射撃の主役が毎秒破綻する。*下記注 |
| 3 | R10 | 高 | `raylib_proto/assets/img/hp_bar_v2.png` | ACTION/BOSSSTG HPバー（gT_HpBar L673、描画 L1681/L1711/L1792）。ほぼ白色一色で意図の緑発光充填として読めず、残量バーが常時表示される分だけ破綻が恒常的。 |
| 4 | R11 | 高 | `raylib_proto/assets/img/select_frame_v2.png` | DRAFT/SHOWDOWN選択枠（金・gT_Sel L681、TexFrame L148-149）。右辺内側マゼンタ残り列が選択中の枠に常に出てフリンジとして見える。 |
| 5 | R12 | 高 | `raylib_proto/assets/img/select_frame_w_v2.png` | DRAFT/SHOWDOWN選択枠（白・gT_SelW L682、TexFrame L149）。右辺灰色残りが同様に常時出る。R11と同一ジョブ型のため連続実行。 |
| 6 | R2 | 高 | `raylib_proto/assets/img/boss_central_persona.png` | 3話 中枢人格顔グラ（現: 未結線・DRAMAローダ未実装）。フード黒シルエット＋緑回路線背景焼き込みで顔が無く、DRAMA結線時にキャラとして成立しない。 |
| 7 | R1 | 高 | `raylib_proto/assets/img/bg_fortress.png` | 2話 要塞本丸内部背景（現: 未結線・DRAMA-2未実装、stage JSON参照のみ）。砂漠の要塞外観＋人影で内部に警報灯・モニターが無く、全面背景として情報が真逆。 |
| 8 | R3 | 高 | `raylib_proto/assets/img/boss_cruiser_captain.png` | 1話 巡洋艦長顔グラ（現: 未結線）。黒長髪・赤軍服の若い男＝ライバルと同一人物に見え、初老・髭・傷の別キャラ識別が崩壊する。 |
| 9 | R4 | 高 | `raylib_proto/assets/img/boss_twin_ai.png` | 2話 双子管制AI顔グラ（現: 未結線）。実写寄りの生顔2並びでアニメ調でも機械顔でもなく、既存キャラと世界観が合わない。 |
| 10 | R8 | 中 | `raylib_proto/assets/img/cg_s2_kokushi_flash.png` | 2話 国士閃光の決着CG（現: 未結線・DRAMA-2未実装）。金色麻雀牌の寄せ集め＋漢字文字化けで戦場の閃光カットになっていない。 |
| 11 | R9 | 中 | `raylib_proto/assets/img/cg_s3_core_pierce.png` | 3話 虚空コア貫通の決着CG（現: 未結線）。金色の岩状抽象図でコア貫通が読めずクライマックスCGとして成立しない。 |
| 12 | R7 | 中 | `raylib_proto/assets/img/cg_ending_starsea.png` | 3話 ENDING星の海CG（現: 未結線）。海に浮かぶ帆船隊でSF戦場の決着・エンディングの締めとして合わない。 |
| 13 | R13 | 中 | `raylib_proto/assets/se/se_showdown.wav` | 開示/決戦演出音（seShow L731、再生 L1024/L1320）。全SE同一0.500秒（mean -15.3dB / max -4.1dB実測）で「決戦SEは長め」の意図と不一致。Stable AudioレーンのためComfyUIジョブ列の末尾に分離。 |

※ R5/R6 の順位注: 再生成リストの優先度は「中」（現行は tile_purple/tile_red が優先描画のため実害がフォールバック時に限られる）と判定されている。本書では、出現頻度（自弾・敵弾は毎秒数十発）が全アセット中最大である点、生成コストが最小（単一の小物）である点、かつ他ジョブの成否を切り分ける疎通確認（透過処理パイプラインの検証）に最適な点を理由に実行順1-2へ上げる。優先度ラベル自体は台帳正（中）として順位列に明記し、矛盾として扱わない（実行順 ≠ 優先度ラベル）。

### 優先順位の根拠（設計文書との整合）

- `design-weapon-growth.md`: 横STGの主砲・紅砲座（最大約126発常時）は弾エフェクトの品質がそのままゲームの見栄えになる（R5/R6）。
- `design-boss-battle.md` §1.2（現行 L29）: ST_BOSS→ST_DISCARD→ST_SPECIAL→ST_DEBRIEF→ST_ENDING の現行フローでは、HPバー（R10）と選択枠（R11/R12）は各状態で常時・反復表示されるため高。
- R1-R4・R7-R9 は DRAMAローダ（DRAMA-2）未実装の未結線アセットであり、結線の瞬間に破綻が表面化する種類のため「中〜高」の順で先に用意する。R2/R3/R4 は顔グラ（α必要・矩形貼りでなければ背景合成が前提）ゆえ台帳α要否と合わせ §3 で単色背景指定を必須とする。

## 2. 確定生成プロンプト（英語1文＋ネガティブ指定・40語目安以内）

世界観の固定要素（全件共通でプロンプトに反映）: 横スクロールSTG（side-scrolling shooter）、麻雀×宇宙のSF、ライバル=黒長髪赤軍服の若い男（rival_normal/rival_angry と同一人物）／リナ=銀髪パイロットスーツ。文字化け対策として全件に `no text, no letters`、ネガティブに `text, letters, watermark, typography` を含める。単一文を「主体＋様式＋背景指定」の順で1文に収める。

| ID | プロンプト（英語1文） | ネガティブ指定 | 語数 |
|---|---|---|---|
| R5 | `16-bit pixel art enemy bullet, single magenta plasma orb with bright white core and soft pink glow, centered alone on solid flat magenta background #FF00FF for keying out, side-scrolling shooter sprite, no text, no letters` | `text, letters, watermark, multiple orbs, black border, square blocks, dark background, cartoon` | 35 |
| R6 | `16-bit pixel art player bullet, single elongated yellow energy bolt with white core and orange glow pointing right, centered alone on solid flat magenta background #FF00FF for keying out, horizontal side-scrolling shooter sprite, no text, no letters` | `text, letters, watermark, broken blocks, scattered pieces, multiple bolts, black background, vertical` | 37 |
| R10 | `sci-fi health bar fill, bright green gradient glowing horizontal bar, 16-bit pixel art, one thin full-width strip on dark background, no text, no letters` | `text, letters, watermark, white bar, empty bar, red fill, thick bar, frame border` | 24 |
| R11 | `16-bit pixel art, one single hollow rectangular gold selection frame, thick beveled golden edges only, completely empty transparent center, frame fills canvas edge to edge, no text, no letters` | `text, letters, watermark, collage, multiple frames, filled center, magenta residue, objects inside` | 29 |
| R12 | `16-bit pixel art, one single hollow rectangular white chrome selection frame, thick beveled silver edges only, completely empty transparent center, frame fills canvas edge to edge, no text, no letters` | `text, letters, watermark, collage, multiple frames, filled center, gray residue, objects inside` | 30 |
| R2 | `anime portrait, persona fused with rival in red uniform, mechanical face with black-purple cracks and glowing eyes, angry expression, front bust, long black hair, centered on solid flat magenta background #FF00FF for keying, no text, no letters` | `text, letters, watermark, hood, silhouette only, circuit background, cute, smiling` | 37 |
| R1 | `fortress citadel interior background, thick armored walls with glowing red emergency lights, giant twin monitor at the back wall, turret silhouettes, dark sci-fi side-scrolling shooter stage, cinematic wide shot, 16:9, no text, no letters` | `text, letters, watermark, desert, exterior, people, bright colors, cartoon` | 34 |
| R3 | `anime portrait, elderly cruiser captain, grizzled gray-streaked beard and scarred weathered face, proud stern navy military uniform, front bust shot, centered on solid flat magenta background #FF00FF for keying out, no text, no letters` | `text, letters, watermark, young man, long black hair, red uniform, smiling, cute` | 34 |
| R4 | `anime portrait, twin control AIs, two glowing mechanical faces side by side with blue circuit lines and synchronized eyes, front bust shot, centered on solid flat magenta background #FF00FF for keying out, no text, no letters` | `text, letters, watermark, realistic skin, photographic faces, human women, cute, cartoon` | 36 |
| R8 | `CG of a blinding thirteen-digit formation strike sweeping away an interceptor boss and its bullet barrage in white flash, converging light streaks over dark space battlefield, horizontal side-scrolling shooter climax, cinematic, 16:9, no text, no letters` | `text, letters, watermark, mahjong tiles, kanji, numerals, hands, bright cartoon colors` | 36 |
| R9 | `CG of a heavenly piercing strike stabbing through a giant pulsing black-purple void core sphere cracking with shockwave, star graveyard debris, dark sci-fi climax, cinematic, 16:9, no text, no letters` | `text, letters, watermark, golden rock, abstract crystal, bright colors, cartoon, ocean` | 30 |
| R7 | `CG of a calm star sea after a space battle, distant returning fighter silhouette, soft breathing stars and peaceful dark blue nebula, hopeful ending, cinematic, 16:9, no text, no letters` | `text, letters, watermark, sailing ship, ocean waves, bright moon, explosion, cartoon` | 30 |
| R13 | `dramatic showdown sting, rising synth swell into a heavy impact chord, about 1.5 seconds, single hit no loop, arcade sci-fi arcade shooter announcement, no vocals, no text` | `silence, long intro, vocals, lyrics, melody loop, clipping, distortion, noise burst` | 27 |

注: R13 は音声（Stable Audio）のため「no text, no letters」指定は画像固有であり、代わりに `no vocals, no lyrics` をプロンプト本文に、ネガティブ側にも `vocals, lyrics` を入れて文字化けではなく歌詞化を防ぐ。40語上限はプロンプト本文の語数で判定（ネガティブは別枠・台帳基準どおり20語以内目安）。

## 3. α（透過）要否 — 台帳実測との突合

判定基準（台帳 L7）: 背景/CGはα不要（不透明でよい）、立ち絵・弾・UI枠はα必要、全面バーはα不要。下表は台帳の α要否 / Mode 列と突合した結果で、矛盾は無い（R10のみ「全面バー=α不要」扱い）。

| ID | 台帳 α要否 | 台帳 Mode / a0 実測 | 本書の背景指定（生成時） | 透過処理 |
|---|---|---|---|---|
| R5 | 必要（弾） | RGBA 256x256 / a0=14.4% semi=31.4%（透過不十分） | 単色背景必須: 画面と被らないマゼンタベタ `#FF00FF` のみ背景に指定し、被写体以外を描かない（gen.py L166 の黒背景指定は不採用。黒は発光球の縁と区別できず前回の失敗因） | ComfyUI側での透過処理 **必須**（マゼンタキー抜き→α化、フリンジ除去まで完了条件）。現行の黒縁・残存を再現しないこと。 |
| R6 | 必要（弾） | RGBA 251x111 / a0=71.5% | 同上: マゼンタベタ背景のみ。単一ボルトが途切れず連続した1塊であることをプロンプトと目視で固定 | ComfyUI側での透過処理 **必須**（同上）。 |
| R10 | 不要（全面バー） | RGBA 512x39 / a0=0.0% | 背景指定なし（バー全面絵）。暗背景上の緑バーとして生成し、α化しない | 不要（不透明のまま納品）。台帳「全面バーはα不要」に一致。 |
| R11 | 必要（中央透過） | RGBA 512x384 / a0=74.2% semi=11.9% | 中央透過が前提のため単色背景指定: 枠の内側・外側ともマゼンタベタ `#FF00FF`（gen.py L180 の既存方式を踏襲）。唐草模様はネガティブで抑制 | ComfyUI側での透過処理 **必須**（マゼンタキー抜き）。右辺マゼンタ残り列の再発防止を確認項目に含める。 |
| R12 | 必要（中央透過） | RGBA 512x384 / a0=69.8% semi=13.2% | 同上（白銀枠はマゼンタと色が被らないためキーは容易） | ComfyUI側での透過処理 **必須**。右辺灰色残りの再発防止を目視確認。 |
| R2 | 必要（立ち絵） | RGBA 512x768 / a0=55.5% semi=4.5% | 単色背景必須: マゼンタベタのみ、回路線・風景・フード影などの背景要素を描かせない | ComfyUI側での透過処理 **必須**（矩形貼り前提の現行描画を、DRAMAローダの背景合成に載せ替え可能にする）。 |
| R1 | 不要（背景） | RGB 768x432 / a0=- | 背景指定なし（全面絵）。ただし768x432の小サイズ問題は §4 の生成サイズ768px上限の範囲で最大化し、最終用途が全面背景であることを明記（アップスケールは別タスク） | 不要（不透明のまま）。αを付けない。 |
| R3 | 必要（立ち絵） | RGBA 512x768 / a0=19.2% semi=0.8%（人物がはみ出し気味） | 単色背景必須: マゼンタベタのみ。人物の全身が画角内に収まる余白をプロンプトで担保（a0 19.2%の再発防止＝立ち絵目安40-75%へ） | ComfyUI側での透過処理 **必須**。 |
| R4 | 必要（立ち絵） | RGBA 512x768 / a0=70.4% semi=3.3% | 単色背景必須: マゼンタベタのみ。2顔が左右に収まる構図を固定 | ComfyUI側での透過処理 **必須**。 |
| R8 | 不要（CG全面絵） | RGB 768x432 / a0=- | 背景指定なし（全面絵16:9）。麻雀牌・漢字・数字を描かせない（ネガティブで明示） | 不要。 |
| R9 | 不要（CG全面絵） | RGB 768x432 / a0=- | 背景指定なし（全面絵16:9） | 不要。 |
| R7 | 不要（CG全面絵） | RGB 768x432 / a0=- | 背景指定なし（全面絵16:9、台帳「CG全面絵」の種別に一致） | 不要。 |
| R13 | -（音声） | wav 0.500秒（台帳 #78） | 画像ではないため背景指定なし。尺のみ指定（約1.5秒・単発） | - |

### α要否の内訳（13件）

- 透過必須（単色背景＋ComfyUI側透過処理）: **7件**（R5, R6, R11, R12, R2, R3, R4）
- α不要・不透明納品: **5件**（R1, R7, R8, R9, R10）— うち背景1件・CG3件・全面バー1件
- 音声（α対象外）: **1件**（R13）

## 4. 生成パラメータの既定（全ジョブ共通）

- ハードウェア前提: RTX 4060 8GB、SDXL Turbo fp16 を常駐させる前提。接続情報・キーなどの値が要る場合は設定ファイル名のみを参照し、本書には値を書かない（転記禁止）。
- 実行形態: 直列1件ずつ（同時実行禁止・batch 1）。前ジョブのVRAM解放と結果確認が終わるまで次ジョブを開始しない。
- 解像度上限: 最大768px（長辺）。用途別の既定サイズは割り当て表（§5）参照。
- サンプリング: steps 4-6、CFG 1.0-1.5（SDXL Turbo の通常域）。CFGを上げて破綻を直そうとしない（Turboは低CFG前提）。
- タイムアウト: 1ジョブ20秒超過で中止して報告する。中止時は次ジョブに進まず、原因（モデル未常駐／VRAM競合／設定ミス）を切り分けて報告してから再開する。
- 透過ジョブの完了条件: 生成画像そのものではなく、透過処理（マゼンタキー抜き＋フリンジ除去）まで終わった状態を1ジョブの完了とする。処理が付随するジョブは想定時間に加算する（§5）。
- 失敗時の扱い: 同一プロンプトの再試行は最大2回まで。それ以上はプロンプト側の問題として報告し、勝手に文言を変えて続行しない。

## 5. 直列実行の順序表（順位順・想定時間つき）

所要時間は「生成（steps 4-6・最大768px・batch1）＋該当する透過処理＋目視確認」を1ジョブとみなした目安。ComfyUIジョブ12件とStable Audio 1件を直列で回す前提。

| 順 | ID | レーン | 既定サイズ（目安） | 主な処理 | 想定時間 | 累計 |
|---|---|---|---|---|---|---|
| 1 | R5 | ComfyUI | 256x256 | 生成＋透過処理（初のパイプライン検証） | 約60秒 | 約1分 |
| 2 | R6 | ComfyUI | 256x128 | 生成＋透過処理 | 約60秒 | 約2分 |
| 3 | R10 | ComfyUI | 512x39 | 生成のみ（全面バー） | 約20秒 | 約2.5分 |
| 4 | R11 | ComfyUI | 512x384 | 生成＋透過処理 | 約90秒 | 約4分 |
| 5 | R12 | ComfyUI | 512x384 | 生成＋透過処理 | 約90秒 | 約5.5分 |
| 6 | R2 | ComfyUI | 512x768 | 生成＋透過処理（顔グラ・要調整） | 約120秒 | 約7.5分 |
| 7 | R1 | ComfyUI | 768x432 | 生成のみ（全面背景・16:9） | 約60秒 | 約8.5分 |
| 8 | R3 | ComfyUI | 512x768 | 生成＋透過処理 | 約120秒 | 約10.5分 |
| 9 | R4 | ComfyUI | 512x768 | 生成＋透過処理 | 約120秒 | 約12.5分 |
| 10 | R8 | ComfyUI | 768x432 | 生成のみ（CG・16:9） | 約60秒 | 約13.5分 |
| 11 | R9 | ComfyUI | 768x432 | 生成のみ（CG・16:9） | 約60秒 | 約14.5分 |
| 12 | R7 | ComfyUI | 768x432 | 生成のみ（CG・16:9） | 約60秒 | 約15.5分 |
| 13 | R13 | Stable Audio | 約1.5秒・44.1kHz | 生成＋尺・音量確認（ffprobe相当） | 約60秒 | 約16.5分 |

- 想定総時間: **約16〜17分**（1ジョブ平均約75秒、透過処理込み）。顔グラ3件（R2/R3/R4）は構図調整で再試行しやすく、各+1回再試行を見込むと上限は約21分。
- 20秒タイムアウトは「生成そのもの」の上限であり、透過処理と目視確認は含まない（§4留保のとおり）。20秒を超えて生成が返らない場合はジョブを中止・報告し、透過処理に進まない。
- R13 はレーンが違うため ComfyUI ジョブ群の後に置く。画像ジョブの途中で音声ジョブを挟まない（VRAM競合と切り分け困難化の回避）。

## 6. ジョブ完了後の検証観点（将来の確認項目・本書作成時点では未実施）

生成は別タスクで実施するため、本節は「将来の確認項目」である。各ジョブ完了直後（次ジョブ開始前）に目視で確認し、不合格なら §4 の再試行上限（最大2回）で処理する。数値計測（alpha割合・残存画素数・音量）は合格判定に含めない（目視確認のみ）。

### 全ジョブ共通

- [ ] 文字化け: 画像内に文字・数字・記号らしい模様が無い（特に R8 の麻雀牌・漢字化け再発を確認）。
- [ ] 単一性: 対象物が1つだけ描かれている（弾2個・枠の二重化・人物の複数化が無い）。
- [ ] 世界観: 横STGのピクセル調／アニメ調に統一され、実写写真調・3DCG調の混入が無い。

### 透過ジョブ（R5, R6, R11, R12, R2, R3, R4）

- [ ] 背景焼き込みが無い（回路線・風景・影・マゼンタ面の残りが無い）。透過後の輪郭にマゼンタ／黒のフリンジが目立たない。
- [ ] R5: 黒い縁とギザギザが無く、丸い発光球として読める。R6: 黄色ブロックが途切れず1本のボルトとして読める。
- [ ] R11: 右辺内側にマゼンタ残り列が無い。中央が完全に透明で、中に物が無い。R12: 右辺に灰色残りが無い（同上）。
- [ ] R2: 顔が描かれておりフードの黒シルエットになっていない。赤軍服＋黒長髪＝ライバル融合と読める。
- [ ] R3: 初老・髭・傷が描かれ、若い黒長髪のライバルと同一人物には見えない。人物が画角からはみ出していない。
- [ ] R4: 機械顔2つが左右に並び、実写の生顔には見えない。

### 不透明ジョブ（R1, R7, R8, R9, R10）

- [ ] R1: 要塞の「内部」であり、砂漠・外観・人影が無い。赤い警報灯と背後の双モニターが読める。
- [ ] R7: 帆船・海・月が無く、星の海（宇宙）として読める。R9: 金色の岩・抽象クリスタルが無く、黒紫コアへの貫通と衝撃波が読める。R8: 麻雀牌・漢字・数字が無く、閃光が画面を sweep している。
- [ ] R10: 白バーでなく緑の発光バーとして読める（台帳の「ほぼ白色一色」の再発が無い）。

### 音声ジョブ（R13）

- [ ] 尺が約1.5秒で、他SE（0.500秒）より長いと耳で分かる。ボーカル・歌詞・長い導入が無い。単発でループしない。

### 結線後の確認（生成タスクの範囲外・将来のワイヤリングタスクで目視）

- [ ] R10 はコード側 RED tint（台帳 #49: L1681/L1711/L1792）で描かれるため、緑素材が赤く表示される意図どおりか。意図が緑表示なら tint 変更はコード側タスクとして別立する（本書の範囲外）。
- [ ] R1-R4・R7-R9 は DRAMAローダ結線時に矩形貼りにならないか（特に顔グラの背景合成と R1 の全面背景の切替）。

## 7. 正しさ検査（本書作成時点）

- R1〜R13 全13件の含有: §1（13件）・§2（13件）・§3（13件）・§5（13件）に同IDを4表すべてに記載。欠け0件・重複0件。
- プロンプト語数: 全13件が40語以内（範囲24〜37語、§2 表に語数表記。R2は縮約済み37語）。ネガティブは全件20語以内（台帳基準 L5）。
- 台帳α要否との矛盾: §3 で突合。透過必須7件はすべて台帳「必要」種別、α不要5件は台帳「不要（背景/CG/全面バー）」種別、R13 は音声で対象外。背景指定は透過必須の7件にのみ単色背景（マゼンタベタ）を課し、α不要の5件には背景指定・透過処理を課していない。矛盾0件。
- 優先度ラベルの齟齬: R5/R6 は台帳「中」を本書の実行順1-2に上げたため、順位とラベルの対応表（§1）に理由を明記し、ラベル自体は改変していない。
- 禁止事項の遵守: 本書は新規ファイル1件のみ。ComfyUI/SSH/画像生成・既存ファイル編集・ビルド・shot実行・git操作は行っていない。接続情報の値は記載していない。
