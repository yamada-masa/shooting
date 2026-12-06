> 占有: Claude文書整備 ／ 可: 本注記の更新 ／ 不可: `raylib_proto/src/g1_side.cpp` 読取編集・ビルド/shot実行・クレデンシャル転記
> superseded(2026-12-06): 状態名・遷移（TITLE/AUTO_FLY/CUTIN_SLOW/ACTION_PLAY/ENDING）は旧試作のもの。現行状態（ST_STORY/DRAFT/ACTION/SHOWDOWN/DISCARD等）は `../../design.md` §2・§7を正とする。本文は履歴として残す。

# 01 状態遷移と時間制御

## 状態一覧

- `TITLE` タイトル。決定で開始。
- `AUTO_FLY` 3Dオート進行。操作不要。回避と撃破は自動。
- `CUTIN_SLOW` 危機でスロー。手札3枚から1枚を選ぶ。
- `ACTION_PLAY` 選択した行動を3Dで自動再生。派手カメラ。
- `ENDING` 結末表示。決定でタイトルに戻る。
- `PAUSED` は独立フラグ。`P` や `START` で切替。

## 遷移

```mermaid
stateDiagram-v2
  TITLE --> AUTO_FLY: 決定
  AUTO_FLY --> CUTIN_SLOW: 危機点到達
  CUTIN_SLOW --> ACTION_PLAY: カード決定
  ACTION_PLAY --> AUTO_FLY: 再生終了かつ残りフェーズあり
  ACTION_PLAY --> ENDING: 最終フェーズ再生終了
  ENDING --> TITLE: 決定
```

## 時間制御

- 基本は `dt = min(GetFrameTime(), 0.05)`。
- `CUTIN_SLOW` では `timeScale = 0.05` を掛ける。
- 背景スクロールと敵弾は `dt * timeScale` で進む。
- カード選択カーソルとカットイン演出は `dt` のまま動かす。
- `ACTION_PLAY` は `timeScale = 1.0` に戻す。スクリプト時間 `t` で進行。

## AUTO_FLY の中身

- 自機は自動で前進。位置は `sin` で軽く揺らすだけ。
- 雑魚撃破と回避は自動。プレイヤー入力は無視する。
- 画面下にフェーズ名と無線会話を出す。観賞用。
- 所定距離で危機点に到達したら `CUTIN_SLOW` へ。
- 危機点は各フェーズ1回。合計5回。

## CUTIN_SLOW の中身

- 突入時に `timeScale` を落とす。効果音の代わりに画面フラッシュ。
- カメラは自機の斜め前方に回り込む。
- 2Dカットイン帯と手札3枚を表示する。
- 左右入力で選択。決定で `ACTION_PLAY` へ。
- 入力は `pad::Get()` の左右と `pad::Decide()` を使う。
- マウスクリックとタッチでも選べる。カード矩形を押したら決定。

## ACTION_PLAY の中身

- 事前構築した行動を使う。スティック操作は不要。
- カードごとの再生時間は `2.0秒から3.0秒`。
- 再生中は無敵にする。どのカードでも危機は切り抜ける。
- 終了時に状態タグを付与して次へ進む。
- カメラはカードごとに決めた動きをする。シェイクとズームを使う。

## 共通変数

- `phase` 1から5。`hand[3]` 現在の手札。`tags[2]` 保持タグ。
- `charge` 蓄電数。`trust` 同調評価。`densityDown` 敵密度低下。
- `actionId` 再生中のカード。`actionT` 再生経過時間。
- `timeScale` 現在の時間倍率。`paused` 一時停止旗。

## 失敗なしの設計

- 被弾死にゲームはしない。危機は必ず切り抜ける。
- 違いは派手さとタグだけ。正解は1つではない。
- `DAMAGED` は演出用の負荷タグ。死には直結させない。
