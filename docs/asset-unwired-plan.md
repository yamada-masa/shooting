# 未結線アセット分類計画（35件）

- 対象: docs/asset-inventory.md で「未結線」と判定された35件のみ（要再生成13件・適合33件は対象外）
- 突合先: raylib_proto/src/g1_side.cpp（grep のみ・編集なし）、docs/spec-jam-v0.1.md の BGM・ドラマ・維持アセット仕様
- 分類定義:
  - 結線すべき: 現行／近日画面で使う意図があり新版が無い、またはロードのみで再生・描画箇所が無いもの
  - 放置（旧版）: 新版へ置換済みで現行コードが新版を参照しており、旧版は正版の前身として残置して無害なもの（削除はしない）
  - 削除候補: 新版置換済みまたは試作・落選候補であり、参照が完全に無く固有の利用意図も消えたもの（本書では候補列挙のみで、削除は実行しない）
- 内訳: 結線すべき 7件 ／ 放置（旧版）23件 ／ 削除候補 5件 ＝ 合計35件

## 結線すべき（7件）

| ファイル | 根拠（1行） |
|---|---|
| bg_void_core.png | 3話「虚空コア」背景の意図があり新版が無く、g1_side.cpp にロード用シンボルが存在しない（DRAMA ローダ実装時に結線）。 |
| cg_s1_flagship_sink.png | 1話「旗艦撃破」決着CGの意図があり新版が無く、ロード用シンボルも無い（DRAMA ローダ実装時に結線）。 |
| rina_serious.png | DRAMA 用リナ真剣表情の差分意図があり新版が無く、既存 texRina 系に真剣表情用の変数が無い。 |
| rival_smile.png | 3話「ライバルが笑う」想定の笑顔差分意図があり新版が無く、texRivalAngry 相当の笑顔用変数が無い。 |
| vignette.png | 全画面減光の意図と維持アセット指定があり新版が無い。見送り決定の履歴はあるが意図自体は消えていないため低優先で結線すべき。 |
| se_bomb.wav | seBomb / hasSeBomb としてロード済みだが PlaySound(seBomb) の再生箇所が無い（ロードのみの未接続）。 |
| se_laser.wav | seLaser / hasSeLaser としてロード済みだが PlaySound(seLaser) の再生箇所が無い（ロードのみの未接続）。 |

## 放置（旧版）（23件）

| ファイル | 根拠（1行）／現行正と参照シンボル |
|---|---|
| band_blue.png | band_blue_tex.png へ置換済み。現行は gT_BandBlue 経由で tex 版を参照。 |
| band_dark.png | band_dark_tex.png へ置換済み。現行は gT_BandDark 経由で tex 版を参照。 |
| beam.png | beam_v2.png へ置換済み。現行は gT_Beam（TexSolid の帯元）で v2 を参照。 |
| bg_nebula.png | bg_v2.png へ置換済み。現行の全面背景は texBg で v2 を参照。 |
| boss_back.png | boss_back_v2.png へ置換済み。現行は gT_BossBack で v2 を参照。 |
| boss_battle.png | boss_battle_v2.png へ置換済み。現行は texBossBattle / gT_BossBat で v2 を参照。 |
| boss_flagship.png | boss_flagship_soft.png へ置換済み。現行は texBoss で soft 版を参照。 |
| bullet_foe.png | bullet_foe_v2.png へ置換済み。現行は gT_BFoe で v2 を参照（フォールバック結線済み）。 |
| bullet_self.png | bullet_self_v2.png へ置換済み。現行は gT_BSelf で v2 を参照（フォールバック結線済み）。 |
| cap_ring.png | cap_ring_v2.png へ置換済み。現行は gT_Cap で v2 を参照。 |
| enemy_0.png | enemy_0_v2.png へ置換済み。現行は texEn0 で v2 を参照。 |
| enemy_1.png | enemy_1_v2.png へ置換済み。現行は texEn1 で v2 を参照。 |
| enemy_2.png | enemy_2_v2.png へ置換済み。現行は texEn2 で v2 を参照。 |
| gauge_bar.png | gauge_bar_v2.png へ置換済み。現行は gT_GaugeBar で v2 を参照。 |
| gauge_bg.png | gauge_bg_v2.png へ置換済み。現行は gT_GaugeBg で v2 を参照。 |
| ground_strip.png | ground_strip_comfy.png へ置換済み。現行は gT_Ground で comfy 版を参照。 |
| hp_back.png | hp_back_v2.png へ置換済み。現行は gT_HpBack で v2 を参照。 |
| hp_bar.png | hp_bar_v2.png へ置換済み。現行は gT_HpBar で v2 を参照。 |
| select_frame.png | select_frame_v2.png へ置換済み。現行は gT_Sel で v2 を参照。 |
| select_frame_w.png | select_frame_w_v2.png へ置換済み。現行は gT_SelW で v2 を参照。 |
| self_fighter.png | self_fighter_v3.png へ置換済み。現行は texSelf で v3 を参照。 |
| bgm_battle.ogg | bgm_stage_5min.ogg を正とする通し1曲仕様（REQ-090-05）のため放置。コード上は bgmC 配列の予備候補としてのみ存在し、通常は到達しない。 |
| bgm_main.wav | 同上。旧土台の予備として bgmC 配列の末尾候補にのみ存在し、通し1曲仕様の下では再生されないため放置。 |

## 削除候補（5件）※削除は実行しない

| ファイル | 根拠（1行） |
|---|---|
| _probe_gen.png | ComfyUI 疎通確認用の試作画像でゲーム用途が無く、コード参照が完全に無い。 |
| beam_tex.png | beam_v2.png / gT_Beam が正である中での系譜外の予備素材で、放射状の広がりのため水平ビーム帯として成立せず参照も無い。 |
| bg_space_rich.png | bg_v2.png / texBg が現行正である中での予備背景で、g1_side.cpp の参照が無くドラマ登録のみの旧想定に留まる。 |
| panel_dark_comfy.png | panel_dark.png / gT_PanelDark が正である中での落選した代替候補で、参照が完全に無い。 |
| self_fighter_v2.png | self_fighter_v3.png / texSelf が正である中での落選した別候補（画風不一致）で、参照が完全に無い。 |

## 音声の結線時の再生タイミング案（実装はしない）

| ファイル | 結線した場合の再生タイミング案（1行） |
|---|---|
| se_bomb.wav | 敵・ボス撃破時の爆発エフェクト生成箇所で hasSeBomb ガード付き PlaySound(seBomb) を鳴らす案。 |
| se_laser.wav | 必殺レーザー（beam / gT_Beam）発射開始のタイミングで hasSeLaser ガード付き PlaySound(seLaser) を鳴らす案。 |
| bgm_battle.ogg | 現行の通し1曲仕様では結線せず放置が正解。あえて結線するなら決戦画面（SHOWDOWN / BOSSSTG 相当）への遷移時に bgm_stage_5min.ogg を止めて bgm に切り替える案（仕様変更が必要）。 |
| bgm_main.wav | 現行の通し1曲仕様では結線せず放置が正解。あえて結線するならタイトル画面（TITLE）の間だけループ再生する案（仕様変更が必要）。 |

## 正しさ検査

- 件数: 結線すべき7件 ＋ 放置23件 ＋ 削除候補5件 ＝ 35件となり、台帳の未結線35件と一致する（全件をファイル名で列挙済み）。
- 結線すべき側の不存在確認: g1_side.cpp を grep し、se_bomb.wav / se_laser.wav はロード変数 seBomb / seLaser のみで PlaySound 呼び出しが0件であること、bg_void_core.png / cg_s1_flagship_sink.png / rina_serious.png / rival_smile.png / vignette.png のファイル名・対応変数の参照が0件であることを確認した。
- 放置側の新版実在確認: glob で band_blue_tex.png / band_dark_tex.png / beam_v2.png / bg_v2.png / boss_back_v2.png / boss_battle_v2.png / boss_flagship_soft.png / bullet_foe_v2.png / bullet_self_v2.png / cap_ring_v2.png / enemy_0_v2.png / enemy_1_v2.png / enemy_2_v2.png / gauge_bar_v2.png / gauge_bg_v2.png / ground_strip_comfy.png / hp_back_v2.png / hp_bar_v2.png / select_frame_v2.png / select_frame_w_v2.png / self_fighter_v3.png / bgm_stage_5min.ogg の実在を確認し、現行コードの loadOne / texBg / texBoss / texBossBattle / texEn 系 / texSelf / bgmC 等の参照先と一致した。
- 削除候補側: _probe_gen.png / beam_tex.png / bg_space_rich.png / panel_dark_comfy.png / self_fighter_v2.png はいずれも g1_side.cpp の grep でファイル名参照0件を確認した。
