---
name: rx26-server-ops
description: RX26(192.168.1.26)へのSSH接続・ComfyUIネストパス・RTX4060直列運用の共通土台。Claude/jcode/裏ジョブ共通。
---

# RX26 Server Ops

- 接続: `masato@192.168.1.26`、鍵は各環境のパスに読み替え（Windows例: `C:\Users\mys05\.ssh\id_ed25519_26`）。BatchMode可。
- ComfyUI: リポジトリは `~/ComfyUI/ComfyUI/`（ネスト。外側はラッパー）。ポート `:8188`。
- GPU: RTX4060 8GB。**直列1ジョブのみ・並列禁止・OOM即停止**。
- 再起動で driver mismatch は解消済み（2026-12-06確認: NVRM 595.112.07、nvidia-smi可、docker --gpus可）。作業前に再確認すること。
- 担当表記: Claude/jcode/裏ジョブ。重い処理は裏ジョブ、判断はHANDOFF経由。
