# 松山審判レビュー: SPACE SOARER (2026-12-11)

立場: CC2松山風。 blunt / commercial / player-first。
対象: `shots/pv_full_bgm.mp4` (22s / pv_frames 652f) + `shots/g1_title/story/story2/story3/draft/action/boss1/boss2/showdown/debrief.png` + `docs/story.md / scenario.md / fb-tasks.md / asset-check.md` + test-forms ALL OK。
メール送信なし。コード無変更。この書面のみ新規。

## 総合 verdict

今のままでは金は出せない。原石だが、PVが「敗北集」で終わる時点で商業失格。
STORY3話＋表情差分＋STG×指令チップの芯はある。だからこそ、勝ちカット無し・同じ陣形名で負け・デバッグ文字乗りは一発で客が逃げる。
直せば化ける。直さなければジャム止まり。

- 物語: ○ (3話＋リナ/ライバル動機は通っている)
- ループ: △ (捨て→引き→比べの芯はあるが、初見3秒で分からない)
- 画作り: × (旗艦の黒四角・レーザー白飛び・デバッグ帯)
- PV構成: × (全敗で終わる22秒は自殺行為)
- 安定性: ○ (test-forms ALL OKは評価する。でも客はログを見ない)

## 3 strengths (買える芽)

1. キャラ立てはできている: `g1_story.png / story2 / story3` で rina normal→angry→smile が切り替わる。story.mdどおり (導入normal / 駆け引きangry / 決戦smile) が目で分かる。ライバル右配置も固定で安心感がある。低予算でも連載感が出ている。
2. ハイブリッドの独自性: STG→DRAFT(9枚から2枚)→ACTION(必殺布陣展開)→SHOWDOWN(3本勝負) の往復は他に無い。`g1_action.png` の旗艦＋赤ビームは一目でボスと分かる。`bgm_stage_5min`通し＋SE結線の土台もできている (asset-check.md)。
3. 開発態度が商業寄り: test-forms `I1-honor-pon〜ALL OK` 維持、shot8枚＋pv_frames 652枚の証跡、review-packet運用。ジャムでここまで残すのは珍しい。土台は壊れていない。

## 5 NGs (concrete / timestamp + screen)

### NG1 [致命傷] PVが全敗で終わる。カタルシスゼロ。
- timestamp: 16.9s (pv_frames `f00500.jpg` / SHOT f=1001) → 21.3s (`f00630.jpg` / SHOT f=1261)
- screens: `shots/g1_boss1.png` (第1/3回戦 通算0勝1敗) / `g1_boss2.png` (0勝2敗) / `g1_showdown.png` (0勝3敗) / `g1_debrief.png` (敗北) / PV end `作戦失敗… 散開陣形 体力64で帰還`
- fact: 22秒PVが `必殺布陣展開!` で盛り上げて→3連敗→作戦失敗で閉じる。勝ち陣形名コール `うまくやったね!` (scenario.md) が一度も出ない。
- why NG: 客は22秒で「俺は勝てる」を買う。敗北3連は開発ログであって商品映像ではない。お前のゲームは負け確定に見える。
- fix: 勝利テイクでPVを撮り直せ。最低でも `第3/3回戦 通算1勝` + DEBRIEF勝利 (rina smile) + `作戦成功` で終われ。

### NG2 同じ名前で負ける。判定が暗号。
- timestamp: 16.9s (`f00500.jpg`) 中心
- screens: `g1_boss1.png / g1_boss2.png / g1_showdown.png` 全て `散開陣形 vs 散開陣形` → `敗北…敗因:対子差`
- fact: 左右とも同じ陣形名なのに敗北。敗因が `対子差` の一語のみ。数字スコア露出なし (R3方針) と両立させた結果、何で負けたか画面に無い。
- why NG: プレイヤーは「同点なら引き分けだろ」と思う。納得無い敗北は即アンインストール。配信者も説明できない (R1失格)。
- fix: 同名対決の内訳を開示せよ。例: `散開陣形 4点 vs 散開陣形 7点 (対子3-5で負け)` + 勝ち牌ハイライト。文言はscenario.mdに先に追記。

### NG3 旗艦が黒い弁当箱。レーザーで目が死ぬ。
- timestamp: 5.1s (pv_frames `f00150.jpg` / SHOT f=301) / 10s前後 ACTION帯
- screens: `shots/g1_action.png` / `pv_check2.png`
- fact: `boss_flagship.png` (RGB 1024x576 α無し) がそのまま四角貼り。星雲の上に黒矩形が浮く。`pv_check2.png` では白閃光で画面が完全ホワイトアウトし旗艦・自機・弾が消える。
- why NG: 一番金がかかっている絵が一番安く見える。asset-intent.md自体が `矩形のまま貼る場合は背景帯と馴染ませる` と言っているのに馴染んでいない。
- fix: ACTION時は旗艦下に帯を敷くか、上下を星雲色でグラデ埋め。白閃光は0.2s＋上限α70%に抑えろ。`pv_check2` の露出を撮り直し確認。

### NG4 DRAFTは何をすればいいか3秒で分からない。
- timestamp: 10.1s (pv_frames `f00300.jpg` / SHOT f=601, 4/6)
- screens: `shots/g1_draft.png` (1/6) / `pv_check3.png` (6/6)
- fact: 画面内に `1/6` `散開陣形` `-4` / `X/8:全体リロード残り1 (9枚引き直し)` `中堅集結まであと2枚!` `o o 0/2` `警告:指令5枚目 散開陣集積中` が同時に出る。操作文言 `9枚から2枚選択→14枚で決戦` (story3) と手の内14枚の関係が繋がらない。
- why NG: 初見は漢字を読む前に指が止まる。STG客は麻雀用語を、麻雀客はSTGを捨てる。両取り狙いが両捨てになる。
- fix: DRAFT頭に1行だけ出せ。`9枚から強い2枚を残せ (残りが14枚の命)` + 進捗は `1/6` ではなく `布陣確保 1/6` と日本語化。警告文は赤点滅1箇所に統合。

### NG5 デバッグ文字が商品に乗っている。HUDが消えない。
- timestamp: 0.0s〜21.3s 全区間 (`f00000.jpg`〜`f00630.jpg`)
- screens: `g1_title.png`〜`g1_debrief.png` 全10枚右下 `SHOT f=… st=… dr=…` + STORY帯中央 `記録中…`
- fact: 出荷PV・審査shotに計測用オーバーレイが残存。STORY/DEBRIEF中も上部 `SPEED/MISSILE/DOUBLE/LASER/OPTION` HUDとHPバーが透けて残る。タイトル `SPACE SOARER / ARCADE SHOOTER` の裏に自機スプライトが透ける (帯α不足)。
- why NG: これ一発で「未完成品」と判断される。面白さ以前に商品体裁の問題。R2なら即NG。
- fix: `SHOT` フッタと `記録中` は出荷ビルドで完全OFF (shot用ビルドと分離)。STORY/DEBRIEF時はHUDレイヤーを非表示。タイトル帯は不透明度100%に。

## 優先 fix order (上から潰せ)

1. P0 出荷体裁: SHOTフッタ・記録中を消して全shot撮り直し＋PV再輸出 (NG5)。1時間でできる。やらない理由は無い。
2. P0 PV構成: 勝利テイクで22秒を組み直せ。構成案 `0-3s TITLE→3-7s STORY2/3→7-12s DRAFT→12-16s ACTION→16-20s SHOWDOWN勝利→20-22s DEBRIEF勝利smile` (NG1)。
3. P1 判定可視化: 同名対決の内訳表示＋敗因2行化 (NG2)。scenario.mdに文言追加→コード反映→boss1/2/showdown撮り直し。
4. P1 画作り: 旗艦帯馴染ませ＋閃光上限 (NG3)。actionのみ集中修正。
5. P2 導入: DRAFT1行目的＋HUD隠し (NG4+NG5残)。story3の操作文を `9枚から2枚残せ→14枚で決戦` に短縮。

## 参照 packet (timestamp裏付け)

- video: `shots/pv_full_bgm.mp4` 22s / `shots/pv_frames/` 652f (f00000-f00651, rate 29.64fps)
  - 0.0s f00000 TITLE / 2.0s f00060 STORY2/3 / 5.1s f00150 ACTION 1/6 / 10.1s f00300 DRAFT 4/6 / 16.9s f00500 SHOWDOWN 1/3敗北 / 21.3s f00630 作戦失敗
- shots: `g1_title / story / story2 / story3 / draft / action / boss1 / boss2 / showdown / debrief.png` + `pv_check1/2/3.png`
- docs: `docs/story.md` (正本) / `docs/scenario.md` (割当) / `docs/fb-tasks.md` (T1-T5) / `docs/asset-check.md` (ALL OK 2026-12-06 18:30) / `docs/3d-plan.md`
- logic: test-forms ALL OK (I1-honor-pon role6 OK〜reg-sankai role0 OK)

##  verdict line

総合判定: FB対応完了と言えない（残課題: 勝利PV撮り直し・同名判定開示・旗艦馴染ませ・デバッグ帯消し・DRAFT一言化）。
