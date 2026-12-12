# ドラマ未制作アセット 発注リスト

最終更新: 2026-12-12
対象: `docs/drama/assets.json` の `todo` 配下（status=TODO）全件＋`short-story.md` / `stage1-3.json` から補完する追加候補
用途: ComfyUI復帰時に、この順でそのまま生成を開始できるようにする。

## 前提

- 解像度はゲーム本編に合わせる。背景・CGは 1280x720、立ち絵は既存 `op_rina_*` / `rival_*` と同じ 512x768。
- 生成設定は RTX 4060 8GB 向けに 768px級（短辺720以下）・steps 4〜6・batch 1 を想定。1280x720 の最終出力が必要な背景・CGは、768px級で生成後に最終工程でアップスケールする。
- 既存の立ち絵は RGB 512x768。新規立ち絵は `assets.json` の TODO プロンプト指定に合わせて RGBA（透過）とし、制作後に実機で合成を確認する。
- `assets.json` の規約どおり、TODO ID は制作完了まで stage JSON から参照しない。制作後、実在マップへ移動して `exists=true` と実パスを設定し、stage 側の `bg` / `chars` を差し替える。
- 種別は画像4種（背景 / 立ち絵 / CG / UI）に加え、`assets.json` の TODO に含まれる音声を BGM / SE として表記する。音声にサイズ・透過は適用しないため、尺と「不要」を記す。
- 生成順は画像14件を物語の1話→3話の順に並べ、モデル切替を減らすため音声3件を最後にまとめる。追加候補は `出典: 追加候補`、`assets.json` 由来は `出典: assets.json TODO` と明記する。

## 件数と所要時間の目安

| 区分 | 件数 | 内訳 |
| --- | ---: | --- |
| `assets.json` TODO | 9 | 背景2 / 立ち絵4 / BGM1 / SE2 |
| 追加候補 | 8 | 背景1 / 立ち絵2 / CG5 |
| 合計 | 17 | 画像14 / 音声3 |

- 画像14件: 背景・CG 8件 × 35〜60秒（約5〜8分）＋立ち絵6件 × 15〜30秒（約1.5〜3分）＋モデルロード等 2〜4分 = 約9〜15分。
- 音声3件: Stable Audio 3.0 で 20〜40秒/件 × 3＋モデル切替 1〜2分 = 約2〜4分。
- 合計目安: **約12〜20分**（手直し・破棄を含めない場合）。1件あたり1〜2回の再生成を見込むなら **20〜30分**。

---

## 生成順 1〜17

### bg_orbit_battle
- 種別: 背景
- 用途: 1話 `s1_mid_1`（軌道哨戒線の戦場。現行 `bg_space_rich` の代替候補）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: Orbital defense line under attack, broken sentry platforms, burning wreckage, enemy fleet silhouettes on radar-like starfield, dark sci-fi battle background, cinematic, no text
- ネガティブ: text, watermark, logo, bright colors, cartoon, low detail, blurry, spaceship close-up
- 優先度: 中
- 生成順: 1
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/bg_orbit_battle.png`

### boss_cruiser_captain
- 種別: 立ち絵
- 用途: 1話 `s1_mid_1`（決戦演出）／1話 BOSS戦のボス顔。表情差分 normal / angry
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of an elderly cruiser captain, grizzled white-streaked beard, scarred military uniform, proud stern face, normal and angry expressions, front bust shot, transparent background, no text
- ネガティブ: text, watermark, logo, young, smiling, cartoon, low detail, blurry, deformed, extra limbs
- 優先度: 高
- 生成順: 2
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/boss_cruiser_captain_{normal,angry}.png`

### cg_s1_flagship_sink
- 種別: CG
- 用途: 1話 `s1_mid_1`（旗艦撃破の決着直後オーバーレイ）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: CG of a fighter diving into a cruiser flagship, blinding flash, flagship breaking apart and sinking, debris field, dark space battle, cinematic, 16:9, no text
- ネガティブ: text, watermark, logo, bright daylight, cartoon, low detail, blurry, deformed ship
- 優先度: 高
- 生成順: 3
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/cg_s1_flagship_sink.png`

### rina_serious
- 種別: 立ち絵
- 用途: 1話 `s1_mid_1` / 2話 `s2_mid_1`（真剣な指示・決意。現行 angry の差し替え候補）
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of Rina, silver-haired pilot in a flight suit, brows slightly furrowed, lips pressed firm, serious determined look, same framing and lighting as existing portrait, transparent background, no text
- ネガティブ: text, watermark, logo, different outfit, smiling, cartoon, low detail, blurry, deformed
- 優先度: 中
- 生成順: 4
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/op_rina_serious.png`

### bg_fortress
- 種別: 背景
- 用途: 2話 `s2_brief_1`〜`s2_debrief_2`（制作後 `bg_nebula` から差し替え）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: Interior of a fortress citadel, thick armored walls, red emergency lights, rows of turret silhouettes, huge twin-AI monitor in the back, dark sci-fi, cinematic, no text
- ネガティブ: text, watermark, logo, bright colorful, cartoon, low detail, blurry, deformed
- 優先度: 高
- 生成順: 5
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/bg_fortress.png`

### boss_twin_ai
- 種別: 立ち絵
- 用途: 2話 `s2_mid_1`（決戦演出）／2話 BOSS戦のボス顔。表情差分 normal / angry
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of twin control AIs, two glowing mechanical faces side by side, blue circuit lines, synchronized eyes, normal and angry expressions, front bust shot, transparent background, no text
- ネガティブ: text, watermark, logo, human faces, organic, cute, cartoon, low detail, blurry, deformed
- 優先度: 高
- 生成順: 6
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/boss_twin_ai_{normal,angry}.png`

### cg_s2_auto_interceptor
- 種別: CG
- 用途: 2話 `s2_mid_1`（三核連結陣→裏ボス召喚の脅威カット）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: CG of a summoned auto-interceptor boss, dense curtain of interceptor fire filling the battlefield, relentless turrets, dark fortress interior, cinematic, 16:9, no text
- ネガティブ: text, watermark, logo, empty sky, bright colors, cartoon, low detail, blurry
- 優先度: 中
- 生成順: 7
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/cg_s2_auto_interceptor.png`

### cg_s2_kokushi_flash
- 種別: CG
- 用途: 2話 `s2_mid_1`（リナの天元一撃陣が裏ボスを薙ぎ払う決着カット）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: CG of thirteen isolated digits converging into one, a blinding kokushi formation strike sweeping away an auto-interceptor boss and its barrage, dark space, cinematic, 16:9, no text
- ネガティブ: text, watermark, logo, mahjong table, realistic hands, bright colors, cartoon, low detail, blurry
- 優先度: 高
- 生成順: 8
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/cg_s2_kokushi_flash.png`

### bg_void_core
- 種別: 背景
- 用途: 3話 `s3_brief_1`〜`s3_debrief_2`（制作後 `bg_nebula` から差し替え）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: Background of a void core, giant pulsing black-purple sphere at the center of a star graveyard, streams of glowing digits being sucked in, orbiting debris, dark sci-fi, cinematic, no text
- ネガティブ: text, watermark, logo, bright colors, cute, cartoon, low detail, blurry
- 優先度: 高
- 生成順: 9
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/bg_void_core.png`

### boss_central_persona
- 種別: 立ち絵
- 用途: 3話 `s3_mid_1`（決戦演出）／3話 BOSS戦のボス顔。表情差分 angry
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of a central persona fused with a rival in red uniform, mechanical body, black-purple cracks, glowing eyes, human outline collapsing, angry expression, front bust shot, transparent background, no text
- ネガティブ: text, watermark, logo, cute, cartoon, bright colors, low detail, blurry, deformed, extra faces
- 優先度: 高
- 生成順: 10
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/img/boss_central_persona_angry.png`

### rival_smile
- 種別: 立ち絵
- 用途: 3話 `s3_mid_1`（「ライバルが笑う」瞬間。現行 normal の差し替え候補）
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of the rival, long black hair, red military uniform, confident mocking smile, sharp eyes, front bust shot, transparent background, no text
- ネガティブ: text, watermark, logo, friendly, cute, cartoon, low detail, blurry, deformed
- 優先度: 低
- 生成順: 11
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/rival_smile.png`

### cg_s3_core_pierce
- 種別: CG
- 用途: 3話 `s3_mid_1`（天元一撃陣が虚空コアを貫く決着カット）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: CG of a fourteen-tile heavenly strike piercing a giant pulsing void core, black-purple sphere cracking, shockwave, star graveyard, dark sci-fi climax, cinematic, 16:9, no text
- ネガティブ: text, watermark, logo, bright colors, cartoon, low detail, blurry, deformed sphere
- 優先度: 高
- 生成順: 12
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/cg_s3_core_pierce.png`

### rina_tear
- 種別: 立ち絵
- 用途: 3話 `s3_debrief_1` / `s3_debrief_2`（涙をこらえる勝利表情）
- サイズ: 512x768
- 透過: 要（RGBA）
- プロンプト: Portrait of Rina, silver-haired pilot, tearful eyes held back, trembling gentle smile, relieved after victory, same framing and lighting as existing portrait, transparent background, no text
- ネガティブ: text, watermark, logo, open crying, different outfit, cartoon, low detail, blurry, deformed
- 優先度: 中
- 生成順: 13
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/op_rina_tear.png`

### cg_ending_starsea
- 種別: CG
- 用途: 3話 `s3_debrief_2`（作戦終了・ENDINGの星の海）
- サイズ: 1280x720
- 透過: 不要（RGB）
- プロンプト: CG of a calm star sea after battle, scattered light breathing softly, distant returning fighter, peaceful dark blue nebula, hopeful ending, cinematic, 16:9, no text
- ネガティブ: text, watermark, logo, explosion, bright colors, cartoon, low detail, blurry
- 優先度: 高
- 生成順: 14
- 出典: 追加候補
- 出力先: `raylib_proto/assets/img/cg_ending_starsea.png`

### bgm_boss
- 種別: BGM
- 用途: 各話ボス戦 `s1_mid_1` / `s2_mid_1` / `s3_mid_1`（通しBGM運用時は任意）
- サイズ: 30〜60秒（ループ）
- 透過: 不要
- プロンプト: Boss battle BGM, heavy synth bass, tense arpeggios, 80-100 BPM, seamless loop, 30-60 seconds, dark sci-fi
- ネガティブ: vocals, lyrics, clipping, distortion, long intro, silence, abrupt ending
- 優先度: 高
- 生成順: 15
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/bgm/bgm_boss.ogg`

### se_victory
- 種別: SE
- 用途: 各話勝利デブリーフ `s1_debrief_1` / `s2_debrief_1` / `s3_debrief_1`
- サイズ: 1.5秒（単発）
- 透過: 不要
- プロンプト: Victory jingle, bright ascending synth chords, 1.5 seconds, no loop, triumphant
- ネガティブ: vocals, lyrics, long intro, clipping, distortion, noise
- 優先度: 中
- 生成順: 16
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/se/se_victory.wav`

### se_alert
- 種別: SE
- 用途: 2話 `s2_mid_1`（五回目ドラフト直前の警告）／3話 `s3_brief_1`（警報演出）
- サイズ: 0.5秒（単発）
- 透過: 不要
- プロンプト: Short warning beep, two high-pitched tones, 0.5 seconds, no loop, UI alert
- ネガティブ: music, voice, reverb tail, clipping, noise, long fade
- 優先度: 中
- 生成順: 17
- 出典: assets.json TODO
- 出力先: `raylib_proto/assets/se/se_alert.wav`

---

## 追加候補の根拠（short-story.md との対応）

| asset-id | 根拠となる記述 | 対応シーン |
| --- | --- | --- |
| `bg_orbit_battle` | 一話「軌道哨戒線が破られた」「星の光も、敵の爆炎に飲み込まれている」 | `s1_mid_1` |
| `cg_s1_flagship_sink` | 一話「旗艦の懐へ飛び込んだ。閃光。旗艦は沈み、海域が開ける」 | `s1_mid_1` |
| `cg_s2_auto_interceptor` | 二話「召喚された裏ボス——自動迎撃AI——が、戦域を覆う」 | `s2_mid_1` |
| `cg_s2_kokushi_flash` | 二話「閃光が裏ボスごと戦域を薙ぎ払った」 | `s2_mid_1` |
| `rival_smile` | 三話「ライバルが笑う」（既存 rival は normal / angry のみ） | `s3_mid_1` |
| `cg_s3_core_pierce` | 三話「天元一撃陣が、虚空コアを貫く」 | `s3_mid_1` |
| `rina_tear` | 三話「リナの声が、涙をこらえて震えていた」（既存 smile / sad では表現不足） | `s3_debrief_1` / `s3_debrief_2` |
| `cg_ending_starsea` | 三話「星の海が、ゆっくりと呼吸するように瞬いた」 | `s3_debrief_2` |

## 検査欄

| 検査 | 結果 | 数値 |
| --- | --- | --- |
| `assets.json` TODO の注文への反映 | 一致 | 9/9 |
| プロンプト・サイズ・透過・用途・優先度・生成順の欠け | なし | 0/17 |
| 生成順の連番・重複 | OK | 1〜17（重複0） |
| プロンプトの語数 | OK | 全件40語以内 |
| ネガティブの語数 | OK | 全件20語以内 |
