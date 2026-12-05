---
name: asset-pipeline
description: make_assets.py土台→サーバー本番→受入後追いの流れ。未追跡10件の方針待ち運用。
---

# Asset Pipeline

1. 土台: `raylib_proto/assets/make_assets.py`（Pillow+numpyのみ。小容量生成）。
2. 本番: ComfyUI画像／Stable Audio音声は裏ジョブで直列生成（RTX4060配慮）。
3. 受入後追い: 出来た分から `raylib_proto/assets/` に置く。使う分だけjcodeが結線。**Claudeは勝手にaddしない**。
4. 未追跡10件（`op_rina_*`x4/`rival_*`x2/`tile_*`x4）は方針待ち: (1)未追跡のまま (2)削除 (3)使う分だけ受入。HANDOFF次タスクの[受入]行の方針に従う。
- DoD: 毎回shot目視。合成音→本番音、土台絵→本番絵へ1件ずつ置換。
