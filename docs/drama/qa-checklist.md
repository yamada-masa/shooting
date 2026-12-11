# ドラマJSON QAチェックリスト

最終更新: 2026-12-12 / 対象: `docs/drama/short-story.md` `stage1.json` `stage2.json` `stage3.json` `assets.json`

## 1. 正しさ検査（4項目）

### C1. JSONパース

3ファイルすべてが `json.load` でエラーなく読めること。

```powershell
python -I -c "import json; [json.load(open(f'docs/drama/stage{i}.json', encoding='utf-8')) for i in (1,2,3)]; print('OK')"
```

合格条件: 終了コード 0、例外なし。

### C2. 参照IDの実在（参照切れゼロ）

stage JSON が参照する `bg` / `bgm` / `chars[].id` / `chars[].expr` が、すべて `assets.json` の実在マップに存在すること。`todo` 配下は参照禁止。

```powershell
python -I -c @"
import json, glob
a=json.load(open('docs/drama/assets.json', encoding='utf-8'))
bad=[]
for p in sorted(glob.glob('docs/drama/stage*.json')):
    d=json.load(open(p, encoding='utf-8'))
    for s in d['scenes']:
        if s['bg'] not in a['backgrounds']: bad.append((p,s['id'],'bg',s['bg']))
        if s['bgm'] not in a['bgm']: bad.append((p,s['id'],'bgm',s['bgm']))
        for c in s['chars']:
            ch=a['characters'].get(c['id'])
            if ch is None: bad.append((p,s['id'],'char',c['id'])); continue
            if c['expr'] not in ch['expressions']: bad.append((p,s['id'],'expr',c['expr']))
print('broken_refs=', len(bad))
for b in bad: print(b)
"@
```

合格条件: `broken_refs= 0`。

### C3. 表情の妥当性（違反ゼロ）

`chars[].expr` がキャラの表情定義に含まれること。

| キャラ | 許可される expr |
| --- | --- |
| `rina` | `normal` / `smile` / `angry` / `sad` |
| `rival` | `normal` / `angry` |

合格条件: 上記以外の `expr` が 0 件（C2 の出力で `'expr'` 行が 0 件）。

### C4. wait の範囲（違反ゼロ）

すべての `lines[].wait` が 0.0〜3.0 であること。

```powershell
python -I -c @"
import json, glob
bad=[]
for p in sorted(glob.glob('docs/drama/stage*.json')):
    d=json.load(open(p, encoding='utf-8'))
    for s in d['scenes']:
        for i,l in enumerate(s['lines']):
            if not (0.0 <= l['wait'] <= 3.0): bad.append((p,s['id'],i,l['wait']))
print('wait_violations=', len(bad))
for b in bad: print(b)
"@
```

合格条件: `wait_violations= 0`。

## 2. 目的達成検査（ユーザーFB原文との突合）

| # | FB原文 | 判定 | 該当シーンID | 根拠 |
| --- | --- | --- | --- | --- |
| P1 | 「君は戦闘機で出撃してボスを倒すんだというのが最低限わからないといけない」 | 満たす | `s1_brief_1` / `s2_brief_1` / `s3_brief_1` | 各話 briefing 1/3 に「君は戦闘機で出撃し、ボスを倒すんだ。」を配置。 |
| P2 | 「ボスは一筋縄ではいかないからボスとこちらのチームの駆け引きで戦うんだ」 | 満たす | `s1_brief_2` / `s2_brief_2` / `s3_brief_2` | 「一筋縄ではいかない」「ボスとこちらのチームの駆け引きで戦うんだ」を配置。 |
| P3 | 「数字を奪い合い有利な陣形を作りボスを追い詰めるんだ」 | 満たす | `s1_brief_2` / `s2_brief_2` / `s3_brief_2` | 「数字を奪い合い、有利な陣形を作ってボスを追い詰める。」を配置。 |
| P4 | 「一話目のデブリーフィング主旨: うまくやったね」 | 満たす | `s1_debrief_1` | リナの台詞「うまくやったね！」を配置。 |

### 判定の再実行

```powershell
python -I -c @"
import json
must={
 's1_brief_1':'君は戦闘機で出撃し、ボスを倒すんだ。',
 's1_brief_2':'ボスとこちらのチームの駆け引きで戦うんだ。',
 's3_brief_2':'数字を奪い合い、有利な陣形を作ってボスを追い詰める。',
 's1_debrief_1':'うまくやったね！',
}
found={k:False for k in must}
for p in ('docs/drama/stage1.json','docs/drama/stage2.json','docs/drama/stage3.json'):
    d=json.load(open(p, encoding='utf-8'))
    for s in d['scenes']:
        txt=''.join(l.get('text','') for l in s['lines'])
        for k,v in must.items():
            if s['id']==k and v in txt: found[k]=True
print(found)
print('all_met=', all(found.values()))
"@
```

合格条件: `all_met= True`。不合格なら `short-story.md` または該当 stage JSON を修正して再検査する。

## 3. 既存ファイル無変更検査

対象: `docs/story.md` / `docs/scenario.md` / `design.md` / `HANDOFF.md` / `TASK_QUEUE.md`。

```powershell
cd C:\Users\mys05\project\shooting\shooting
git status --porcelain -- docs/story.md docs/scenario.md design.md HANDOFF.md TASK_QUEUE.md
```

合格条件: 作業開始時点の状態から差分が増えていないこと。開始時点で `HANDOFF.md` に既存の変更がある場合は、そのハッシュが変わっていないことを `sha256sum` で確認する。

## 4. 構造検査（推奨）

```powershell
python -I -c @"
import json, glob
for p in sorted(glob.glob('docs/drama/stage*.json')):
    d=json.load(open(p, encoding='utf-8'))
    phases={}
    ids=set()
    for s in d['scenes']:
        phases[s['phase']]=phases.get(s['phase'],0)+1
        assert s['id'] not in ids, ('dup', p, s['id']); ids.add(s['id'])
        assert s['lines'], ('empty lines', p, s['id'])
        assert 0.0 <= s['fx']['flash'] <= 1.0
        assert 0.0 <= s['fx']['shake'] <= 1.0
        for l in s['lines']:
            assert l['text'].strip(), ('empty text', p, s['id'])
            assert l['type'] in ('narration','speech')
            if l['type']=='speech': assert l.get('speaker')
    print(p, phases)
print('structure OK')
"@
```

合格条件: `structure OK`、各ファイル `briefing=3, midbattle=1, debriefing=2`。

## 5. チェック結果の記録欄

| 検査 | 結果 | 数値 |
| --- | --- | --- |
| C1 JSONパース |  | 3/3 |
| C2 参照切れ |  | 0 |
| C3 表情違反 |  | 0 |
| C4 wait違反 |  | 0 |
| P1 目的 |  | 満たす |
| P2 駆け引き |  | 満たす |
| P3 数字と陣形 |  | 満たす |
| P4 デブリーフ主旨 |  | 満たす |
| 既存ファイル無変更 |  | 5/5 |
