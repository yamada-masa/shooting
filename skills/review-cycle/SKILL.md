---
name: review-cycle
description: shot目視レビュー＋開発サイクル維持の定型手順。HANDOFF末尾追記・TASK_QUEUE枯渇防止・jcode直列依頼に使う。
---

> 占有: Claude（文書整備） ／ 可: 定型の明確化 ／ 不可: コード/ビルド/GPU起動・`raylib_proto/src/g1_side.cpp` 読取編集・HANDOFF先頭ロック行の更新・クレデンシャル転記

# Review Cycle

このスキルはレビュー役と開発サイクル維持の手順を定める。コード・ビルド・GPU起動には触れない。`raylib_proto/src/g1_side.cpp` はjcode占有中、読み取り最小・編集禁止。HANDOFF先頭ロック行は更新しない。

## 1. shot目視レビュー定型（HANDOFF末尾追記用）

- 日時／対象4枚（g1_title／g1_draft／g1_action／g1_showdown＋保存時刻）を書く。
- 4枚すべてに OK／NG を1行ずつ付ける。NGは見えた事実のみ。推測で閉じない。
- DoD判定は対象タスクのDoD原文を引き、達成／未達＋戻し先を1行で書く。
- 次担当は `jcode`／`Claude`／`裏ジョブ` のいずれか1名のみ。並走指示なし。
- 例:
  - `- YYYY-MM-DD HH:MM JST / Claude Code目視（コード無接触）`
  - `- 対象: shots/ 更新4枚（title／draft／action／showdown）`
  - `- g1_title: OK／NG（理由1行）`
  - `- g1_draft: OK／NG（理由1行）`
  - `- g1_action: OK／NG（理由1行）`
  - `- g1_showdown: OK／NG（理由1行）`
  - `- DoD判定: 対象XのDoDに対し 達成／未達（戻し先1行）`
  - `- 次担当: jcode／Claude／裏ジョブ（1名のみ）`

## 2. shot→動画→レビューの回し方

1. jcodeが直列1件ずつ `g1_side.cpp` のみ変更→ビルド通過。
2. `--shot` で4枚を `shots/` に保存（STG14秒／DRAFT3秒／SHOWDOWN5秒の尺は変えない）。
3. `shots/progress.mp4` があれば同条件で上書き更新（新規ファイル・新規絵・新規演出は増やさない）。
4. HANDOFF末尾に作業報告1節を追記（ロック行・他者報告は触らない）。
5. Claudeが定型フォーマットで目視のみ。NGは次タスク化し、潰し切らず次を足す。
6. 直下 `shooting.exe` はビルド通過＋shot目視OK時のみ更新。`build*/` `shots/` 中間exeはコミットしない。

## 3. TASK_QUEUE枯渇防止チェックリスト

- 1件終わるごとに次を1つ以上足す（Doneで終わりにしない）。
- 担当は `jcode`／`Claude`／`裏ジョブ` で明記（連名・並走なし）。
- DoDは `[shot目視]` か `[現物確認]` で閉じる（推測で閉じない）。
- `g1_side.cpp` が絡む場合は担当を `jcode` のみにする。
- 時間定数・新規絵・新規演出に触れない。
- `build*/` `shots/` 中間exeは入れない。直下 `shooting.exe` は通過＋目視OK時のみ。
- HANDOFFロック行は更新しない（末尾追記のみ）。

## 4. jcodeへの直列依頼ひな形

- 前提: `g1_side.cpp` はjcode占有、Claudeは触らない。競合は後着がstashして前を優先。
- 依頼はT〜X等から1件のみ指定し、U以降の先食い・並走をしない。
- 手順・DoD・コミット範囲（受入分＋HANDOFF更新＋目視OK分のみ）を1件ぶんだけ書く。
- 目視はClaudeが定型フォーマットで行い、OK後に次へ進む。

## 5. 禁止事項

- `g1_side.cpp` の読み取り・編集（jcode占有中）。
- HANDOFF先頭ロック行の更新。
- `build*/` `shots/` 中間exeのコミット提案。
- STG14秒／DRAFT3秒／SHOWDOWN5秒の尺変更、新規絵・新規演出の追加提案。
- クレデンシャルの出力。

## 6. スクラム運営（LeSS Hugeライト・1タスク=1スプリント）

- 単一バックログ: TASK_QUEUE.md E〜Zをそのまま使う。記載順＝着手順。直列・1件ずつ・並走禁止。
- エリア: Gameplay系H,I,J,K,L,T,U,V／Presentation系X,F,E／AssetServer系M,Z／Process系Y,S,N,O。エリアPOはjcode/Claude/裏ジョブを各タスクに明記（1名のみ）。
- スプリント: 1タスク完結で1スプリント。時間boxedしない。流れは着手→実装→shot→目視→報告→次へ。
- デイリー=HANDOFF末尾報告、レビュー=shot4枚＋progress.mp4、レトロ=skills更新。
- DoD共通: [shot目視]か[現物確認]で閉じる・推測で閉じない・build*/shots/中間exe入れない・直下shooting.exeは通過＋目視OKのみ。
- モダン合成: Team Topologies割付（jcode=ストリームアライン／裏ジョブ=プラットフォーム／Claude=イネーブリング）・unFIX最小3名・Shape Up圧縮（1タスク=1ベット・同時1件）・Continuous Discovery（毎shotを観察記録扱い）・DORA4行・トランクベース（main直結・後着stash優先）。

## 7. Tiered autonomy 天の声方式（2026夏以降準拠・人間を止めない）

- L1 自動通過（人を止めない）: 文書・キュー追記・shot目視・progress.mp4更新・土台/本番％棚卸し。HANDOFF末尾に自動ログし次へ進む。承認待ちなし。
- L2 機械ゲート（松山級チェック自動合否）: T敗因1語／U警告／V貢献／Xロゴ／I系回帰／F残件をチェックリストで合否。DoD原文を引き達成/未達＋戻し先1行。NGは自律で次タスク化（潰し切らず次を足す）。数字スコア・尺破壊・友軍開示違反は即戻し。
- L3 天の声（人間の最終チェックのみ）: 3話一巡・I系1家族・フリー一局などのマイルストーン区切りでのみ人間が実機プレイ。「面白い／待てる／納得」の一言だけが優先順位を変える。毎回のゲートにしない（20〜30回承認でゴム印化するため）。
- forcing function: diff・確信度・代替案・DoD原文引用を報告に必須化。ランダム抜き打ち監査＋担当交代で自動化バイアスを抑える。
- 適応的自律: タスク別信頼度で閾値を上げ下げ。低リスクは自動ログ＋非同期バッチ、高リスク／不可逆（ROM更新・マージ・外部送信・秘密情報）は人間ゲート。
- DORA4行をHANDOFF報告末尾に足す: `- DORA: deploy=shots 4枚 HH:MM / leadtime=着手HH:MM→目視HH:MM / fail=なしor戻し先X / restore=なしor次shotでOK`（読める範囲のみ・推測記入禁止）。
