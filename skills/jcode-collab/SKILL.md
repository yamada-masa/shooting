---
name: jcode-collab
description: jcode↔Claude連携の不可侵ルール。HANDOFFロック・g1_side.cpp禁止・shot報告・TASK_QUEUE追記専用。
---

> 占有: 共通（Claude文書整備） ／ 可: ルールの明確化 ／ 不可: HANDOFF先頭ロック行の更新・`raylib_proto/src/g1_side.cpp` をClaude/裏ジョブが編集・shot実行・クレデンシャル転記

# Jcode Collab

- HANDOFF: 先頭ロック行を読む。**ロック行は更新しない**。競合は後着がstashして前を優先。
- 禁止: `raylib_proto/src/g1_side.cpp` はjcode占有中、Claude・裏ジョブとも**読み取り最小・編集禁止**。
- shot報告フォーマット: 日時/`shots/`対象4枚/g1_title・draft・action・showdown各OK・NG/DoD判定。推測で閉じない。
- TASK_QUEUE: 追記専用。1タスク終わるごとに次を1つ以上足す。担当は `jcode`/`Claude`/`裏ジョブ` で明記。
- コミット対象外: `build*/` `shots/` 中間exe。直下 `shooting.exe` はビルド通過＋shot目視OK時のみ。
