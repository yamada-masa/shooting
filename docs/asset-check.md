# アセット全チェック表（現物×使われ方×正しさ）

最終更新: 2026-12-11 / 判定: 2026-12-06目視＋ソースGrep＋shot確認を基準に、2026-12-11 TEX-1/BOSS-1/ASSET-1（commit `2f9745c`）実装証跡を追記
> 注記(2026-12-11 DOC-1): 下表の「状態」は2026-12-06時点の確認記録を保持する。2026-12-11にTEX-1/ASSET-1でプリミティブAPI 0件化・`boss_battle.png` 結線・test-forms 9/9・`--shot` EXIT=0は確認済み。ただしVIS-1（TEX-2 下部無地暗色帯 / TEX-3 旗艦矩形切り取り跡 / TEX-4 bossstg灰色小矩形）は未解決のため、見た目完了とは別判定。

## 画像12件＋新規4件
| # | ファイル | モード/サイズ | 使う場所（コード） | 正しさ | 状態 |
|---|---|---|---|---|---|
| 1 | bg_nebula.png | RGB 1280x720 1475KB | 全画面背景 L1302 | 星雲奥行き・矩形ベタ無し | OK（shot確認） |
| 2 | title_logo.png | RGB 1024x576 40KB | TITLE中央 L1500 | SOARER/SHOOTER綴り・重なり無し | OK（shot確認） |
| 3 | boss_flagship.png | RGB 1024x576 925KB | FLY/ACTION本体 L1380・予告 L1390・SHOWDOWN L1650 | 中央寄り大型・右端切れ無し | OK（shot確認） |
| 4 | op_rina_normal.png | RGB 512x768 525KB | STORY左・DEBRIEF左（既定顔） | 銀髪パイロットスーツ表示 | OK（shot確認） |
| 5 | op_rina_smile.png | RGB 512x768 545KB | STORY 3/3・DEBRIEF勝利 | 笑顔表示 | OK（結線ずみ・shot要確認） |
| 6 | op_rina_angry.png | RGB 512x768 600KB | STORY 2/3 | 怒り顔表示 | OK（結線ずみ・shot要確認） |
| 7 | op_rina_sad.png | RGB 512x768 564KB | DEBRIEF敗北 | 悲顔表示 | OK（結線ずみ・shot要確認） |
| 8 | rival_normal.png | RGB 512x768 599KB | STORY右（既定） | 黒長髪赤軍服表示 | OK（shot確認） |
| 9 | rival_angry.png | RGB 512x768 615KB | STORY 3話 | 怒り顔表示 | OK（結線ずみ・shot要確認） |
| 10 | tile_red.png | RGBA 256x352 2KB | 予備（自弾芯は視認性のため廃止・チップ用温存） | 発光のみ弾・矩形脱却維持 | OK（用途=予備・チップ） |
| 11 | tile_blue.png | RGBA 256x352 2KB | 自機フォールバック | 自機はself_fighter優先・フォールバック維持 | OK（フォールバック） |
| 12 | tile_green.png | RGBA 256x352 2KB | 補給カプセル | 緑タイル＋P文字 | OK（結線ずみ・shotでP丸確認） |
| 13 | tile_purple.png | RGBA 256x352 2KB | 敵弾芯 | 紫タイル芯 | OK（結線ずみ・敵弾で確認） |
| 14 | self_fighter.png | RGBA 256x256 2KB（新規） | 自機 L1397 | 右向き戦闘機・α抜き | OK（shot確認） |
| 15 | enemy_0.png | RGBA 256x256 3KB（新規） | 敵kind0 L1347 | 赤ドローン・目玉 | OK（shot確認） |
| 16 | enemy_1.png | RGBA 256x256 2KB（新規） | 敵kind1 | 橙ガンシップ | 未shot（出現タイミング次第） |
| 17 | enemy_2.png | RGBA 256x256 3KB（新規） | 敵kind2 | 紫ウィング | 未shot（出現タイミング次第） |

## 音声8件
| # | ファイル | 使う場所 | 正しさ | 状態 |
|---|---|---|---|---|
| 1-5 | se_*.wav各87KB | 決定/ドラフト/レーザー/ボム/決戦 | コード結線ずみ・無音NG | OK（shot起動・実機はCY-2） |
| 6 | bgm_stage_5min.ogg 7.1MB | 全編BGM（正） | 306秒通し | OK（shot起動） |
| 7 | bgm_battle.ogg 844KB | 予備 | 削除しない | OK（予備） |
| 8 | bgm_main.wav 756KB | 旧土台 | 削除しない | OK（予備） |

## テキスト（シナリオ）
| # | ファイル | 使う場所 | 正しさ | 状態 |
|---|---|---|---|---|
| 1 | docs/scenario.md | STORY/DEBRIEF文言の正本 | コードと一致 | OK（作成ずみ・突合ずみ） |

## テクスチャ全面化の定義（D対応・FB文言との差異明記）
- 「全部テクスチャで埋める」の適用範囲: 自機・敵・ボス・顔グラ・背景・ロゴ・補給・敵弾（芯）をテクスチャ化済み
- 残す矩形: DRAFT/SHOWDOWNの牌・チップ（麻雀牌UI・文字可読性のため意図的矩形）・ゲージ・HPバー・STORY/DEBRIEF帯・弾丸グロー・HPバー等のUI装飾
- UI装飾の矩形は「仮アセット」ではなく仕様とする（R2判定基準）※2026-12-06時点の基準

> superseded(2026-12-11 / TEX-1/ASSET-1): 上記「矩形を残す」記述は当時の定義。2026-12-11のTEX-1で `DrawRectangle/DrawCircle/DrawTriangle/DrawLine/DrawRectangleLines/DrawCircleGradient/DrawRectangleGradient` 系を `g1_side.cpp` から0件化済み（commit `2f9745c`）。以後のR2基準は「プリミティブAPI残存ゼロ」ではなく、**FBどおり画面上の無地暗色帯/矩形切り取り跡/仮置きが見えないこと**を優先する。VIS-1（TEX-2〜4）は未解決。

## test-formsログ（C対応・2026-12-06 18:30 JST実行分）
```
I1-honor-pon: got 指令刻み陣(role 6) want 指令刻み陣(role 6) OK
reg-tanyao-shuntsu: got 完全連動陣(role 3) want 完全連動陣(role 3) OK
reg-daisan: got 三核連結陣(role 4) want 三核連結陣(role 4) OK
I2-ikki: got 一気通貫陣(role 7) want 一気通貫陣(role 7) OK
reg-I1-still: got 指令刻み陣(role 6) want 指令刻み陣(role 6) OK
I3-toitoi: got 対々和陣(role 8) want 対々和陣(role 8) OK
I4-chinitsu: got 清一色陣(role 10) want 清一色陣(role 10) OK
I4-honitsu: got 混一色陣(role 9) want 混一色陣(role 9) OK
reg-sankai: got 散開陣形(role 0) want 散開陣形(role 0) OK
ALL OK
```

## 残件（軽微・完了判定を覆さない）
- enemy_1/2のshot未確認 → wave指定shotは将来件（kind別結線ずみ・フォールバック維持のためブロッカー外）。kind0のshot確認ずみ
- 表情差分（smile/angry/sad・rival angry）のshot確認 → STORY 2/3・3/3・DEBRIEF敗北shotで確認ずみ（story2/story3/debrief取得ずみ）。勝利smile・3話rival_angryは将来shotで確定
- SE未使用2件（laser/bomb）の鳴動確認 → 実機のみ（CY-2範囲・shot起動OK）
