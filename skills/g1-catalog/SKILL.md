---
name: g1-catalog
description: H図鑑導線と前面モード土台。TITLEとENDING1行のみ。jcode/Claude共通。
---

> 占有: jcode（描画）・Claudeは文言＋文書整備 ／ 可: 導線の明確化 ／ 不可: HUD/DRAFT/SHOWDOWNへの図鑑追加・`raylib_proto/src/g1_side.cpp` をClaudeが編集

# G1 Catalog

図鑑は導線だけ足す。HUD/DRAFT/SHOWDOWNは触らない。前面モードは既定チップ・解除で絵前面・分岐描画のみ。

- 場所: TITLE項目＋ENDING通算1行のみ。design §3-3どおりに1行だけ出す。
- 前面: 既定はチップ表示。解除で絵を前面にし、分岐描画のみにする。保存・復帰できること。
- 禁止: HUD/DRAFT/SHOWDOWNへの図鑑表示追加はしない。数字スコアも出さない。
- DoD: 前面切替が保存・復帰できる。1行表示が守られる。
- 連携: 文言はClaude、描画はjcode。`g1_side.cpp` はjcodeが直列適用。報告はHANDOFF末尾に日時つきで追記。
