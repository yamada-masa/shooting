---
name: g1-enemy
description: G群配置の型。FLY4-wave ACTION当て先と継ぎ足し。耐久と早撮りで敵写り確保。jcode/Claude共通。
---

> 占有: jcode（適用）・Claudeは文書整備のみ ／ 可: 型の明確化 ／ 不可: `raylib_proto/src/g1_side.cpp` をClaude/裏ジョブが編集・shot実行

# G1 Enemy

敵不在の素振りを直す型。種類・弾幕・絵は変えない。配置と耐久とshot timingだけ触る。

- FLY: `spawnT=1.6f`、waveは `(frame/100 + draftIdx*2) % 4`。3体V字/混成/縦3連/2体追い。yは150〜H-180に収める。HP・速度・kindは既存のまま。
- ACTION突入: `confirm` 通過時に当て先5体を kind0 のみで置く。例: ay=300+rng%120、W-240/W-160±60/W-80±110、vx=-40。弾幕なし。
- ACTION中継ぎ足し: `spawnT=0.9f` で kind0 を2体ずつ、低速漂流、発射なし。必殺の当て先が切れない用。
- 耐久: shotで写したい敵はHP 20〜30に上げる。必殺で即溶けするHP1〜6のまま置かない。
- shot: `actionT > 0.5f` で早撮りする。1.0fまで待つと溶けて写らない。
- DoD: action shotで敵または敵弾が見える。STG14秒の待てる感を壊さない。
- 禁止: 新規絵・新規弾幕・速度いじりは別タスクにする。`g1_side.cpp` はjcodeが直列適用。
