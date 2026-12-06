---
name: asset-pipeline
description: make_assets.py土台→サーバー本番→受入後追いの流れ。未追跡10件の方針待ち運用。
---

> 占有: 裏ジョブ（生成）・jcode（受入結線）・Claude（文書整備） ／ 可: 流れの明確化 ／ 不可: `raylib_proto/src/g1_side.cpp` 編集・無断add・全体再実行・クレデンシャル転記
> 注記(2026-12-06): `make_assets.py` の全体実行で本番img3+SE5が上書きされた事故あり。以降は個別関数指定のみ・全体実行禁止。

# Asset Pipeline

1. 土台: `raylib_proto/assets/make_assets.py`（Pillow+numpyのみ。小容量生成）。
2. 本番: ComfyUI画像／Stable Audio音声は裏ジョブで直列生成（RTX4060配慮）。
3. 受入後追い: 出来た分から `raylib_proto/assets/` に置く。使う分だけjcodeが結線。**Claudeは勝手にaddしない**。
4. 未追跡10件（`op_rina_*`x4/`rival_*`x2/`tile_*`x4）は方針待ち: (1)未追跡のまま (2)削除 (3)使う分だけ受入。HANDOFF次タスクの[受入]行の方針に従う。
- DoD: 毎回shot目視。合成音→本番音、土台絵→本番絵へ1件ずつ置換。
