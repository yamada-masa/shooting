# 未結線アセット結線チケット（7件 / jcode向け）

- 根拠: docs/asset-unwired-plan.md「結線すべき（7件）」と同書「音声の結線時の再生タイミング案」
- 対象ファイルは raylib_proto/src/g1_side.cpp のみ。1チケット=検索文字列1〜3箇所・変更50行以内（docs/ops-autonomy.md「タスク分割基準」準拠）
- 対象外: 削除候補5件（_probe_gen.png / beam_tex.png / bg_space_rich.png / panel_dark_comfy.png / self_fighter_v2.png）には触らない。放置（旧版）23件も対象外

### AW-1: se_bomb.wavを敵・ボス撃破時に再生する
検索: `if (hasSeShow) PlaySound(seShow);` と `burst(e.x, e.y, ORANGE, 12, 280);` と `bossKo = true`
やる: ロード済み seBomb / hasSeBomb にガード付き再生を追加する（タイミング案の転記: 「敵・ボス撃破時の爆発エフェクト生成箇所で hasSeBomb ガード付き PlaySound(seBomb) を鳴らす案」）。具体的には通常弾で敵が死ぬ箇所の burst 隣と、ボス撃破（bossHP<=0 で bossKo を立てる箇所）の burst 隣に `if (hasSeBomb) PlaySound(seBomb);` を1行ずつ入れる。追加は2箇所まで。新規ファイル・変数は不要
成功条件: build OK / test-forms ALL OK / shot は新規画面なし（音のみのため CLI 確認: grep で PlaySound(seBomb) が追加分2件以上になり、既存の PlaySound(seShow/seDecide/seDraft) は不変）
失敗時: 撃破箇所が特定できない場合は変更せず BLOCKED と報告する
依存: なし

### AW-2: se_laser.wavを必殺レーザー発射開始時に再生する
検索: `specialT = 0; stateT = 0; st = ST_SPECIAL;` と `PlaySound(seShow)`
やる: ロード済み seLaser / hasSeLaser にガード付き再生を追加する（タイミング案の転記: 「必殺レーザー（beam / gT_Beam）発射開始のタイミングで hasSeLaser ガード付き PlaySound(seLaser) を鳴らす案」）。具体的には resolveBattle の末尾で ST_SPECIAL へ入る直前（既存の `if (hasSeShow) PlaySound(seShow);` の隣）に `if (hasSeLaser) PlaySound(seLaser);` を1行入れる。ここは resolveBattle 内で1箇所のみのため二重再生にならない。新規ファイル・変数は不要
成功条件: build OK / test-forms ALL OK / shot は既存画面 g1_special.png で目視確認（発射画面のため追加の SaveShot は不要。音そのものは CLI 確認: grep で PlaySound(seLaser) が1件以上）
失敗時: ST_SPECIAL への入口が複数ある場合は変更せず BLOCKED と報告する
依存: なし

### AW-3: bg_void_core.png（3話「虚空コア」背景）を3話の背景として出す
検索: `texBg = LoadTexture(p)` と `DrawTexture(texBg, 0, 0`
やる: 既存ローダ変数 texBg / hasBg の流儀に合わせ、候補配列 cands の先頭に "raylib_proto/assets/img/bg_void_core.png" 等3候補を追加し、描画行を `if (stageNo == 3 && hasBgVoidCore) DrawTexture(texBgVoidCore, 0, 0, WHITE); else if (hasBg) DrawTexture(texBg, 0, 0, {255, 255, 255, 255});` の形に差し替える。途中画面は texBg のまま。UnloadTexture は既存の hasBg 側に合わせて追加する
成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png（3話 STORY は既存 shot。追加 SaveShot が必要な場合は既存の STORY 保存条件へ寄せる）
失敗時: 3話判定が描画箇所で参照できない場合は変更せず BLOCKED と報告する
依存: なし

### AW-4: rival_smile.png（笑顔差分）を3話ライバル表示で出す
検索: `texRivalAngry = LoadTexture(p)` と `if (stageNo >= 3 && hasRivalAngry)`
やる: 既存ローダ変数 texRivalAngry / hasRivalAngry の流儀に合わせ、候補配列 cVA の隣に rival_smile.png の3候補配列を追加し texRivalSmile / hasRivalSmile をロードする。STORY の rivalFace 選択で、stageNo>=3 のときは笑顔を優先し無ければ hasRivalAngry の既存分岐へ落とす。UnloadTexture を既存の hasRivalAngry 側に合わせて追加する
成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png（3話到達時のみ。shot の話数到達条件が無い場合は CLI 確認と明記する）
失敗時: rivalFace 選択箇所が特定できない場合は変更せず BLOCKED と報告する
依存: なし

### AW-5: cg_s1_flagship_sink.png（1話「旗艦撃破」決着CG）をST_SPECIALで出す
検索: `if (st == ST_SPECIAL) {` と `SaveShot("g1_special.png")`
やる: 既存ローダ変数 texBossBattle / hasBossBattle の流儀に合わせ、候補配列 candsB の隣に cg_s1_flagship_sink.png の3候補配列を追加し texCgSink / hasCgSink をロードする。ST_SPECIAL の描画（gT_Beam 判定の直後・勝敗テキストより手前）で、stageNo==1 かつ hasCgSink のときは全画面 DrawTexture(texCgSink, 0, 0, WHITE) 相当を1回だけ描く。UnloadTexture を既存の hasBossBattle 側に合わせて追加する
成功条件: build OK / test-forms ALL OK / shot 画面名 g1_special.png（既存 shot で確認。追加 SaveShot は不要）
失敗時: ST_SPECIAL 描画ブロックが特定できない場合は変更せず BLOCKED と報告する
依存: なし

### AW-6: rina_serious.png（真剣表情差分）をSTORYのリナ表示で出す
検索: `texRinaAngry = LoadTexture(p)` と `if (storyPage == 1 && hasRinaAngry)`
やる: 既存ローダ変数 texRinaAngry / hasRinaAngry の流儀に合わせ、候補配列 cRA の隣に rina_serious.png の3候補配列を追加し texRinaSerious / hasRinaSerious をロードする。STORY の rinaFace 選択は既存の storyPage 分岐を維持し、真剣差分があるページでは hasRinaAngry と同列に texRinaSerious を優先する（新規ページは作らない）。UnloadTexture を既存の hasRinaAngry 側に合わせて追加する
成功条件: build OK / test-forms ALL OK / shot 画面名 g1_story.png / g1_story2.png / g1_story3.png のいずれか（差し替え先ページの既存 shot で確認）
失敗時: rinaFace 選択箇所が特定できない場合は変更せず BLOCKED と報告する
依存: なし

### AW-7: vignette.png（全画面減光）を全画面の最後に薄く重ねる
検索: `if (hasBg) DrawTexture(texBg, 0, 0` と `EndDrawing();`
やる: 既存ローダ変数 texBg / hasBg の流儀に合わせ、候補配列 cands の隣に vignette.png の3候補配列を追加し texVignette / hasVignette をロードする。描画側は全状態共通の最終段（EndDrawing の直前）で `if (hasVignette) DrawTexture(texVignette, 0, 0, WHITE);` を1行だけ入れる。Fade や tint は付けず元画像のまま重ねる。UnloadTexture を既存の hasBg 側に合わせて追加する
成功条件: build OK / test-forms ALL OK / shot 画面名 g1_title.png（既存 shot で確認。減光が強すぎる場合は元ファイル側の課題として報告し、コード側で薄める分岐は足さない）
失敗時: EndDrawing 直前に共通描画を1箇所特定できない場合は変更せず BLOCKED と報告する
依存: なし

## 正しさ検査（作成時・grep実在確認済み）

- 件数: AW-1〜AW-7 の7件チケットがあり、対象7件（se_bomb.wav / se_laser.wav / bg_void_core.png / rival_smile.png / cg_s1_flagship_sink.png / rina_serious.png / vignette.png）と1対1で対応する
- 形式: 全チケットに 検索 / やる / 成功条件 / 失敗時 / 依存 の5行がある
- 実在確認: seBomb / seLaser / hasSeBomb / hasSeLaser / PlaySound(seShow) / texBg / hasBg / texRinaAngry / hasRinaAngry / texRivalAngry / hasRivalAngry / texBossBattle / hasBossBattle / storyPage / stageNo / ST_SPECIAL / gT_Beam / EndDrawing() は raylib_proto/src/g1_side.cpp に実在し、PlaySound(seBomb) / PlaySound(seLaser) は0件であることを grep で確認した。7アセットファイルも raylib_proto/assets/ 配下に実在する
- 音声タイミングの転記元: docs/asset-unwired-plan.md「音声の結線時の再生タイミング案」表の se_bomb.wav / se_laser.wav 2行（推測のタイミングは追加していない）
- 範囲外: 削除候補5件には触っていない（本ファイル冒頭で明記）
