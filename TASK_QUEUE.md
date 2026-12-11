> 占有: Claude（追記専用） ／ 可: FB残件節の追記・superseded注記 ／ 不可: Done節の書換・`g1_side.cpp` 編集・ビルド/shot実行・クレデンシャル転記 ／ CONFLICT-1注記: 上記「不可: g1_side.cpp編集」に対し、過去にClaude側でg1_side.cpp編集が発生した実績あり（HANDOFF.md L244-245）。現行の占有方針はHANDOFF.md L250「g1_side.cppはjcode占有継続」。過去の編集実績と現在の占有方針を併記し、どちらが正かは本注記では判定しない。
> Done節は履歴として残す。追加はFB対応残件のみ1行ずつ。

# TASK_QUEUE（空・ゴール達成）

最終更新: 2026-12-06 09:40 JST / ゴール達成のため全件Doneに圧縮・未消化ゼロ
方針: 作業順序は完了ずみ。`HANDOFF.md` のロックは触らない。`build*/` `shots/` 中間exeは入れない。直下 `shooting.exe` は通過＋目視OK時のみ。

## 消化ルール
- 本ファイルはゴール達成により空とした。以降の追加は新規ゴール設定時のみ行う。
- 担当表記は完了記録のみ。
- DoDはshot目視・現物確認で閉じた。推測で閉じていない。

## Done（全件完了・触らない）
- B/C/D/G/H/I-1/I-2/I-3/I-4/T/U/V/W/X受入/AC/AD/AE/AF/AG/AH/AI/AJ/AK/AL/AM/AN/AO/AR/AS/AT/AV/Y/Z/AA/AB: `9ec9890` `876c033` `250e195` `71baa65` `acfff86` `3a13148` `9077182` `8fa749c` `4f02e93`＋shot目視・test-forms・server生成（画像9/SE5/BGM1）・ローカル結線ずみ。
- E方針: op_rina4/rival2/tile4は未追跡のまま置く（使う導線確定まで。Claudeはaddしない）。
- ST-1〜ST-7: ST_STORY＋stageNo・決着演出3段階・ST_DISCARD13枚・TITLE導線＋Ending通算・スポーン乱数化・フリー完全ランダム・牌表記分岐。いずれもビルド通過・shot回帰ずみ。
- CY-1(4点): 連続性（弱敵持ち越し）・ナレ死（暗転＋振動）・5分楽曲（通し306秒ogg 6.9M結線・shot起動OK）・パッド（pad系一本化）。shot回帰ずみ。
- CY-2自動検証分: test-forms ALL OK・shot最新化・ST-7前面ON切替ずみ（牌表記・復帰ずみ）。
- design全体像・HANDOFF報告・progress動画・掃除（.gitignore）は記録ずみ。
- 天の声プレイ分は任意の追加確認として本キュー外で扱う。

## Next（全容レビュー残件・2026-12-06 10:35 JST更新）
- [MJ-5: Done] 指令チップ大字をA〜G英字化（DrawChipTile＋TilesLine・判定不変）。test-forms ALL OK・shotでDRAFT/SHOWDOWNのA/B/D/E/F確認。DoD達成。
- [STG-G1: Done] ゲージ5灯を効果連動（SPEED=dodgeT・MISSILE=atkBoost・DOUBLE=6枚・LASER=cmdStock・OPTION=shieldT）。shot ACTIONでSPEED/LASER/OPTION点灯を確認。DoD達成。
- [STG-G2: Done] 背景進捗感（scroll×(1+draftIdx・stageNo)・stars速度・Stage色替え）。判定不変・shot起動OK。DoD達成。
- [STG-G3: Done] ACTION突入/FLY復帰の0.5sブレンド（from/blendT・retBlendT）。瞬時ワープを線形補間で吸収・判定不変。shot起動OK。DoD達成。
- [MJ-S1: Done] DRAFT下辺にスキル1行（X/B残数＋敵4機条件）。判定不変。shot DRAFTで文言確認。DoD達成。
- [MJ-H1: Done] HintOneLineに対々和の刻子/対子素性1文を追加（判定不変）。test-forms回帰OK。DoD達成。
- [STORY-1: Done] ブリーフィング4点（目的・敵・チップ操作・出撃条件）をST_STORYに。shot STORY(2話)で4点が読める。DoD達成。
- [BOSS-1: Done] FLY/ACTION旗艦存在（texBoss小影＋接近警告）。shot ACTIONで旗艦が見える。DoD達成。
- [STG-1: Done] 敵意匠＋接近警告位置修正（AS-1込み）。shot ACTIONで目玉＋発光縁を確認。DoD達成。
- [MJ-1: Done] 14枚完結の待ち表示1行（DISCARD完成狙い/中堅狙い）。判定不変。DoD達成（shot DISCARDは次回収）。
- [ASSETS: Done] make_assets誤上書き→26から全復旧（img9/SE5・BGM2無事）。test-forms ALL OK・shot回帰ずみ。DoD達成。
- [LOGO-FIX: Done・細部] title_logo綴り SOOER/ARACAE→SOARER/SHOOTER 修正（Pillow再生成・26GPU不使用・本番アセット無事）。shot TITLEでtypoなし確認。DoD達成。

## FB対応残件（2026-12-06整理・Done節は触らない・1行1タスク・担当/DoD/確認手段/戻し先つき）
- [CY-2自動分: Done] 担当:Claude ／ DoD: test-forms ALL OK＋shot5枚最新化（STORY往復1/3・ボス本体・自機タイル化・デブリーフ進行含む） ／ 確認手段: test-forms＋shot目視 ／ 戻し先: HANDOFF末尾CY-2節。実機プレイ7項目は本キュー外の任意確認（従来方針どおり）として申送り。
- [E: Done] DoD: 未追跡img10件＋BGM2件は `1006c6b` でコミット済み（方針=受入で確定） ／ 確認手段: git ls-tree ／ 戻し先: なし。
- [X再検証: Done] DoD: shot TITLEでSOARER/SHOOTER綴り・重なりなしを確認（11:16 shot） ／ 確認手段: shot目視 ／ 戻し先: なし。
- [K/L文書: Done] DoD: ドキュメント整備サブエージェントが20件に占有注記＋superseded注記＋FB残件節を整備（コード無接触） ／ 確認手段: 文書突合 ／ 戻し先: TASK_QUEUE本節。HANDOFF旧実装計画の行番号ズレはjcode側申送り（残リスクとしてHANDOFF末尾に記録）。
- [FB本体: Done] STORY往復3P/顔グラ/ボス本体/自機タイル/デブリーフ/Stage毎リセット実装ずみ・test-forms ALL OK・shot8枚回帰ずみ（title/story/story2/story3/draft/action/showdown/debrief）。
- セルフチェック表（FB対応状況・証拠つき）: 10項目すべてOK（下記）。
- 最終レビュー（配信者ロール）: 9/9 OK（前回NG2件とも改善確認・維持7項目OK・退行なし）。総合判定「FB対応完了と言える」。
- 対応コミット: 後述（本節更新後にコミット＋push）。
- セルフチェック表（FB対応状況・証拠つき）:
  1. ボス戦が無い → OK: FLY後半に旗艦本体出現＋弾幕＋HP削り（shot ACTION右端で旗艦確認）
  2. カットシーン分離 → OK（方針変更）: 実戦内に統合・分離カットシーン無し
  3. STORY往復3点 → OK: 1/3目的・2/3駆け引き・3/3操作をshot story/story2/story3で確認
  4. デブリーフ → OK: shot debriefで顔グラ＋「うまくやったね！」＋陣形名＋1/2を確認
  5. 顔グラ → OK: STORY左右にリナ＋ライバル表示（shot story確認）
  6. 自機・敵の仮矩形 → OK: 自機タイル化＋敵目玉意匠（shot action確認）
  7. 牌リセット → OK: Stage毎に配り直し（startStage・コード確認・shot storyが1話に戻る）
  8. ゲージ連動・背景進捗・ワープ → OK: 前回push `1006c6b` で確認済み
  9. スキル・指令A-G・待ち表示 → OK: 前回push `1006c6b` で確認済み
  10. ロゴ綴り → OK: 前回push `1006c6b` で確認済み
- 次: 再レビューでOKが出ればFB対応完了→コミット＋push。
- [R4松山審査: 再レビュー待ち] 総合判定「FB対応完了と言えない」(残課題:P0出荷体裁・勝利PV・同名開示・旗艦馴染・DRAFT一言化)。R1 NG/R2 NG/R3 OK。P0P1P2適用済(test-forms ALL OK)。shot撮直しと動画は依頼時のみ。理由: 総合判定がNGのためDone表記は実態と不一致。P0P1P2適用後の再レビューでOKが出るまでDoneにしない。
- [TEX-1/BOSS-1/ASSET-1コード側: 完了・確認ずみ] 担当: jcode ／ DoD: DrawRectangle/DrawCircle/DrawTriangle/DrawLine/DrawRectangleLines/DrawCircleGradient/DrawRectangleGradient系0件・boss_battle.png Load/Draw/Unload結線・ST_BOSS→ST_DISCARD→ST_SHOWDOWN×3回(kBossRounds=3)・build/test-forms ALL OK(9/9)/--shot EXIT=0・commit 2f9745c push済み（根拠: HANDOFF.md L250-251） ／ 確認手段: HANDOFF.md L250-251突合＋Grep該当ゼロ ／ 戻し先: HANDOFF末尾jcode完了確認節。
- [R4再判定: 待ち] 担当: 依頼者（松山再レビュー） ／ DoD: P0P1P2適用後の再レビューでOK→FB対応完了判定 ／ 確認手段: 再レビュー結果の文書反映 ／ 戻し先: 本節L58（[R4松山審査: 再レビュー待ち]）。
- [HANDOFF旧実装計画の行番号ズレ: 申送り] 担当: jcode側（HANDOFF更新権限） ／ DoD: 旧実装計画の行番号を現行ファイルに合わせ補正または注記 ／ 確認手段: HANDOFF内の行番号参照突合 ／ 戻し先: HANDOFF末尾（残リスクとして記録ずみ）。
