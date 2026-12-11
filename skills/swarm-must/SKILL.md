---
name: swarm-must
description: メインタスク禁止・必ずswarmに振る。jcode専用運用ルール。
---

# Swarm Must

- メインエージェントはタスクを直接実行しない。必ずswarmに振る。
- 作業は todo lane に切り、worker に割り当てて並列化する。
- 報告は完了時のみ。止まらず進める。
- g1_side.cpp は競合回避のため lane 占有を守る。後着は stash。
- 検証は shot/test-forms の現物確認で閉じる。推測で閉じない。
