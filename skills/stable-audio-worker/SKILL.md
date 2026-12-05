---
name: stable-audio-worker
description: Stable Audio 3.0でBGM/SE生成。TinyBgmWorker(:8100)→docker audio-cloud:local。Claude/jcode/裏ジョブ共通。
---

# Stable Audio Worker

- 経路: `~/sound/gen1.sh`・`generate_all.sh` → `docker run --gpus all audio-cloud:local`。worker経由が正規ルート。
- モデル: BGM=`stabilityai/stable-audio-3-medium`、SE=`stabilityai/stable-audio-3-small-sfx`。
- 認証: HF_TOKENは `~/sound/.env` から読む。**中身は出力・転載しない**。
- 後処理: ffmpegで `bgm/*.ogg`、`se/*.wav` 化し `raylib_proto/assets/` へ。受入は後追い。
- 運用: 直列1ジョブのみ。短時間・軽プロンプトから。docker GPU状態は作業前に確認。
- 担当: 生成は裏ジョブ、受入判断はjcode（HANDOFF依頼経由）。
