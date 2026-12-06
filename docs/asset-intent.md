# アセット意図マップ（どこに・どう使うか・正しさの基準）

最終更新: 2026-12-06 / R2アセットロール用・shot+ソース突合の正本

## 画像（raylib_proto/assets/img/）
| ファイル | モード/サイズ | 使う場所 | 意図（どう見えるべきか） | 正しさの基準 |
|---|---|---|---|---|
| bg_nebula.png | RGB 1280x720 | 全画面背景（スクロールなし・透過160で重ね） | 星雲の奥行き。地形・敵・自機の後ろに沈む | 矩形ベタ塗りが見えないこと |
| title_logo.png | RGB 1024x576 | TITLE中央 | 綴りSOARER/SHOOTER。帯文言と重ならない | typoなし・重なりなし（shot目視） |
| boss_flagship.png | RGB 1024x576 | FLY/ACTIONボス本体・SHOWDOWN旗艦・BOSS接近予告 | 旗艦と分かる船体＋赤ビーム。ACTION時は中央寄り大型 | 右端切れ端のみはNG |
| op_rina_normal/smile/angry/sad.png | RGB 512x768 | STORYブリーフィング左・DEBRIEF左 | 銀髪パイロットスーツのリナ。表情は場面対応（将来） | 現状normalのみ結線・他3種は未結線（残件） |
| rival_normal/angry.png | RGB 512x768 | STORYブリーフィング右 | 黒長髪・赤軍服のボス。angryは決戦用（将来） | 現状normalのみ結線・angryは未結線（残件） |
| tile_red/blue/green/purple.png | RGBA 256x352（αあり隅透明） | 自機・チップ・敵・弾の置換用 | 光沢タイル。αで角が抜けて矩形感が消える | 矩形直描き残存はNG・α無視貼付けはNG |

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

## R2チェック手順
1. shot各画面で上表の「使う場所」どおりに表示されているか目視
2. 矩形直描き残存（DrawRectangleのみで描かれた自機・敵・チップ・弾）をソースGrepで検出
3. αあり画像がFade/白ベタで潰されていないかソース確認
4. NGは「ファイル名・画面・あるべき姿」を1行で報告
