---
name: rx26-server-ops
description: RX26(192.168.1.26)へのSSH接続・ComfyUIネストパス・RTX4060直列運用の共通土台。Claude/jcode/裏ジョブ共通。
---

> 占有: 裏ジョブ（実行）・Claudeは文書整備のみ ／ 可: 接続確認 ／ 不可: 並列起動・クレデンシャル出力転記・`raylib_proto/src/g1_side.cpp` 編集

# RX26 Server Ops

- 接続: `<RX26_USER>@<RX26_HOST>`（例を各環境で読替・鍵パスは `<SSH_KEY_PATH>` のプレースホルダで扱い実値は書かない）。BatchMode可。
- ComfyUI: リポジトリは `~/ComfyUI/ComfyUI/`（ネスト。外側はラッパー）。ポート `:8188`。
- GPU: RTX4060 8GB。**直列1ジョブのみ・並列禁止・OOM即停止**。
- 再起動で driver mismatch は解消済み（2026-12-06確認: NVRM 595.112.07、nvidia-smi可、docker --gpus可）。作業前に再確認すること。
- 担当表記: Claude/jcode/裏ジョブ。重い処理は裏ジョブ、判断はHANDOFF経由。
