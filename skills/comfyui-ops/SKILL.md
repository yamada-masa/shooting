---
name: comfyui-ops
description: ComfyUI画像生成の手順（queue確認・モデル絞り・VRAM配慮）。Claude/jcode/裏ジョブ共通。
---

# ComfyUI Ops

1. queue空確認（:8188）。詰まりがあれば着手しない。
2. モデルは軽量1つに絞る（複数常駐禁止）。
3. 漢字牌は対象外（矩形＋数字＋漢字1字の土台で代用）。
4. VRAM確認→1ジョブずつ実行→OOM即停止。
5. 出力は `raylib_proto/assets/` に置くまで。受入・結線はjcode判断（勝手にadd/結線しない）。
