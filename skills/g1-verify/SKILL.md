---
name: g1-verify
description: shots13枚の目視チェック表。文字化け真っ黒英語残り敵不在を見る。jcode/Claude共通。
---

> 最終更新: 2026-12-12 / 根拠: docs/spec-jam-v0.1.md

> 占有: Claude（文書整備）・目視実施はHANDOFF指示の担当 ／ 可: チェック表の明確化 ／ 不可: `raylib_proto/src/g1_side.cpp` 編集・shot実行・中間exe扱い

# G1 Verify

`shots/` 直下の次の13枚を `read` で目視する: `g1_title.png` `g1_story.png` `g1_story2.png` `g1_story3.png` `g1_draft.png` `g1_action.png` `g1_bossstg.png` `g1_debrief.png` `g1_discard1.png` `g1_discard2.png` `g1_boss1.png` `g1_boss2.png` `g1_showdown.png`。各OK・NGとDoD判定を書く。推測で閉じない。
> 注記(2026-12-06): 現行showdownは敗因1語（T）・U警告2周目以降・V貢献裏ボスのみ友軍＋指令引き率UP・AH因果1行が入る。旧NG例（数字常時・友軍常時）は当時のもの。本文は据え置き。

- g1_title: ロゴ表示・説明削減・進行6丸・HPバーのみ。NG例: 旧テキストタイトル、英語残り、真っ黒。
- g1_draft: 9枚に重複なし、ヒント1行「○○まであと2枚!」、国士は「13種中N種・対子あり/なし」、金枠+!2枚、下辺手持ち絵。NG例: 同牌重複、数字スコア、陣形名のみ。
- g1_action: HUD絵手札＋必殺帯「必殺布陣展開! n/6」、敵または敵弾が写る。NG例: 敵不在の素振り、敵即溶け。
- g1_showdown: 決着演出（SPECIAL）。両軍絵手札、陣形名1行のみ、数字なし。NG例: 「101+15」「70」型数字、両軍散開のままが続く場合は配牌妥当性も見る。
- g1_story / g1_story2 / g1_story3: STORY 1/3・2/3・3/3。各ページが別内容で表示される。NG例: 同一ページ重複、ページ欠落、英語残り、真っ黒。
- g1_discard1 / g1_discard2: BOSS中のDISCARD（捨て→引き）。捨て牌と引き牌が読め、残り回数表示が正しい。NG例: 捨て→引きが止まる、牌が読めない、前画面の残存。
- g1_bossstg: BOSS STG。自機・敵ウェーブ・LASERゲージが写る。NG例: 敵不在、ボスが画面外、ゲージ欠落。
- g1_boss1 / g1_boss2: BOSS戦 1/3・2/3。回戦表示と通算勝敗が進む。NG例: 回戦が進まない、数字の重なり。
- g1_debrief: DEBRIEF。顔グラ・戦果・「決定で次へ」が読める。NG例: パネル重なり、プレイフィールド残存物、英語残り。
- 掃除: `raylib_proto/raylib_proto/shots/` の二重コピーは対象外・削除推奨。`build*/` 中間exeは入れない。
- 報告: 日時/対象13枚/各OK・NG/DoD判定をHANDOFF末尾に追記。「OK/NGを1行ずつ・NGは見えた事実のみ」を維持する。`g1_side.cpp` はjcode占有、Claude・裏ジョブは編集禁止。
