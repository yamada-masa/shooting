---
name: stable-audio-worker
description: Stable Audio 3.0でBGM/SE生成。TinyBgmWorker(:8100)→docker audio-cloud:local。Claude/jcode/裏ジョブ共通。
---

> 占有: 裏ジョブ（生成）・jcode（受入）・Claudeは文書整備のみ ／ 可: 手順の明確化 ／ 不可: クレデンシャル出力転記・並列起動・`raylib_proto/src/g1_side.cpp` 編集

# Stable Audio Worker

- 経路: `<SOUND_DIR>/gen1.sh`・`generate_all.sh` → `docker run --gpus all audio-cloud:local`。worker経由が正規ルート。
- モデル: BGM=`stabilityai/stable-audio-3-medium`、SE=`stabilityai/stable-audio-3-small-sfx`。
- 認証: HF_TOKENは `<SOUND_DIR>/.env` から読む。**値の中身は出力・転載しない（存在確認のみ）**。
- 後処理: ffmpegで `bgm/*.ogg`、`se/*.wav` 化し `raylib_proto/assets/` へ。受入は後追い。
- 運用: 直列1ジョブのみ。短時間・軽プロンプトから。docker GPU状態は作業前に確認。
- 担当: 生成は裏ジョブ、受入判断はjcode（HANDOFF依頼経由）。
