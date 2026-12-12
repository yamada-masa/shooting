---
name: g1-build-shot
description: g1_side試作のビルド直下更新 shot目視コミット鉄則。jcode/Claude共通。
---

> 最終更新: 2026-12-12 / 根拠: docs/spec-jam-v0.1.md

> 占有: Claude（文書整備）・実行はjcode直列 ／ 可: 手順の明確化 ／ 不可: `raylib_proto/src/g1_side.cpp` 編集・shot実行・中間exe/クレデンシャル扱い

# G1 Build Shot

g1_side.cpp を触ったらこの順で閉じる。推測で閉じない。

1. ビルド: `cmake --build raylib_proto/build_fresh2 --target game_side`
2. 直下更新: `copy /y raylib_proto\build_fresh2\game_side.exe shooting.exe`
   - ROMは必ず直下 `shooting.exe`。中間は `build_fresh2` のみ。`build*/`・`shots/` 中間exe・`shots/g1_story.png`・`shots/progress_*.mp4` はコミットしない。
3. shot: `game_side.exe --shot`（約50秒）。`shots/` 直下に次の13枚が出る: `g1_title.png` `g1_story.png` `g1_story2.png` `g1_story3.png` `g1_draft.png` `g1_action.png` `g1_bossstg.png` `g1_debrief.png` `g1_discard1.png` `g1_discard2.png` `g1_boss1.png` `g1_boss2.png` `g1_showdown.png`。確認手順として、生成されたPNG一覧（13枚）を報告に含める。spec §12.2の台帳新規5枚 `g1_fly` / `g1_boss_discard` / `g1_boss_special` / `g1_ending` / `g1_gameover` は目標名で、現行コードは未出力。
4. 目視: `read` で13枚見る。確認点は `g1-verify` 参照。文字化け・真っ黒・英語残り・敵不在の素振りがあれば戻る。
5. コミット: 目視OK時のみ `git add HANDOFF.md g1_side.cpp shooting.exe shots/ TASK_QUEUE.md` してコミット＋push。NG時はコミットしない。
6. ロック: `g1_side.cpp` はjcode占有中。Claude・裏ジョブは読み取り最小・編集禁止。競合は後着がstash。

## コミットメッセージの書き方（ヒアドキュメント禁止）

1. 禁止: `git commit -m "$(cat <<'EOF' ... EOF)"` 形式。この環境（シェルラッパー経由）ではヒアドキュメントが展開されず、コミットメッセージが文字列 `$(cat <<'EOF'` のまま記録されて壊れる（実例3件: d67ed10 / 2f9745c / 7316824）。
2. 推奨: Write ツールでメッセージをファイル（例: `.git/COMMIT_MSG_TMP`）に書いてから `git commit -F <ファイル>` を使う。末尾に空行＋`Co-Authored-By: Claude Code <noreply@anthropic.com>` を入れる。
3. 代替: 1行メッセージなら `git commit -m "1行"`（シェル変数・コマンド置換を含めない）。
4. コミット後に必ず `git log --oneline -1` でメッセージが正しく入ったか確認する。壊れていたら報告する（履歴書換えはforce pushが必要なため勝手にやらない）。
5. pushは `git push origin main`。force pushは禁止（ユーザーの明示指示がある場合のみ）。
