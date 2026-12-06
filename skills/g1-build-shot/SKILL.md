---
name: g1-build-shot
description: g1_side試作のビルド直下更新 shot目視コミット鉄則。jcode/Claude共通。
---

> 占有: Claude（文書整備）・実行はjcode直列 ／ 可: 手順の明確化 ／ 不可: `raylib_proto/src/g1_side.cpp` 編集・shot実行・中間exe/クレデンシャル扱い

# G1 Build Shot

g1_side.cpp を触ったらこの順で閉じる。推測で閉じない。

1. ビルド: `cmake --build raylib_proto/build_fresh2 --target game_side`
2. 直下更新: `copy /y raylib_proto\build_fresh2\game_side.exe shooting.exe`
   - ROMは必ず直下 `shooting.exe`。中間は `build_fresh2` のみ。`build*/`・`shots/` 中間exe・`shots/g1_story.png`・`shots/progress_*.mp4` はコミットしない。
3. shot: `game_side.exe --shot`（約50秒）。`shots/` 直下に `g1_title.png g1_draft.png g1_action.png g1_showdown.png` の4枚＋ `g1_story.png`（ST_STORY）が出る。
4. 目視: `read` で4枚見る。確認点は `g1-verify` 参照。文字化け・真っ黒・英語残り・敵不在の素振りがあれば戻る。
5. コミット: 目視OK時のみ `git add HANDOFF.md g1_side.cpp shooting.exe shots/ TASK_QUEUE.md` してコミット＋push。NG時はコミットしない。
6. ロック: `g1_side.cpp` はjcode占有中。Claude・裏ジョブは読み取り最小・編集禁止。競合は後着がstash。
