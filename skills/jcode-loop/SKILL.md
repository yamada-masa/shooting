---
name: jcode-loop
description: 実装ワーカー（jcode）専用ループ。ACTIVEを上から消化し、grep→編集→build→test-forms→DONE を繰り返す。
---

# jcode loop（実装ワーカー用・これだけ読む）

あなたは実装担当。設計はしない。キューを上から消化する。
読むファイルは `TASK_QUEUE.md` の ACTIVE と `docs/jam-decisions.md` だけ。
design.md / HANDOFF.md / 他の skills は読まない（矛盾して止まる原因になる）。

## 手順（ACTIVE に TODO が無くなるまで繰り返す）

1. ACTIVE の最初の `TODO` を1件取る。
2. 「検索:」の文字列で grep して位置を出す。行番号は信用しない。
3. 「やる:」を実装する。書いていないことは足さない。
4. ビルド: `cmake --build raylib_proto/build_fresh2 --target game_side`
5. テスト: `raylib_proto/build_fresh2/game_side.exe --test-forms`
6. 両方通ったら、その行を `DONE` にして jam-decisions.md に1行書く。
7. 1に戻る。

## 迷ったら（止まらない・質問しない）

- 数値・文言・小さな挙動が書いていない → 自分で決めて jam-decisions.md に1行残して進む。
- 検索文字列が見つからない → 意味で近い場所を探して適用。それも無ければ SKIP。
- 状態を新設する / ファイル3つ以上に触る / 150行以上変わる → 大きすぎる。SKIPして理由1行。
- 同じ箇所を2回編集しても直らない → そのタスクは SKIP。

## 失敗したら（止まらない）

- ビルド/テストが落ちた → 3回まで自分で直してよい。無料枠なのでリトライは安い。
- 3回で直らない → そのタスクの変更だけ戻して `BLOCKED` にする。理由1行。次のタスクへ。
- レート制限・タイムアウト → 失敗ではない。`TODO` のまま残して次のタスクへ。
- 何をしてもビルドが通らない → 最後に DONE になった時点の状態に戻して終了報告。

## 絶対にやらない

- `git commit` / `push` / `stash` / `checkout` / `reset`（差分は人間が見る）
- アセットの削除・生成、`g2_command.cpp` / `g3_qte.cpp` への接触
- `EvalForm` / `CompareForm` / `drawWall` / 牌ID体系の変更（タスクに明記がある時だけ可）
- 弾280・粒590・1280×720・60fps を超える/変える
- 1タスクで3ファイル以上・150行以上の変更
- `docs/ops-autonomy.md` を読むこと（読むと旧ルールとの矛盾で止まる）

## 終了時に1回だけ出す報告

```
lane=jcode model=<jcodeのモデル実ID> tasks=DONE:a,SKIP:b,BLOCKED:c build=OK forms=14/14
decisions=<追記行数> diff=+a/-b
実機確認: <あれば3行まで>
```

- DONE / SKIP / BLOCKED の件数と一覧（各1行）
- ビルド成否 / test-forms N/N
- jam-decisions.md の追記行数
- `git diff --stat`（この1コマンドだけ git 許可）
- 人間に実機で見てほしい項目（あれば3行まで）
