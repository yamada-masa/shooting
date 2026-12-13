# 決定ログ（追記専用）

形式: `Txx / 決めたこと / 理由 / 微調整する検索文字列`
- jcode が書いてよい唯一の文書。追記のみ。既存行の削除・書き換え禁止。
- 1タスクにつき0〜3行。決めたことが無ければ書かなくてよい。
- 「保留」には質問を書いてよいが、答えは待たない（次のタスクへ進む）。

## 決定

（ここに jcode が1行ずつ追記。例:）
T02 / 死因文言は「被弾撃墜…作戦中止」に決定 / 3分岐の既定が未指定だった / `補給切れ…作戦中止`
T06 / XP閾値は既定20のまま。生存加算の端数は xpTickT -= 5.0f で繰り越し / ソフトロック回避 / `xpTickT >= 5.0f`
T07 / stageNo==3 の hate 加点は hbi<0 ガード付きで offer[-1] を防ぐ / クラッシュ回避 / `t == offer[hbi]`
WIRE-1..5 / 背景は bg_space_rich.png を全面、地面は ground_strip_comfy.png、帯は band_dark_tex.png と band_blue_tex.png、旗艦は boss_flagship_soft.png に結線し、全面黒オーバーレイは PanelDark 前置済みを確認。TexDarkPanel と TexBluePanel は帯テクスチャ優先のまま、無い時だけ PanelDark をフォールバックする / panel_dark.png は太枠込みのため広い帯へ直接置換すると引き伸ばされて歪み、帯が無い時に黒ベタへ戻る課題を避けるため / `bg_space_rich.png`
WIRE-6 / vignette はジャム範囲では見送り、コードへ追加しない / 全面テクスチャの視認性を優先し、周辺減光で情報が見えにくくなることを避けるため / `vignette`
TEST-1/TEST-2 / 2026-12-13完了。reg-stage1-wall（Stage1方式200回検証）と reg-ai-seed（同一シード再現）を test-forms へ追加し、本番実装は無変更 / test-forms 16件 ALL OK
BOSS4/DOC-OP / 2026-12-13完了。遷移境界のclearを揃え（BOSS→DISCARDへbullets/caps/enemies、endDiscardCycleへenemies追加）ops-autonomy既定値表へ背後敵・砲座の注記を追加 / build EXIT0 / test-forms 16件 ALL OK / shot EXIT0
STG9-0/1+GF-3/4/5 / 2026-12-13完了。敵vy追加と前方斜め出現、被弾0.5秒スロー、敗北振り返り構造行を実装 / build EXIT0 / test-forms 16件 ALL OK
UI3-1/2/3+UI-RETREAT-1/2+GF-1 / 2026-12-13完了。下部ガイド行＋牌横ラベル、STORY/DEBRIEF決定行の帯外移動、麻雀画面HUD帯退避、ST_BOSS帯とゲージ帯の分離、DRAFT進捗行を実装 / build EXIT0 / test-forms 16件 ALL OK / shot EXIT0
SG-1/2/3+SG-4 foundation / 2026-12-13完了。test-forms spec §12.1是正、catalog v2（discoveredMask 11bit＋v1移行＋図鑑N/11）、shot台帳（g1_ending/g1_gameover追加・重複3面見送り）、--auto基盤を実装 / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（g1_ending図鑑1/11。SG-4は基盤のみで--auto全通しとフレームスキップ高速化は別チケットへ残存）
AW-1〜6 / 2026-12-13完了。seBomb 2箇所・seLaser 1箇所挿入、bg_void_core（stage3優先原寸）・rival_smile（stage>=3優先）・cg_s1_flagship_sink（ST_SPECIAL原寸1回・部分カバー仕様）・rina_serious（page1優先）を結線 / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（AW-5/AW-6は画像証拠、AW-3/AW-4はshot到達不可のためコード経路証拠）（AW系画像4枚を同時追跡）

STG9-2/WPN-1〜3D / 2026-12-13完了。背後斜めD1/D7＋rearReady抽選（E3/E4/E5＝stageNo割当10/20/30%）、WPN-1/WPN-2は先行実装を確認のみ（無変更）、指令標識3.0秒・設置雷半径60/4.0秒・追尾380/2.5秒・背後反撃-600を実装 / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（stageNo=1と指令未所持のため抽選・WPN-3A-Dはコード経路証拠）。WPN-3Aの標識indexずれは残件注記
DRAMA Slice2 / 2026-12-13完了。STORY描画へJSON分岐（briefingゲート＋背景Fade0.45＋立ち絵＋本文y280/dy34、showWinなし）、JSON不在時はハードコード完全フォールバックを実証 / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（JSON署名とフォールバック復帰を検証員が自前再現）。JSON経路ではpage1リナが真剣顔でなく怒り顔になる点は裁定通り受容。midbattle/fx・敗北時JSON・行単位送りは残件
SG-4 Part1 / 2026-12-13完了。auto高速化（描画skip・dt固定1/60・FPS解除・autoMode限定）＋DEBRIEF自動分岐のステージ進行＋SUMMARY runs=是正 / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0 / --auto 3 --seed 42 約2秒で完全一致（決定的）。残件: auto戦闘が自然終了せず9000F打切り（runs=1 seen=0、既存挙動）→Part2で決着担保。描画内RNG消費変化は裁定通り受容
GF-7 bg_nebula全面結線 / 2026-12-13完了。既定背景分岐へhasNebula追加（stage3 void_core優先不変・Drama経路不変・原寸DrawTexture・tint{150,150,160,255}開始値維持、再生成アセット後の1値調整は残件） / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0（検証員が全面nebulaと視認性を自前再現、stage3優先とDrama面はコード経路証拠のみ）
SG-4 Part2+2.5 / 2026-12-13完了。auto AI配線（BestPairドラフト・BestDiscardIdx最良捨て、autoMode限定でshotMode不変）＋Part2.5上限決着（autoCycle30・同点自軍勝ちバイアス受容）＋frame予算9000→25000（autoMode限定） / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0 / --auto 3 --seed 42 runs=3・全stage見/勝3・B=3・救済6（2回一致）・--auto 10 runs=10 B=9 A=1（独立検証snailがfresh再現）。残件: Part3被弾有効化ベースライン（--auto 100 REQ-120-07判定）、rescueUsedのstage遷移リセット偏り
FONT-OUTLINE-1+draft-confirm-fix / 2026-12-13完了。jp.hpp縁取り8方向＋96px焼き込み＋BILINEAR（根因は30px焼き込みの拡大描画）で視認性是正、g1のみ安全な19箇所底上げ、decKey単発化＋クリック確定ボタン（重なりは描画抑制で解消） / build EXIT0 / test-forms 17件 ALL OK / shot EXIT0 / --auto 3 runs=3決定的一致（独立検証whale・lizard・orangutan PASS）。残件: g2/g3のjp::Load(96)追随は次チケット、実マウス単発性はユーザー実機プレイテストで確認

## 保留（jcode は質問を書いてよい。答えは待たない）

（Claude Code が後から回答を追記する）
