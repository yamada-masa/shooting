# 自律運用 正本（2026-12-12 / jcode体制）

本書は運用の正本。矛盾したら上位を採る。

## 優先順位（上が勝つ。矛盾したら上位を採り、下位に superseded 注記を1行足す）

1. 本書 docs/ops-autonomy.md
2. skills/jcode-loop/SKILL.md
3. TASK_QUEUE.md の ACTIVE
4. skills/review-cycle §7（天の声方式）
5. その他の skills / design.md / HANDOFF.md / fb-tasks / review-system / task-template

裁定は Claude Code が行う。jcode は裁定しない。

## 役割

| レーン | 担当 | やること | やらないこと |
|---|---|---|---|
| jcode | 実装ワーカー | ACTIVE を上から消化。grep→編集→build→test-forms→DONE | 設計判断・正本探索・レビュー |
| arbiter | Claude Code（muse-spark級以上） | 正本整合・矛盾裁定・タスク分解・ACTIVE供給・非同期レビュー | 常時コード編集（単一ライター時のみ奪取） |
| classify | 分類モデル（decision系） | ACTIVE 行に S/M/L を付与 | コード生成・採否判断 |
| measure | スクリプト | grep件数・diff行数・test-forms N/N・shot EXIT・png枚数 | —（LLMに数えさせない） |
| R2visual | vision対応モデル or 人間 | 39アセット目視・shot 11枚目視 | テキストのみのモデルで代用しない |
| human | 人間 | マイルストーンの天の声・出荷判断・コミット | 毎タスクの承認 |

## 完了の2段定義

- **実装完了** = 実装 + build OK + test-forms ALL OK + jam-decisions.md 追記。
  → **jcode が自己判定してよい。** 報告に「実装完了」と書け。
- **FB対応完了** = R1/R2/R3 独立レビュー通過。
  → 人間と Claude Code の領域。jcode は関与しない。「FB対応完了」とは書くな。

## 明示的に解除する旧ルール（superseded）

| 旧ルール | 出典 | 本体制での扱い |
|---|---|---|
| 「依頼は1件のみ・先食い禁止」 | review-cycle §4 | superseded。ACTIVE を上から連続消化する |
| 「直列・1件ずつ・並走禁止」 | review-cycle §6 | superseded。同上 |
| 「STG14秒/DRAFT3秒/SHOWDOWN5秒の尺変更・新規演出の追加」禁止 | review-cycle §5 | 解除。本バッチは尺と状態遷移の変更が目的 |
| 「尺破壊は即戻し」 | review-cycle §7 L2 | 適用しない |
| 「状態:未着手（着手指示待ち）」 | HANDOFF / TASK_QUEUE | ACTIVE に入った時点で着手承認済み |
| 「提案・未実装／採用はTASK_QUEUE指示に従う」 | design-weapon-growth / design-boss-battle | ACTIVE 化＝採用済み |
| 「実装前に決める」5件 | design-vs-cycle §9 | 下の既定値表で確定済み |
| 「スコープ外を混ぜない」 | task-template | DoD達成に必要な付随変更は許可（jam-decisionsにログ必須） |
| 「ROM更新は人間ゲート」 | review-cycle §7 | CMake POST_BUILD の自動コピーは対象外 |
| 「作り手は自己判定しない」 | review-system | FB対応完了の話。実装完了は自己判定可 |

## 既定値表（jcodeは迷ったらここ。無ければ自分で決めて jam-decisions に1行）

| 項目 | 既定値 |
|---|---|
| ドラフト発火 | 布陣片ゲージ: 撃破+2 / カプセル+1 / 生存5秒+1 / 閾値20 / 上限6回 |
| ST_ACTION | 存続・1.0秒のレベルアップ演出（shotMode 0.5秒） |
| ボス | STG 8秒 → 捨て引き3手 → 役完成先着で必殺技決着。未完成なら ST_BOSS へ戻る |
| 補給hp | 初期100 / ドラフト-3or-4 / 紅2枚-4 / 蒼2枚+8 / カプセル+4 / ボス勝利+10 / 救済-30 / 0でGAMEOVER |
| LIFE | 1。被弾即死。蒼シールド所持時は1チャージ消費で無効化（6秒で1回復） |
| シールド | チャージ上限=所持蒼牌の種類数 / 6秒で1回復 |
| 砲座 | 所持紅牌の種類ごとに常設 / 間隔0.35秒 / 弾速600 / 威力1 / 注: 紅5は除く（主砲弾速+100の核） |
| 背後敵 | stageNo>=2 / 間隔6秒 / 予告0.4秒 / vx=+150 / 同時数<=前方の半分 / 注: 6秒最低間隔＋満了後抽選E3=10%/E4=20%/E5=30% |
| Ending | S→A→C→B の順。C条件は碧6枚以上 |
| BGM | 通し1曲のまま。切替実装はしない |
| 持ち越し | 補給とスコアのみ。手牌は毎ステージリセット |

## タスク分割基準（Claude Code が守る）

- 1タスク = 検索文字列 1〜3箇所 / 変更 50行以内 / 新規状態 1個まで / 依存は前タスクの DONE のみ
- 大きくなるものは必ず割る。
  例: BOSS-2 → ①ヘルパ追加 ②決着関数と ST_SPECIAL ③経路差替 ④残骸削除
- 全タスクに「失敗時:」を1行書く。これが無いと jcode は止まる。
- 全タスクに「検索:」を書く。行番号は書かない（ズレる）。

## 暴走防止（機械ゲート）

| 条件 | 動作 |
|---|---|
| 1タスクで3ファイル以上 or 150行超 | SKIP（理由1行） |
| 同一タスクで3回失敗 | BLOCKED（再挑戦しない） |
| 1実行で20タスク or 60分経過 | サマリを出して終了 |
| 毎タスク終了時に build が通らない | そのタスクの変更だけ戻す（＝常にコミット可能な状態を維持） |
| レート制限・タイムアウト | 失敗ではなく一時停止。TODO のまま残して次へ（jam-decisionsに1行） |

## 単一ライター（書き込みトークン）

- `raylib_proto/src/g1_side.cpp` の編集権は既定で **jcode が保有**。
- arbiter が書くときだけ奪取する。奪取中は jcode を非コードタスク（shot検証・ログ整理）かアイドルに置く。
- 奪取・返却の記録は HANDOFF.md 末尾に1行追記（先頭ロック行は更新しない）:
  ```
  2026-12-12 14:30 writer=jcode→arbiter task=T05 理由=複数箇所整合
  2026-12-12 15:10 writer=arbiter→jcode task=T05 DONE
  ```

## モデル割当（2026-12-12 / レーンとモデルは分離して記録する。モデル名は実行時に解決し、本文中のモデル名は例示にすぎない）

```
lane=jcode    model=<jcodeのモデル実IDをそのまま転記>  fallback=<jcode側で決める>
lane=arbiter  model=<claude-code側で決める>
lane=classify model=<decision系>
lane=measure  model=none（tools/verify スクリプト）
lane=R2visual model=<vision確認後に記入>  fallback=human
```

- レーン名はモデル名ではない。モデル差し替えで運用文書を書き換えないため、レーン名とモデル名は分離して記録する。
- 無料枠・既定枠に secrets を載せない。プロンプトに載せるのは ACTIVE 1件＋該当コード抜粋のみ。

## 報告様式（全レーン共通）

```
lane=jcode model=<jcodeのモデル実ID> task=T03 result=DONE build=OK forms=14/14 shot=EXIT0 diff=+18/-3
```

result は `DONE` / `SKIP` / `BLOCKED` の3語のみ。
