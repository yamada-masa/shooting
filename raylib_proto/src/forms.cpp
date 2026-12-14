#include "forms.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

int TileColor(int id) {
    if (id < 9) return 0;      // 紅
    if (id < 18) return 1;     // 蒼
    if (id < 27) return 2;     // 碧
    return 3;                  // 指令
}
int TileNum(int id) {
    if (id < 9) return (id % 9) + 1;
    if (id < 18) return ((id - 9) % 9) + 1;
    if (id < 27) return ((id - 18) % 9) + 1;
    return (id - 27) + 1; // 1..7
}
const char *KanjiNum(int n) {
    static const char *k[] = {"一","二","三","四","五","六","七","八","九"};
    if (n >= 1 && n <= 9) return k[n - 1];
    return "?";
}
const char *ColorName(int c) {
    if (c == 0) return "紅";
    if (c == 1) return "蒼";
    if (c == 2) return "碧";
    return "指令";
}

std::vector<int> SortedTiles(const std::vector<int> &v) {
    std::vector<int> s = v;
    std::sort(s.begin(), s.end(), [](int a, int b) {
        int ca = TileColor(a), cb = TileColor(b);
        if (ca != cb) return ca < cb;
        return TileNum(a) < TileNum(b);
    });
    return s;
}

// role: 0散開 1中堅 2連鎖 3完全 4三核 5天元 6指令刻みI-1 7一気通貫I-2 8対々和I-3 9混一色I-4 10清一色I-4
static bool HasIkkiJun(const int cnt[34]) {
    for (int c = 0; c < 3; c++) {
        bool ok = true;
        for (int n = 0; n < 9; n++) if (cnt[c * 9 + n] <= 0) { ok = false; break; }
        if (ok) return true;
    }
    return false;
}
const int KOKU_IDS[13] = {0,8,9,17,18,26,27,28,29,30,31,32,33};
// design §3-3: 未完成手の段階点比べ (role→面子数→対子数→タンヤオ可否)。正ならa勝ち
// T: 敗因1語。完成同士は点数差の主因、未完成は面子→対子→タンヤオ順。数字は出さない
const char *LoseReason(const FormResult &mine, const FormResult &boss) {
    bool aDone = (mine.role != 0), bDone = (boss.role != 0);
    if (aDone && bDone) {
        if (mine.score == boss.score) return "同格";
        // 点数の内訳差で主因を1語に
        if (mine.mentsu != boss.mentsu) return "面子差";
        if (mine.pairs != boss.pairs) return "対子差";
        if (mine.tanyao != boss.tanyao) return "中堅差";
        return "格差";
    }
    if (mine.mentsu != boss.mentsu) return "面子差";
    if (mine.pairs != boss.pairs) return "対子差";
    if (mine.tanyao != boss.tanyao) return "中堅差";
    return "同格";
}
// GF-5: 敗北の振り返り1行（数値は出さない）。差分から「○○まであと1つ」形を返す
const char *LoseReflect(const FormResult &mine, const FormResult &boss) {
    if (mine.mentsu < boss.mentsu) return "連鎖連結まであと面子1";
    if (mine.pairs < boss.pairs) return "あと対子1";
    if (!mine.tanyao && boss.tanyao) return "あと中堅1";
    if (mine.mentsu == boss.mentsu && mine.pairs == boss.pairs && mine.tanyao == boss.tanyao) return "同格：あと一手届かず";
    if (mine.mentsu != boss.mentsu) return "連鎖連結まであと面子1";
    if (mine.pairs != boss.pairs) return "あと対子1";
    return "同格：あと一手届かず";
}
int CompareForm(const FormResult &a, const FormResult &b) {
    // I-1: 完成同士は点数で比べる (role数値順にしない。新家族追加で既存順序を壊さない)
    bool aDone = (a.role != 0), bDone = (b.role != 0);
    if (aDone != bDone) return aDone ? 1 : -1;
    if (aDone && bDone) {
        if (a.score != b.score) return (a.score > b.score) ? 1 : -1;
        if (a.role != b.role) return (a.role > b.role) ? 1 : -1;
        return 0;
    }
    if (a.mentsu != b.mentsu) return (a.mentsu > b.mentsu) ? 1 : -1;
    if (a.pairs != b.pairs) return (a.pairs > b.pairs) ? 1 : -1;
    if (a.tanyao != b.tanyao) return (a.tanyao > b.tanyao) ? 1 : -1;
    return 0;
}

static bool IsTanyaoTiles(const std::vector<int> &tiles) {
    for (int t : tiles) {
        int c = TileColor(t), n = TileNum(t);
        if (c == 3) return false;
        if (n == 1 || n == 9) return false;
    }
    return true;
}
// 残り12枚から面子を最大何個抜けるか(正確分解・背理なし)。再帰で最大値を探す
static int MaxMentsuRec(int cnt[34]) {
    int i = 0;
    while (i < 34 && cnt[i] == 0) i++;
    if (i >= 34) return 0;
    int best = 0;
    // 刻子
    if (cnt[i] >= 3) { cnt[i] -= 3; best = std::max(best, 1 + MaxMentsuRec(cnt)); cnt[i] += 3; }
    // 順子
    {
        int c = TileColor(i), n = TileNum(i);
        if (c < 3 && n <= 7) {
            int a = i, b = i + 1, c2 = i + 2;
            if (TileColor(b) == c && TileColor(c2) == c && cnt[b] > 0 && cnt[c2] > 0) {
                cnt[a]--; cnt[b]--; cnt[c2]--;
                best = std::max(best, 1 + MaxMentsuRec(cnt));
                cnt[a]++; cnt[b]++; cnt[c2]++;
            }
        }
    }
    // この牌を捨てて(未完成手の最大面子数え用)
    cnt[i]--;
    best = std::max(best, MaxMentsuRec(cnt));
    cnt[i]++;
    return best;
}
// 残り枚数から正確に全部面子にできるか + 全部順子か。exact=trueなら捨て牌なし
static bool ExactMentsuRec(int cnt[34], int need, bool &allShuntsu) {
    int i = 0;
    while (i < 34 && cnt[i] == 0) i++;
    if (i >= 34) return need == 0;
    if (need <= 0) return false;
    // 刻子
    if (cnt[i] >= 3) {
        cnt[i] -= 3;
        bool sub = false;
        if (ExactMentsuRec(cnt, need - 1, sub)) { cnt[i] += 3; allShuntsu = sub; return true; }
        cnt[i] += 3;
    }
    // 順子
    {
        int c = TileColor(i), n = TileNum(i);
        if (c < 3 && n <= 7) {
            int b = i + 1, c2 = i + 2;
            if (TileColor(b) == c && TileColor(c2) == c && cnt[b] > 0 && cnt[c2] > 0) {
                cnt[i]--; cnt[b]--; cnt[c2]--;
                bool sub = false;
                if (ExactMentsuRec(cnt, need - 1, sub)) { cnt[i]++; cnt[b]++; cnt[c2]++; allShuntsu = (sub && true); return true; }
                cnt[i]++; cnt[b]++; cnt[c2]++;
            }
        }
    }
    return false;
}

FormResult EvalForm(const std::vector<int> &tiles) {
    int cnt[34] = {0};
    for (int t : tiles) if (t >= 0 && t < 34) cnt[t]++;
    int pairs = 0;
    for (int i = 0; i < 34; i++) pairs += cnt[i] / 2;
    bool tanyao = IsTanyaoTiles(tiles);
    // 国士: 13種各1以上 + どれか対子 + 計14
    if ((int)tiles.size() == 14) {
        bool ok = true;
        int have = 0;
        bool hasPair = false;
        for (int k = 0; k < 13; k++) {
            int id = KOKU_IDS[k];
            if (cnt[id] >= 1) have++;
            else ok = false;
            if (cnt[id] >= 2) hasPair = true;
        }
        if (ok && have == 13 && hasPair) {
            return {3000, "天元一撃陣", "国士無双相当", 4, 1, 0, 5, 13, true};
        }
    }
    // 完成形(4面子1雀頭)を全雀頭候補で試す
    bool found = false, foundShuntsu = false, foundTanyao = false;
    bool foundDaisan = false;
    for (int p = 0; p < 34; p++) if (cnt[p] >= 2) {
        int c2[34]; memcpy(c2, cnt, sizeof(c2));
        c2[p] -= 2;
        bool allSh = true;
        // 残り12枚が正確に4面子か
        int tmp[34]; memcpy(tmp, c2, sizeof(tmp));
        // ExactMentsuRecはallShuntsuを返すよう初期化
        bool subSh = true;
        // 全部順子かどうかは別途: 刻子を使わずに4順子できるか試す
        int t2[34]; memcpy(t2, c2, sizeof(t2));
        bool dummy = true;
        if (ExactMentsuRec(t2, 4, dummy)) {
            found = true;
            // 全部順子か判定: 刻子抜きで4順子できるか
            int t3[34]; memcpy(t3, c2, sizeof(t3));
            // 簡易: 刻子を一切使わず順子だけで4面子できるか
            bool onlySh = false;
            {
                int cc[34]; memcpy(cc, c2, sizeof(cc));
                bool okSh = true;
                for (int m = 0; m < 4; m++) {
                    bool made = false;
                    for (int i = 0; i < 34; i++) if (cc[i] > 0) {
                        int c = TileColor(i), n = TileNum(i);
                        if (c < 3 && n <= 7) {
                            int b = i + 1, c22 = i + 2;
                            if (TileColor(b) == c && TileColor(c22) == c && cc[b] > 0 && cc[c22] > 0) {
                                cc[i]--; cc[b]--; cc[c22]--; made = true; break;
                            }
                        }
                        okSh = false; break;
                    }
                    if (!made) { okSh = false; break; }
                }
                int left = 0; for (int i = 0; i < 34; i++) left += cc[i];
                if (okSh && left == 0) onlySh = true;
            }
            if (onlySh) foundShuntsu = true;
            foundTanyao = tanyao;
            // 大三元: 盾(31)機(32)核(33)の刻子3つ + 残り1面子1雀頭(今のpと残り1面子)
            if (cnt[31] >= 3 && cnt[32] >= 3 && cnt[33] >= 3) foundDaisan = true;
            break;
        }
    }
    if (foundDaisan) return {2000, "三核連結陣", "大三元相当", 4, 1, 0, 4, 0, false};
    // I-4: 染め1-2家族。清一色は単色14枚、混一色は単色+指令。新規絵なし
    if (found) {
        bool hasHonor = false; for (int i = 27; i < 34; i++) if (cnt[i] > 0) hasHonor = true;
        int useCol = -1; bool mixed = false;
        for (int c = 0; c < 3; c++) { bool any = false; for (int n = 0; n < 9; n++) if (cnt[c * 9 + n] > 0) any = true; if (any) { if (useCol < 0) useCol = c; else mixed = true; } }
        if (useCol >= 0 && !mixed) {
            if (!hasHonor) return {1200, "清一色陣", "チンイツ相当", 4, 1, 0, 10, 0, false};
            return {950, "混一色陣", "ホンイツ相当", 4, 1, 0, 9, 0, false};
        }
    }
    // I-3: 対々和1家族のみ。4刻子+雀頭。新規絵なし、既存を壊さない
    if (found) {
        for (int p = 0; p < 34; p++) if (cnt[p] >= 2) {
            int c2[34]; memcpy(c2, cnt, sizeof(c2)); c2[p] -= 2;
            int pon = 0; bool ok = true;
            for (int i = 0; i < 34; i++) { if (c2[i] == 3) pon++; else if (c2[i] != 0) { ok = false; break; } }
            if (ok && pon == 4) return {850, "対々和陣", "トイトイ相当", 4, 1, 0, 8, 0, false};
        }
    }
    // I-2: 一気通貫1系統のみ。同色123-456-789を含む完成形。新規絵なし、既存を壊さない
    if (found && HasIkkiJun(cnt)) return {900, "一気通貫陣", "イッキ相当", 4, 1, 0, 7, 0, false};
    // I-1: 指令刻み1家族のみ。完成形に指令牌の刻子1つ以上 (大三元除く)。新規絵なし、既存5陣形を壊さない
    if (found) {
        bool hasCmdPon = false;
        for (int i = 27; i < 34; i++) if (cnt[i] >= 3) { hasCmdPon = true; break; }
        if (hasCmdPon) return {800, "指令刻み陣", "役牌相当", 4, 1, 0, 6, 0, false};
    }
    if (found) {
        if (foundTanyao && foundShuntsu) return {1000, "完全連動陣", "タンヤオ+ピンフ複合(通称タンピン)", 4, 1, 1, 3, 0, false};
        if (foundTanyao) return {600, "中堅集結陣", "タンヤオ相当", 4, 1, 1, 1, 0, false};
        if (foundShuntsu) return {600, "連鎖連結陣", "ピンフ相当", 4, 1, 0, 2, 0, false};
        return {500, "統制陣形", "役なし完成", 4, 1, 0, 0, 0, false};
    }
    // 未完成: 段階点 (面子数→対子数→タンヤオ可否)
    int c3[34]; memcpy(c3, cnt, sizeof(c3));
    int mx = MaxMentsuRec(c3);
    bool hasPair = pairs > 0;
    // 国士進捗
    int kp = 0; bool kpair = false;
    for (int k = 0; k < 13; k++) { int id = KOKU_IDS[k]; if (cnt[id] >= 1) kp++; if (cnt[id] >= 2) kpair = true; }
    int sc = mx * 100 + pairs * 20 + (tanyao ? 30 : 0);
    return {sc, "散開陣形", "", mx, pairs, tanyao ? 1 : 0, 0, kp, kpair};
}

std::string TilesLine(const std::vector<int> &v) {
    std::string s;
    for (size_t i = 0; i < v.size(); i++) {
        char b[64];
        int tc = TileColor(v[i]), tn = TileNum(v[i]);
        // MJ-5: 指令はA〜G表示。判定不変、表示層のみ
        if (tc == 3) { const char *abc[7] = {"A", "B", "C", "D", "E", "F", "G"}; snprintf(b, sizeof(b), "指令%s%s", abc[tn >= 1 && tn <= 7 ? tn - 1 : 0], (i + 1 < v.size() ? " " : "")); }
        else snprintf(b, sizeof(b), "%s%s%s", ColorName(tc), KanjiNum(tn), (i + 1 < v.size() ? " " : ""));
        s += b;
    }
    return s;
}

std::vector<int> HandAfterDiscard(const std::vector<int>& hand14, int idx){ std::vector<int> t=hand14; if(idx>=0 && idx<(int)t.size()) t.erase(t.begin()+idx); return t; }

// 履歴と役ヒント用: 今の手持ちに候補2枚を足したら何になるか
std::string HintFor(const std::vector<int> &mine, const std::vector<int> &cand) {
    std::vector<int> t = mine;
    t.insert(t.end(), cand.begin(), cand.end());
    FormResult r = EvalForm(t);
    char b[160];
    snprintf(b, sizeof(b), "%s 面子%d 対%d", r.name.c_str(), r.mentsu, r.pairs);
    return std::string(b);
}
// SG-4 Part2: 1枚捨てた後の形(EvalForm.score)が最大になる捨て位置。同点は小さいindex優先で決定的。
// EvalForm/HandAfterDiscardは純粋関数(rng・グローバル不使用)なので新規rng消費はゼロ＝seed再現性に影響しない。
int BestDiscardIdx(const std::vector<int> &hand14) {
    int best = -1, bs = -1;
    for (int i = 0; i < (int)hand14.size(); i++) {
        int s = EvalForm(HandAfterDiscard(hand14, i)).score;
        if (s > bs) { bs = s; best = i; }
    }
    return best;
}
std::string BestHint(const std::vector<int> &mine, const int offer[9]) {
    // 9枚から2枚の全組み合わせで最良を1行表示 (36通りなので軽い)
    int bi = -1, bj = -1, bs = -1;
    std::string bn;
    for (int i = 0; i < 9; i++) for (int j = i + 1; j < 9; j++) {
        std::vector<int> t = mine; t.push_back(offer[i]); t.push_back(offer[j]);
        FormResult r = EvalForm(t);
        if (r.score > bs) { bs = r.score; bi = i; bj = j; bn = r.name; }
    }
    if (bi < 0) return "候補なし";
    char b[192];
    snprintf(b, sizeof(b), "狙い目 %d+%d %s", bi + 1, bj + 1, bn.c_str());
    return std::string(b);
}
void BestPair(const std::vector<int> &mine, const int offer[9], int &bi, int &bj) {
    bi = -1; bj = -1; int bs = -1;
    for (int i = 0; i < 9; i++) for (int j = i + 1; j < 9; j++) {
        std::vector<int> t = mine; t.push_back(offer[i]); t.push_back(offer[j]);
        FormResult r = EvalForm(t);
        if (r.score > bs) { bs = r.score; bi = i; bj = j; }
    }
}
// D: ヒント1行「○○まであと2枚！」＋国士は「13種中N種・対子あり/なし」。数字スコアは出さない
// MJ導線: 刻子/対子が鍵の形は素性を1文足す（判定不変・表示のみ）
std::string HintOneLine(const std::vector<int> &mine, const int offer[9]) {
    int bi = -1, bj = -1, bs = -1;
    FormResult best{0, "散開陣形", "", 0, 0, 0, 0, 0, false};
    for (int i = 0; i < 9; i++) for (int j = i + 1; j < 9; j++) {
        std::vector<int> t = mine; t.push_back(offer[i]); t.push_back(offer[j]);
        FormResult r = EvalForm(t);
        if (r.score > bs) { bs = r.score; bi = i; bj = j; best = r; }
    }
    if (bi < 0) return "候補なし";
    if (best.role == 5) {
        char b[96];
        snprintf(b, sizeof(b), "天元一撃まであと2枚！ 13種中%d種・対子%s", best.kokProgress, best.kokPair ? "あり" : "なし");
        return std::string(b);
    }
    // 対々和狙いは刻子/対子の素性を出す
    if (best.role == 8) {
        char b[96];
        snprintf(b, sizeof(b), "対々和まであと2枚！（刻子そろい狙い・対子%d）", best.pairs);
        return std::string(b);
    }
    // 現状の到達形から次に狙える本命だけ出す（中堅→連鎖→完全の順で段階化）
    FormResult cur = EvalForm(mine);
    const char *target = "中堅集結";
    if (cur.role >= 1) target = "連鎖連結";
    if (cur.role >= 2) target = "完全連動";
    if (best.role > cur.role) target = best.name.c_str();
    char b[96];
    snprintf(b, sizeof(b), "%sまであと2枚！", target);
    return std::string(b);
}
// CA-5: そろい検出(表示専用)。刻子(同牌3枚以上)と順子(同色3連続)に属する牌idを立てる。判定には使わない
bool SoloGroups(const std::vector<int> &hand, bool solo[34]) {
    for (int i = 0; i < 34; i++) solo[i] = false;
    int cnt[34] = {0};
    for (int t : hand) if (t >= 0 && t < 34) cnt[t]++;
    bool any = false;
    for (int i = 0; i < 34; i++) if (cnt[i] >= 3) { solo[i] = true; any = true; }
    for (int c = 0; c < 3; c++) {
        for (int n = 0; n < 9; n++) {
            int a = c * 9 + n, b = a + 1, d = a + 2;
            if (n <= 6 && cnt[a] > 0 && cnt[b] > 0 && cnt[d] > 0) { solo[a] = solo[b] = solo[d] = true; any = true; }
        }
    }
    return any;
}
// GF-1: DRAFT陣形行の進捗3要素（探索なし・構造名のみ・数値スコアなし）。
// 1:現在陣形(完成時cur.name／未完成は「散開陣形」) 2:面子・対子の進み(面子N・対子N) 3:次目標までの不足構造
void DraftProgress(const FormResult &cur, const FormResult &prv, char out3[3][128]) {
    const char *curName = (cur.role != 0) ? cur.name.c_str() : "散開陣形";
    snprintf(out3[0], 128, "現在:%s", curName);
    snprintf(out3[1], 128, "面子%d・対子%d", cur.mentsu, cur.pairs);
    if (cur.role == 5) snprintf(out3[2], 128, "次目標:完成維持");
    else if (cur.kokProgress >= 11 && !cur.kokPair) snprintf(out3[2], 128, "天元一撃まであと対子");
    else if (cur.kokProgress >= 11 && cur.kokPair) snprintf(out3[2], 128, "天元一撃まであと種");
    else if (cur.role >= 1 && cur.role < 3 && !cur.tanyao) snprintf(out3[2], 128, "次目標:完全連動まであと中堅");
    else if (cur.role >= 1 && cur.role < 3) snprintf(out3[2], 128, "次目標:完全連動まであと面子");
    else if (prv.role > cur.role) snprintf(out3[2], 128, "あと2枚で%s", prv.name.c_str());
    else if (cur.mentsu < 4) snprintf(out3[2], 128, "次目標:%sまであと面子", cur.role >= 2 ? "完全連動" : (cur.role >= 1 ? "連鎖連結" : "中堅集結"));
    else if (cur.pairs < 1) snprintf(out3[2], 128, "次目標:連鎖連結まであと対子");
    else snprintf(out3[2], 128, "次目標:完成形維持");
}
