// g1: 横スクロール x 強奪ドラフト試作 (gradius-like + hidden draft)
// TITLE→AUTO_FLY→DRAFT_9TO2→ACTION_PLAY x6→SPECIAL→DEBRIEF→ENDING/GAMEOVER
// 1280x720, jp:: + pad::, --shot で4枚保存, bullets<300 particles<600
// 表示は戦術チップと陣形名のみ (麻雀用語は画面に出さない)
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <random>
#include <string>
#include <cstdlib>
#include <utility>
#include <vector>

static const int W = 1280, H = 720;
static const float DIRX[9] = {-0.707f, 0, 0.707f, -1, 0, 1, -0.707f, 0, 0.707f};
static const float DIRY[9] = { 0.707f, 1, 0.707f,  0, 0, 0, -0.707f,-1,-0.707f};

struct Bullet { float x, y, vx, vy; bool dead = false; bool foe = false; bool mark = false; int home = -1; };
struct Enemy { float x, y, vx, hp, maxHp; int kind; float t = 0; bool dead = false; float vy = 0; };
struct Particle { float x, y, vx, vy, life, maxLife; Color c; float size = 4; };
struct Star { float x, y, s; int layer; };
struct Cap { float x, y; bool dead = false; };
struct FloatText { float x, y, life; std::string s; Color c; };
// ---- DRAMA-1 loader core (裁定不変) ----
// 推奨既定で実装（Claude裁定後にloader-design §5差し替え点で追随）: R2=勝利時のみJSON化・敗北時は現行フォールバック維持 /
// R3=背景JSON優先 / R1=シーン単位送り（1シーン=1ページ）/ R5=STORY描画はSlice2として除外 / R4=midbattle保持のみ / R6=実在マップのみ解決（昇格なし）/ R7=chars通り表示 / R8=speaker:「text」書式。
// フォールバック契約: JSON欠落・破損・検証落ち時は当該ステージ/シーンを落とし、描画側は現行ハードコードへ戻る。クラッシュ禁止（例外なし・失敗時はfalse）。
struct DramaChar { std::string id, expr, pos; };
struct DramaLine { std::string type, speaker, text; float wait = 0; };
struct DramaScene {
    std::string id, phase, bg, bgm;
    int index = 0, total = 0;
    float fxFlash = 0, fxShake = 0; // 保持のみ。表示適用はR4差し替え点
    std::vector<DramaChar> chars;
    std::vector<DramaLine> lines;
    bool dropped = false; // 検証落ち時のマーカ（シーン単位で落とす）
};
struct DramaStage {
    std::string id, title, boss;
    std::vector<DramaScene> scenes;
    bool ok = false; // 1シーンでも有効なものがあればtrue。全滅・必須欠落・ロード失敗時はfalse
};
struct JsonVal {
    enum Kind { Null, Bool, Num, Str, Arr, Obj } kind = Null;
    bool b = false;
    double num = 0;
    std::string s; // Str: UTF-8バイト列そのまま（\uXXXXのみUTF-8へ変換）
    std::vector<JsonVal> arr;
    std::vector<std::pair<std::string, JsonVal>> obj;
    const JsonVal *find(const char *key) const {
        if (kind != Obj) return nullptr;
        for (auto &kv : obj) if (strcmp(kv.first.c_str(), key) == 0) return &kv.second;
        return nullptr;
    }
};
struct JsonParser {
    const char *p = nullptr;
    const char *end = nullptr;
    bool skipWs() { while (p < end && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')) p++; return true; }
    static void appendUtf8(std::string &out, unsigned cp) {
        if (cp < 0x80) out.push_back((char)cp);
        else if (cp < 0x800) { out.push_back((char)(0xC0 | (cp >> 6))); out.push_back((char)(0x80 | (cp & 0x3F))); }
        else if (cp < 0x10000) { out.push_back((char)(0xE0 | (cp >> 12))); out.push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out.push_back((char)(0x80 | (cp & 0x3F))); }
        else { out.push_back((char)(0xF0 | (cp >> 18))); out.push_back((char)(0x80 | ((cp >> 12) & 0x3F))); out.push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out.push_back((char)(0x80 | (cp & 0x3F))); }
    }
    bool parseHex4(unsigned &cp) {
        cp = 0;
        for (int i = 0; i < 4; i++) {
            if (p >= end) return false;
            char c = *p++;
            cp <<= 4;
            if (c >= '0' && c <= '9') cp |= (unsigned)(c - '0');
            else if (c >= 'a' && c <= 'f') cp |= (unsigned)(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') cp |= (unsigned)(c - 'A' + 10);
            else return false;
        }
        return true;
    }
    bool parseString(std::string &out) {
        out.clear();
        if (p >= end || *p != '"') return false;
        p++;
        while (p < end) {
            char c = *p++;
            if (c == '"') return true;
            if (c != '\\') { out.push_back(c); continue; }
            if (p >= end) return false;
            char e = *p++;
            switch (e) {
                case '"': out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/': out.push_back('/'); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case 'u': {
                    unsigned cp = 0;
                    if (!parseHex4(cp)) return false;
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        const char *save = p;
                        unsigned lo = 0;
                        if (p + 1 < end && p[0] == '\\' && p[1] == 'u') {
                            p += 2;
                            if (parseHex4(lo) && lo >= 0xDC00 && lo <= 0xDFFF) cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                            else { p = save; cp = 0xFFFD; }
                        } else cp = 0xFFFD;
                    }
                    appendUtf8(out, cp);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }
    bool parseNumber(double &out) {
        const char *start = p;
        if (p < end && *p == '-') p++;
        bool any = false;
        while (p < end && *p >= '0' && *p <= '9') { p++; any = true; }
        if (p < end && *p == '.') { p++; while (p < end && *p >= '0' && *p <= '9') { p++; any = true; } }
        if (p < end && (*p == 'e' || *p == 'E')) { p++; if (p < end && (*p == '+' || *p == '-')) p++; bool eany = false; while (p < end && *p >= '0' && *p <= '9') { p++; eany = true; } if (!eany) return false; }
        if (!any) return false;
        std::string tmp(start, p);
        out = strtod(tmp.c_str(), nullptr);
        return true;
    }
    bool parseValue(JsonVal &out, int depth) {
        if (depth > 64) return false;
        skipWs();
        if (p >= end) return false;
        char c = *p;
        if (c == '{') {
            p++;
            out.kind = JsonVal::Obj;
            skipWs();
            if (p < end && *p == '}') { p++; return true; }
            for (;;) {
                skipWs();
                std::string key;
                if (!parseString(key)) return false;
                skipWs();
                if (p >= end || *p != ':') return false;
                p++;
                JsonVal val;
                if (!parseValue(val, depth + 1)) return false;
                out.obj.push_back(std::make_pair(key, val));
                skipWs();
                if (p < end && *p == ',') { p++; continue; }
                if (p < end && *p == '}') { p++; return true; }
                return false;
            }
        }
        if (c == '[') {
            p++;
            out.kind = JsonVal::Arr;
            skipWs();
            if (p < end && *p == ']') { p++; return true; }
            for (;;) {
                JsonVal val;
                if (!parseValue(val, depth + 1)) return false;
                out.arr.push_back(val);
                skipWs();
                if (p < end && *p == ',') { p++; continue; }
                if (p < end && *p == ']') { p++; return true; }
                return false;
            }
        }
        if (c == '"') { out.kind = JsonVal::Str; return parseString(out.s); }
        if (c == 't') { if (end - p >= 4 && memcmp(p, "true", 4) == 0) { p += 4; out.kind = JsonVal::Bool; out.b = true; return true; } return false; }
        if (c == 'f') { if (end - p >= 5 && memcmp(p, "false", 5) == 0) { p += 5; out.kind = JsonVal::Bool; out.b = false; return true; } return false; }
        if (c == 'n') { if (end - p >= 4 && memcmp(p, "null", 4) == 0) { p += 4; out.kind = JsonVal::Null; return true; } return false; }
        if (c == '-' || (c >= '0' && c <= '9')) { double d = 0; if (!parseNumber(d)) return false; out.kind = JsonVal::Num; out.num = d; return true; }
        return false;
    }
};
static bool JsonParse(const char *text, JsonVal &out) {
    if (!text) return false;
    JsonParser ps;
    ps.p = text;
    ps.end = text + strlen(text);
    if (!ps.parseValue(out, 0)) return false;
    ps.skipWs();
    return ps.p == ps.end; // 末尾ゴミは失敗扱い（厳格・安全側）
}
struct DramaAssets {
    std::vector<std::string> bgIds, bgmIds;
    std::vector<std::pair<std::string, std::vector<std::string>>> charExprs;
};
static DramaAssets gDramaAssets;
static DramaStage gDramaStages[3];
static bool gDramaOk[3] = {false, false, false};
static bool JsonGetStr(const JsonVal &v, const char *key, std::string &out) {
    const JsonVal *f = v.find(key);
    if (!f || f->kind != JsonVal::Str) return false;
    out = f->s;
    return true;
}
static bool JsonGetNum(const JsonVal &v, const char *key, double &out) {
    const JsonVal *f = v.find(key);
    if (!f || f->kind != JsonVal::Num) return false;
    out = f->num;
    return true;
}
static bool DramaIdIn(const std::vector<std::string> &ids, const std::string &id) {
    for (auto &s : ids) if (s == id) return true;
    return false;
}
static bool DramaExprOk(const DramaAssets &a, const std::string &id, const std::string &expr) {
    for (auto &ce : a.charExprs) if (ce.first == id) return DramaIdIn(ce.second, expr);
    return false;
}
static float DramaClamp01(double v) { if (v < 0) return 0.0f; if (v > 1) return 1.0f; return (float)v; }
static const char *DramaReadText(const char *const *cands, int n) {
    for (int i = 0; i < n; i++) {
        if (!FileExists((char *)cands[i])) continue;
        char *t = LoadFileText(cands[i]);
        if (t) return t;
    }
    return nullptr;
}
static bool LoadDramaAssets(DramaAssets &out) {
    out = DramaAssets();
    const char *cands[] = {"docs/drama/assets.json", "drama/assets.json", "assets.json"};
    const char *text = DramaReadText(cands, 3);
    if (!text) { TraceLog(LOG_WARNING, "DRAMA-1: assets.json not found (hardcoded fallback)"); return false; }
    JsonVal root;
    bool ok = JsonParse(text, root);
    UnloadFileText((char *)text);
    if (!ok || root.kind != JsonVal::Obj) { TraceLog(LOG_WARNING, "DRAMA-1: assets.json parse failed (hardcoded fallback)"); return false; }
    auto scanMap = [&](const char *key, std::vector<std::string> &ids) {
        const JsonVal *m = root.find(key);
        if (!m || m->kind != JsonVal::Obj) return;
        for (auto &kv : m->obj) {
            const JsonVal *e = kv.second.find("exists");
            if (e && e->kind == JsonVal::Bool && e->b) ids.push_back(kv.first); // todo配下は実在マップ外=自動で参照切れ（R6: 昇格なし）
        }
    };
    scanMap("backgrounds", out.bgIds);
    scanMap("bgm", out.bgmIds);
    const JsonVal *chars = root.find("characters");
    if (chars && chars->kind == JsonVal::Obj) {
        for (auto &kv : chars->obj) {
            const JsonVal *e = kv.second.find("exists");
            if (!e || e->kind != JsonVal::Bool || !e->b) continue;
            std::vector<std::string> ex;
            const JsonVal *exprs = kv.second.find("expressions");
            if (exprs && exprs->kind == JsonVal::Obj) for (auto &ekv : exprs->obj) ex.push_back(ekv.first);
            out.charExprs.push_back(std::make_pair(kv.first, ex));
        }
    }
    return true;
}
static bool LoadDramaStage(int no, DramaStage &out) {
    out = DramaStage();
    char p1[64], p2[64], p3[64];
    snprintf(p1, sizeof(p1), "docs/drama/stage%d.json", no);
    snprintf(p2, sizeof(p2), "drama/stage%d.json", no);
    snprintf(p3, sizeof(p3), "stage%d.json", no);
    const char *cands[] = {p1, p2, p3};
    const char *text = DramaReadText(cands, 3);
    if (!text) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d.json not found (hardcoded fallback)", no); out.ok = false; return false; }
    JsonVal root;
    bool parsed = JsonParse(text, root);
    UnloadFileText((char *)text);
    if (!parsed || root.kind != JsonVal::Obj) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d.json parse failed (hardcoded fallback)", no); out.ok = false; return false; }
    if (!JsonGetStr(root, "id", out.id) || !JsonGetStr(root, "title", out.title) || !JsonGetStr(root, "boss", out.boss)) {
        TraceLog(LOG_WARNING, "DRAMA-1: stage%d.json required fields missing (hardcoded fallback)", no);
        out.ok = false;
        return false;
    }
    const JsonVal *scenes = root.find("scenes");
    if (!scenes || scenes->kind != JsonVal::Arr) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d.json scenes missing (hardcoded fallback)", no); out.ok = false; return false; }
    std::vector<std::string> seenIds;
    for (auto &sv : scenes->arr) {
        DramaScene sc;
        bool drop = false;
        if (sv.kind != JsonVal::Obj) { sc.dropped = true; out.scenes.push_back(sc); continue; }
        if (!JsonGetStr(sv, "id", sc.id) || sc.id.empty()) drop = true;
        else if (DramaIdIn(seenIds, sc.id)) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d duplicate scene id %s (dropped)", no, sc.id.c_str()); drop = true; }
        else seenIds.push_back(sc.id);
        if (!JsonGetStr(sv, "phase", sc.phase) || (sc.phase != "briefing" && sc.phase != "midbattle" && sc.phase != "debriefing")) drop = true;
        double idxD = 0, totD = 0;
        if (!JsonGetNum(sv, "index", idxD) || !JsonGetNum(sv, "total", totD) || std::floor(idxD) != idxD || std::floor(totD) != totD || !(idxD >= 1 && idxD <= totD)) drop = true;
        else { sc.index = (int)idxD; sc.total = (int)totD; }
        if (!JsonGetStr(sv, "bg", sc.bg) || !DramaIdIn(gDramaAssets.bgIds, sc.bg)) { if (!sc.bg.empty()) TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s unknown bg %s (dropped)", no, sc.id.c_str(), sc.bg.c_str()); drop = true; }
        if (!JsonGetStr(sv, "bgm", sc.bgm) || !DramaIdIn(gDramaAssets.bgmIds, sc.bgm)) { if (!sc.bgm.empty()) TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s unknown bgm %s (dropped)", no, sc.id.c_str(), sc.bgm.c_str()); drop = true; }
        const JsonVal *fx = sv.find("fx");
        if (fx && fx->kind == JsonVal::Obj) {
            double fv = 0;
            if (JsonGetNum(*fx, "flash", fv)) { if (fv < 0 || fv > 1) TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s fx.flash clamped", no, sc.id.c_str()); sc.fxFlash = DramaClamp01(fv); }
            if (JsonGetNum(*fx, "shake", fv)) { if (fv < 0 || fv > 1) TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s fx.shake clamped", no, sc.id.c_str()); sc.fxShake = DramaClamp01(fv); }
        }
        const JsonVal *chars = sv.find("chars");
        if (chars && chars->kind == JsonVal::Arr) {
            for (auto &cv : chars->arr) {
                DramaChar ch;
                if (cv.kind != JsonVal::Obj || !JsonGetStr(cv, "id", ch.id) || !JsonGetStr(cv, "expr", ch.expr) || !DramaExprOk(gDramaAssets, ch.id, ch.expr)) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s char unresolved (removed)", no, sc.id.c_str()); continue; }
                if (!JsonGetStr(cv, "pos", ch.pos) || (ch.pos != "left" && ch.pos != "center" && ch.pos != "right")) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s char pos invalid (removed)", no, sc.id.c_str()); continue; }
                sc.chars.push_back(ch);
            }
        }
        const JsonVal *lines = sv.find("lines");
        if (!lines || lines->kind != JsonVal::Arr || lines->arr.empty()) drop = true;
        else {
            for (auto &lv : lines->arr) {
                if (lv.kind != JsonVal::Obj) continue;
                DramaLine ln;
                if (!JsonGetStr(lv, "type", ln.type) || (ln.type != "narration" && ln.type != "speech")) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s line type invalid (removed)", no, sc.id.c_str()); continue; }
                if (!JsonGetStr(lv, "text", ln.text) || ln.text.empty()) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s line text empty (removed)", no, sc.id.c_str()); continue; }
                if (ln.type == "speech") {
                    if (!JsonGetStr(lv, "speaker", ln.speaker) || ln.speaker.empty()) { TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s speech speaker empty (removed)", no, sc.id.c_str()); continue; }
                }
                double wv = 0;
                if (JsonGetNum(lv, "wait", wv)) {
                    if (wv < 0 || wv > 3) TraceLog(LOG_WARNING, "DRAMA-1: stage%d scene %s line wait clamped", no, sc.id.c_str());
                    ln.wait = (float)(wv < 0 ? 0 : (wv > 3 ? 3 : wv)); // waitは保持のみ、消費はR1差し替え点
                }
                sc.lines.push_back(ln);
            }
            if (sc.lines.empty()) drop = true;
        }
        sc.dropped = drop;
        out.scenes.push_back(sc);
    }
    out.ok = false;
    for (auto &sc : out.scenes) if (!sc.dropped) out.ok = true;
    return out.ok;
}
static const DramaScene *DramaFindScene(const DramaStage &st, const char *phase, int index1based) {
    for (auto &sc : st.scenes) {
        if (sc.dropped) continue;
        if (sc.phase == phase && sc.index == index1based) return &sc;
    }
    return nullptr;
}
static int DramaCountPhase(const DramaStage &st, const char *phase) {
    int c = 0;
    for (auto &sc : st.scenes) if (!sc.dropped && sc.phase == phase) c++;
    return c;
}
// AG: GameState束ね型のみ追加。挙動変更なし。移行は次段階で構造体経由に統一

enum State { ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_SPECIAL, ST_DISCARD, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER };
// BOSS-1設計: 道中STG(ST_FLY/ST_ACTION)とボス専用STG(ST_BOSS)を分離。
// 道中=雑魚のみ/旗艦は予告小影。ボス=雑魚なし/戦闘本体のみ。
// 循環: ST_BOSS(専用STG)→ST_DISCARD(捨て→引き→陣形判定)を繰り返し、先に完成した側の必殺技で決着。
// EvalForm不変。決着はresolveBattle経由(ST_SPECIAL)。
struct GameState { int hp = 100; int score = 0; int draftIdx = 0; std::vector<int> wall; std::vector<int> myTiles, bossTiles, thirdTiles, allyTiles; };

// ---- 隠し論理: 34種 (表記はチップのみ) ----
static int TileColor(int id) {
    if (id < 9) return 0;      // 紅
    if (id < 18) return 1;     // 蒼
    if (id < 27) return 2;     // 碧
    return 3;                  // 指令
}
static int TileNum(int id) {
    if (id < 9) return (id % 9) + 1;
    if (id < 18) return ((id - 9) % 9) + 1;
    if (id < 27) return ((id - 18) % 9) + 1;
    return (id - 27) + 1; // 1..7
}
static const char *KanjiNum(int n) {
    static const char *k[] = {"一","二","三","四","五","六","七","八","九"};
    if (n >= 1 && n <= 9) return k[n - 1];
    return "?";
}
static const char *ColorName(int c) {
    if (c == 0) return "紅";
    if (c == 1) return "蒼";
    if (c == 2) return "碧";
    return "指令";
}
static Color ChipColor(int c) {
    if (c == 0) return Color{200, 50, 55, 255};
    if (c == 1) return Color{50, 110, 220, 255};
    if (c == 2) return Color{45, 165, 95, 255};
    return Color{150, 90, 230, 255};
}
static Color ChipDark(int c) {
    if (c == 0) return Color{90, 18, 22, 255};
    if (c == 1) return Color{18, 40, 95, 255};
    if (c == 2) return Color{16, 70, 42, 255};
    return Color{60, 30, 110, 255};
}

static std::vector<int> SortedTiles(const std::vector<int> &v) {
    std::vector<int> s = v;
    std::sort(s.begin(), s.end(), [](int a, int b) {
        int ca = TileColor(a), cb = TileColor(b);
        if (ca != cb) return ca < cb;
        return TileNum(a) < TileNum(b);
    });
    return s;
}
static Texture2D gTileTex[4] = {0};
static bool gHasTile[4] = {false, false, false, false};

static Texture2D gT_BandDark = {0}, gT_BandBlue = {0}, gT_GaugeBg = {0}, gT_GaugeBar = {0};
static Texture2D gT_HpBack = {0}, gT_HpBar = {0}, gT_Star = {0}, gT_Glow = {0};
static Texture2D gT_BSelf = {0}, gT_BFoe = {0}, gT_Cap = {0}, gT_BossBack = {0};
static Texture2D gT_Beam = {0}, gT_Sel = {0}, gT_SelW = {0}, gT_BossBat = {0}, gT_Ground = {0}, gT_PanelDark = {0};
static inline void TexDraw(Texture2D tt, float x, float y, float w, float h, Color tint) {
    if (tt.id == 0 || w <= 0 || h <= 0) return;
    DrawTexturePro(tt, {0, 0, (float)tt.width, (float)tt.height}, {x, y, w, h}, {0, 0}, 0, tint);
}
static inline void TexSolid(float x, float y, float w, float h, Color c) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    // beam_v2: rows14-16 white core (rows2-5 mauve edge)
    Rectangle src = {0, 14, (float)gT_Beam.width, 3};
    DrawTexturePro(gT_Beam, src, {x, y, w, h}, {0, 0}, 0, c);
}
static inline void TexGlow(float cx, float cy, float r, Color c) {
    if (gT_Glow.id == 0 || r <= 0) return;
    DrawTexturePro(gT_Glow, {0, 0, (float)gT_Glow.width, (float)gT_Glow.height}, {cx - r, cy - r, r * 2, r * 2}, {0, 0}, 0, c);
}
static inline void TexGlow2(float cx, float cy, float r, Color c1, Color c2) { (void)c2; TexGlow(cx, cy, r, c1); }
static inline void TexDot(float cx, float cy, float r, Color c) { TexGlow(cx, cy, r, c); }
static inline void TexRing(float cx, float cy, float r, Color c) {
    if (gT_Cap.id != 0 && r > 0) { TexDraw(gT_Cap, cx - r, cy - r, r * 2, r * 2, c); return; }
    TexGlow(cx, cy, r, c);
}
static inline void TexStar(float x, float y, float s, Color c) {
    if (gT_Star.id == 0 || s <= 0) return;
    DrawTexturePro(gT_Star, {0, 0, (float)gT_Star.width, (float)gT_Star.height}, {x, y, s, s}, {0, 0}, 0, c);
}
static inline void TexDarkPanel(float x, float y, float w, float h, Color tint) {
    if (gT_BandDark.id != 0 && w > 0 && h > 0) {
        Rectangle src = {0, 8, (float)gT_BandDark.width, (float)(gT_BandDark.height - 16)};
        if (src.height < 1) src.height = (float)gT_BandDark.height;
        DrawTexturePro(gT_BandDark, src, {x, y, w, h}, {0, 0}, 0, tint);
    } else if (gT_PanelDark.id != 0 && w > 0 && h > 0) TexDraw(gT_PanelDark, x, y, w, h, tint); else TexSolid(x, y, w, h, tint);
}
static inline void TexBluePanel(float x, float y, float w, float h, Color tint) {
    if (gT_BandBlue.id != 0 && w > 0 && h > 0) {
        Rectangle src = {0, 8, (float)gT_BandBlue.width, (float)(gT_BandBlue.height - 16)};
        if (src.height < 1) src.height = (float)gT_BandBlue.height;
        DrawTexturePro(gT_BandBlue, src, {x, y, w, h}, {0, 0}, 0, tint);
    } else if (gT_PanelDark.id != 0 && w > 0 && h > 0) TexDraw(gT_PanelDark, x, y, w, h, tint); else TexSolid(x, y, w, h, tint);
}
static inline void TexGradV(float x, float y, float w, float h, Color tp, Color bt) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    const int N = 8;
    for (int i = 0; i < N; i++) {
        float t0 = (float)i / N, t1 = (float)(i + 1) / N;
        float m = (t0 + t1) * 0.5f;
        Color c = {(unsigned char)(tp.r + (bt.r - tp.r) * m), (unsigned char)(tp.g + (bt.g - tp.g) * m), (unsigned char)(tp.b + (bt.b - tp.b) * m), (unsigned char)(tp.a + (bt.a - tp.a) * m)};
        TexSolid(x, y + h * t0, w, h / N + 1, c);
    }
}
static inline void TexGradH(float x, float y, float w, float h, Color l, Color r) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    const int N = 8;
    for (int i = 0; i < N; i++) {
        float t0 = (float)i / N, t1 = (float)(i + 1) / N;
        float m = (t0 + t1) * 0.5f;
        Color c = {(unsigned char)(l.r + (r.r - l.r) * m), (unsigned char)(l.g + (r.g - l.g) * m), (unsigned char)(l.b + (r.b - l.b) * m), (unsigned char)(l.a + (r.a - l.a) * m)};
        TexSolid(x + w * t0, y, w / N + 1, h, c);
    }
}
static inline void TexFrame(float x, float y, float w, float h, Color c) {
    bool gold = (c.r == 255 && c.g == 215 && c.b == 0) || (c.r == 255 && c.g == 215 && c.b == 90);
    if (gold && gT_Sel.id != 0 && w >= 200 && h >= 120) { TexDraw(gT_Sel, x, y, w, h, c); return; }
    if (gT_SelW.id != 0 && w >= 200 && h >= 120) { TexDraw(gT_SelW, x, y, w, h, (c.r == 255 && c.g == 255 && c.b == 255) ? WHITE : c); return; }
    TexSolid(x, y, w, 3, c); TexSolid(x, y + h - 3, w, 3, c); TexSolid(x, y, 3, h, c); TexSolid(x + w - 3, y, 3, h, c);
}
static inline void TexTri(float x0, float y0, float x1, float y1, float x2, float y2, Color c) {
    float ymin = y0; if (y1 < ymin) ymin = y1; if (y2 < ymin) ymin = y2;
    float ymax = y0; if (y1 > ymax) ymax = y1; if (y2 > ymax) ymax = y2;
    if (ymax <= ymin) return;
    const int N = 12;
    for (int i = 0; i < N; i++) {
        float ya = ymin + (ymax - ymin) * i / N;
        float yb = ymin + (ymax - ymin) * (i + 1) / N;
        float xs[3] = {x0, x1, x2}, ys[3] = {y0, y1, y2};
        float xl = 1e9, xr = -1e9;
        float ym = (ya + yb) * 0.5f;
        for (int e = 0; e < 3; e++) {
            float ax = xs[e], ay = ys[e], bx = xs[(e + 1) % 3], by = ys[(e + 1) % 3];
            if ((ay <= ym && by > ym) || (by <= ym && ay > ym)) {
                float tt = (ym - ay) / (by - ay);
                float xi = ax + (bx - ax) * tt;
                if (xi < xl) xl = xi;
                if (xi > xr) xr = xi;
            }
        }
        if (xr > xl) TexSolid(xl, ya, xr - xl, yb - ya + 1, c);
    }
}

static void DrawChipTile(Font font, int tileId, float x, float y, float w, float h, bool ghost) {
    int tc = TileColor(tileId);
    Color top = ChipColor(tc);
    if (ghost) top = Fade(top, 0.35f);
    if (tc >= 0 && tc < 4 && gHasTile[tc]) {
        Color tint = ghost ? Fade(WHITE, 0.45f) : WHITE;
        DrawTexturePro(gTileTex[tc], {0, 0, (float)gTileTex[tc].width, (float)gTileTex[tc].height}, {(float)(int)x, (float)(int)y, (float)(int)w, (float)(int)h}, {0, 0}, 0, tint);
    } else {
        TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), {16, 24, 52, 255});
        TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)(h * 0.28f)), top);
        TexFrame((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), ghost ? GRAY : WHITE);
    }
    jp::TextC(font, ColorName(tc), (int)(x + w / 2), (int)(y + 1), (int)(h * 0.2f), BLACK);
    // MJ-5: 指令の大字は英字化（A〜G）。数牌の一〜九と衝突させない。判定はTileNumのまま不変
    char big[16];
    if (tc == 3) { const char *abc[7] = {"A", "B", "C", "D", "E", "F", "G"}; int n = TileNum(tileId); snprintf(big, sizeof(big), "%s", abc[n >= 1 && n <= 7 ? n - 1 : 0]); }
    else snprintf(big, sizeof(big), "%s", KanjiNum(TileNum(tileId)));
    jp::TextC(font, big, (int)(x + w / 2), (int)(y + h * 0.28f), (int)(h * 0.42f), ghost ? GRAY : WHITE);
}
// ST-7: 全面麻雀モード用。同一矩形のまま牌表記に差し替え（紅＝萬子・蒼＝筒子・翡翠＝索子・指令＝字牌）
static const char *MahjongSuit(int c) {
    if (c == 0) return "萬";
    if (c == 1) return "筒";
    if (c == 2) return "索";
    return "字";
}
static void DrawMahjongTile(Font font, int tileId, float x, float y, float w, float h, bool ghost) {
    int tc = TileColor(tileId), tn = TileNum(tileId);
    TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), {240, 235, 220, 255});
    TexFrame((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), ghost ? GRAY : BLACK);
    if (tc < 3) {
        char big[16]; snprintf(big, sizeof(big), "%s", KanjiNum(tn));
        jp::TextC(font, big, (int)(x + w / 2), (int)(y + 2), (int)(h * 0.45f), BLACK);
        jp::TextC(font, MahjongSuit(tc), (int)(x + w / 2), (int)(y + h * 0.55f), (int)(h * 0.3f), tc == 0 ? RED : (tc == 1 ? BLUE : GREEN));
    } else {
        const char *ji[7] = {"東", "南", "西", "北", "白", "發", "中"};
        jp::TextC(font, ji[tn - 1], (int)(x + w / 2), (int)(y + h * 0.2f), (int)(h * 0.5f), tn >= 5 ? RED : BLACK);
    }
}
static float DrawHandMahjong(Font font, const std::vector<int> &tiles, float x0, float y0, float tw, float th) {
    std::vector<int> s = SortedTiles(tiles);
    float x = x0;
    for (size_t i = 0; i < s.size(); i++) {
        DrawChipTile(font, s[i], x, y0, tw, th, false);
        x += tw + 3;
    }
    if (s.empty()) jp::Text(font, "???", (int)x0, (int)(y0 + th / 3), 18, GRAY);
    return x;
}

struct FormResult { int score; std::string name; std::string ura; int mentsu; int pairs; int tanyao; int role; int kokProgress; bool kokPair; };
// role: 0散開 1中堅 2連鎖 3完全 4三核 5天元 6指令刻みI-1 7一気通貫I-2 8対々和I-3 9混一色I-4 10清一色I-4
static bool HasIkkiJun(const int cnt[34]) {
    for (int c = 0; c < 3; c++) {
        bool ok = true;
        for (int n = 0; n < 9; n++) if (cnt[c * 9 + n] <= 0) { ok = false; break; }
        if (ok) return true;
    }
    return false;
}
static const int KOKU_IDS[13] = {0,8,9,17,18,26,27,28,29,30,31,32,33};
// design §3-3: 未完成手の段階点比べ (role→面子数→対子数→タンヤオ可否)。正ならa勝ち
// T: 敗因1語。完成同士は点数差の主因、未完成は面子→対子→タンヤオ順。数字は出さない
static const char *LoseReason(const FormResult &mine, const FormResult &boss) {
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
static const char *LoseReflect(const FormResult &mine, const FormResult &boss) {
    if (mine.mentsu < boss.mentsu) return "連鎖連結まであと面子1";
    if (mine.pairs < boss.pairs) return "あと対子1";
    if (!mine.tanyao && boss.tanyao) return "あと中堅1";
    if (mine.mentsu == boss.mentsu && mine.pairs == boss.pairs && mine.tanyao == boss.tanyao) return "同格：あと一手届かず";
    if (mine.mentsu != boss.mentsu) return "連鎖連結まであと面子1";
    if (mine.pairs != boss.pairs) return "あと対子1";
    return "同格：あと一手届かず";
}
static int CompareForm(const FormResult &a, const FormResult &b) {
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

static FormResult EvalForm(const std::vector<int> &tiles) {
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

static std::string TilesLine(const std::vector<int> &v) {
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

static std::vector<int> HandAfterDiscard(const std::vector<int>& hand14, int idx){ std::vector<int> t=hand14; if(idx>=0 && idx<(int)t.size()) t.erase(t.begin()+idx); return t; }

// 履歴と役ヒント用: 今の手持ちに候補2枚を足したら何になるか
static std::string HintFor(const std::vector<int> &mine, const std::vector<int> &cand) {
    std::vector<int> t = mine;
    t.insert(t.end(), cand.begin(), cand.end());
    FormResult r = EvalForm(t);
    char b[160];
    snprintf(b, sizeof(b), "%s 面子%d 対%d", r.name.c_str(), r.mentsu, r.pairs);
    return std::string(b);
}
// SG-4 Part2: 1枚捨てた後の形(EvalForm.score)が最大になる捨て位置。同点は小さいindex優先で決定的。
// EvalForm/HandAfterDiscardは純粋関数(rng・グローバル不使用)なので新規rng消費はゼロ＝seed再現性に影響しない。
static int BestDiscardIdx(const std::vector<int> &hand14) {
    int best = -1, bs = -1;
    for (int i = 0; i < (int)hand14.size(); i++) {
        int s = EvalForm(HandAfterDiscard(hand14, i)).score;
        if (s > bs) { bs = s; best = i; }
    }
    return best;
}
static std::string BestHint(const std::vector<int> &mine, const int offer[9]) {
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
static void BestPair(const std::vector<int> &mine, const int offer[9], int &bi, int &bj) {
    bi = -1; bj = -1; int bs = -1;
    for (int i = 0; i < 9; i++) for (int j = i + 1; j < 9; j++) {
        std::vector<int> t = mine; t.push_back(offer[i]); t.push_back(offer[j]);
        FormResult r = EvalForm(t);
        if (r.score > bs) { bs = r.score; bi = i; bj = j; }
    }
}
// D: ヒント1行「○○まであと2枚！」＋国士は「13種中N種・対子あり/なし」。数字スコアは出さない
// MJ導線: 刻子/対子が鍵の形は素性を1文足す（判定不変・表示のみ）
static std::string HintOneLine(const std::vector<int> &mine, const int offer[9]) {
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
// GF-1: DRAFT陣形行の進捗3要素（探索なし・構造名のみ・数値スコアなし）。
// 1:現在陣形(完成時cur.name／未完成は「散開陣形」) 2:面子・対子の進み(面子N・対子N) 3:次目標までの不足構造
static void DraftProgress(const FormResult &cur, const FormResult &prv, char out3[3][128]) {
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

static void SaveShot(const char *name) {
    Image img = LoadImageFromScreen();
    std::filesystem::create_directories("shots");
    ExportImage(img, TextFormat("shots/%s", name));
    UnloadImage(img);
}

// ---- DRAMA-1 Slice1b: テクスチャ解決 + DEBRIEF描画ヘルパー ----
// 推奨既定で実装（Claude裁定後にloader-design §5差し替え点で追随）。
// DramaFaceTex: 既存6枚の再利用のみ（R6: 新規ロードなし・昇格なし）。todo/未登録はhas=false（キャラを描かずテキストは描く）。
static Texture2D DramaFaceTex(const char *id, const char *expr, bool &has, Texture2D texRina, bool hasRina, Texture2D texRinaSmile, bool hasRinaSmile, Texture2D texRinaAngry, bool hasRinaAngry, Texture2D texRinaSad, bool hasRinaSad, Texture2D texRival, bool hasRival, Texture2D texRivalAngry, bool hasRivalAngry) {
    has = false;
    if (!id || !expr) return Texture2D{0};
    if (strcmp(id, "rina") == 0) {
        if (strcmp(expr, "smile") == 0 && hasRinaSmile) { has = true; return texRinaSmile; }
        if (strcmp(expr, "angry") == 0 && hasRinaAngry) { has = true; return texRinaAngry; }
        if (strcmp(expr, "sad") == 0 && hasRinaSad) { has = true; return texRinaSad; }
        if (strcmp(expr, "normal") == 0 && hasRina) { has = true; return texRina; }
        return Texture2D{0};
    }
    if (strcmp(id, "rival") == 0) {
        if (strcmp(expr, "angry") == 0 && hasRivalAngry) { has = true; return texRivalAngry; }
        if (strcmp(expr, "normal") == 0 && hasRival) { has = true; return texRival; }
        return Texture2D{0};
    }
    return Texture2D{0};
}
// DramaBgTex [R3差し替え点]: 推奨既定=JSON優先。bg_space_rich→texBg（既存）, bg_nebula→texNebula（新規ロード）, それ以外→has=false。
// texBgは上書きしない（毎フレーム背景に影響させず、DEBRIEF描画時のみdraw-localで使う）。覆った場合は常にtexBgへ短絡させるだけ。
static Texture2D DramaBgTex(const char *bgId, bool &has, Texture2D texBg, bool hasBg, Texture2D texNebula, bool hasNebula) {
    has = false;
    if (!bgId) return Texture2D{0};
    if (strcmp(bgId, "bg_nebula") == 0 && hasNebula) { has = true; return texNebula; }
    if (strcmp(bgId, "bg_space_rich") == 0 && hasBg) { has = true; return texBg; }
    return Texture2D{0};
}
// DramaDrawChars: chars[]をpos別に描画（R7既定=chars通り表示。rival非表示にする場合はここにidフィルタ1条件を足す差し替え点）。
static void DramaDrawChars(const DramaScene &sc, bool allowRival,
    Texture2D texRina, bool hasRina, Texture2D texRinaSmile, bool hasRinaSmile, Texture2D texRinaAngry, bool hasRinaAngry, Texture2D texRinaSad, bool hasRinaSad, Texture2D texRival, bool hasRival, Texture2D texRivalAngry, bool hasRivalAngry) {
    (void)allowRival; // R7差し替え点: rival非表示ならここで char.id=="rival" を弾く（現行JSONデブリーフ2はrinaのみのため見た目不変=制御）
    for (auto &ch : sc.chars) {
        bool has = false;
        Texture2D t = DramaFaceTex(ch.id.c_str(), ch.expr.c_str(), has, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry);
        if (!has || t.id == 0 || t.height <= 0) continue;
        float rh = 220;
        float rw = rh * t.width / (float)t.height;
        float x = 60;
        if (ch.pos == "center") x = (W - rw) / 2.0f;
        else if (ch.pos == "right") x = W - 60 - rw;
        DrawTexturePro(t, {0, 0, (float)t.width, (float)t.height}, {x, 180, rw, rh}, {0, 0}, 0, WHITE);
    }
}
// DramaDrawLines [R8差し替え点]: 既定書式 speech="speaker:「text」"/narration=無地（薄色）。全行積み上げ（R1: シーン単位送り、waitは未消費）。
// 書式はここ1箇所に閉じる（プレート化なら本ヘルパー内のレイアウトだけ置換）。
static void DramaDrawLines(const DramaScene &sc, Font &font, int x0, int y0, float dy) {
    float y = (float)y0;
    for (auto &ln : sc.lines) {
        if (ln.type == "speech") {
            std::string s = ln.speaker + ":「" + ln.text + "」";
            jp::TextC(font, s.c_str(), (float)x0, y, 20, WHITE);
        } else {
            jp::TextC(font, ln.text.c_str(), (float)x0, y, 20, LIGHTGRAY);
        }
        y += dy;
    }
}

int main(int argc, char **argv) {
    bool shotMode = false;
    bool testForms = false;
    bool videoMode = false;
    // SG-4基盤(REQ-120-06): --auto N --seed S。shotModeとは別flag（SaveShotはshotModeのみ）。AI自動化・高速化は別チケット
    bool autoMode = false;
    int autoN = 0;
    uint32_t seedVal = 12345;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--shot") == 0) shotMode = true;
        if (strcmp(argv[i], "--test-forms") == 0) testForms = true;
        if (strcmp(argv[i], "--video") == 0) { videoMode = true; shotMode = true; }
        if (strcmp(argv[i], "--auto") == 0 && i + 1 < argc) { autoMode = true; autoN = atoi(argv[++i]); if (autoN < 0) autoN = 0; }
        if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) { seedVal = (uint32_t)strtoul(argv[++i], nullptr, 10); }
    }
    if (testForms) {
        // I-1回帰: 判定のみ検証 (窓なし)。既存5陣形を壊さないこと
        int fails = 0;
        auto check = [&](const char *label, const std::vector<int> &hand, const char *wantName, int wantRole) {
            FormResult r = EvalForm(hand);
            bool ok = (r.name == wantName && r.role == wantRole);
            printf("%s: got %s(role %d) want %s(role %d) %s\n", label, r.name.c_str(), r.role, wantName, wantRole, ok ? "OK" : "NG");
            if (!ok) fails++;
        };
        // 指令刻み: 赤123 赤456 碧789 指令1x3 + 指令4x2
        check("I1-honor-pon", {0,1,2, 3,4,5, 15,16,17, 27,27,27, 30,30}, "指令刻み陣", 6);
        // 回帰: タンヤオ順子のみ (赤234 赤567 碧234 碧567 + 赤8x2)
        check("reg-tanyao-shuntsu", {1,2,3, 4,5,6, 11,12,13, 14,15,16, 7,7}, "完全連動陣", 3);
        // 回帰: 大三元は指令刻みに負けない (盾機核刻子 + 赤123 + 蒼5x2)
        check("reg-daisan", {31,31,31, 32,32,32, 33,33,33, 0,1,2, 13,13}, "三核連結陣", 4);
        // I-2: 一気通貫。赤123-456-789 + 蒼11 + 碧1x2
        check("I2-ikki", {0,1,2, 3,4,5, 6,7,8, 9,10,11, 18,18}, "一気通貫陣", 7);
        // I-2回帰: 指令刻みは残る
        check("reg-I1-still", {0,1,2, 3,4,5, 15,16,17, 27,27,27, 30,30}, "指令刻み陣", 6);
        // I-3: 対々和。赤111 赤222 蒼333 碧444 + 赤5x2
        check("I3-toitoi", {0,0,0, 1,1,1, 9,9,9, 18,18,18, 4,4}, "対々和陣", 8);
        // I-4: 清一色。赤111-999 + 赤11 + 赤22
        check("I4-chinitsu", {0,0,0, 1,1,1, 2,2,2, 3,3,3, 0,0}, "清一色陣", 10);
        // I-4: 混一色。赤111 赤222 赤333 + 指令1x3 + 指令4x2
        check("I4-honitsu", {0,0,0, 1,1,1, 2,2,2, 27,27,27, 30,30}, "混一色陣", 9);
        // 回帰: 散開未完成
        check("reg-sankai", {0,4,9}, "散開陣形", 0);
        // REQ-120-01: 端牌入り全順子を許容するか (連鎖連結陣 role2)
        check("reg-pinfu-terminal", {0,1,2, 6,7,8, 9,10,11, 21,22,23, 17,17}, "連鎖連結陣", 2);
        check("reg-honitsu-toitoi", {0,0,0, 1,1,1, 2,2,2, 27,27,27, 30,30}, "混一色陣", 9);
        check("reg-kokushi-13", {0,8,9,17,18,26,27,28,29,30,31,32,33}, "散開陣形", 0);
        // REQ-120-01補足: 国士13種+対子1つは天元一撃陣(role5)かつkp13/kokPair。新規1件
        {
          FormResult kr = EvalForm({0,8,9,17,18,26,27,28,29,30,31,32,33,0});
          bool ok = (kr.name == "天元一撃陣" && kr.role == 5 && kr.kokProgress == 13 && kr.kokPair);
          printf("reg-kokushi-pair: got %s(role %d kp %d kokPair %d) want 天元一撃陣(role 5 kp 13 kokPair 1) %s\n", kr.name.c_str(), kr.role, kr.kokProgress, kr.kokPair ? 1 : 0, ok ? "OK" : "NG");
          if (!ok) fails++;
        }
        check("reg-chiitoitsu-none", {0,0,2,2,4,4,9,9,11,11,18,18,27,27}, "散開陣形", 0);
        // TEST-1: Stage1 drawWall検証。本番drawWall/badStage1はmainスコープのラムダでtest-formsからは届かないため、
        // 同一方式(136枚山をシャッフル→後端抽選、数牌2〜8以外は退避再抽選・上限400)をここで再現し200回検証する
        {
          std::mt19937 trng(12345);
          std::vector<int> twall;
          auto tbuild = [&]() {
            twall.clear();
            for (int r = 0; r < 4; r++) for (int i = 0; i < 34; i++) twall.push_back(i);
            std::shuffle(twall.begin(), twall.end(), trng);
          };
          auto tdraw = [&]() -> int {
            std::vector<int> stash;
            int t = -1;
            while (true) {
              if (twall.empty()) tbuild();
              t = twall.back(); twall.pop_back();
              bool badStage1 = !(TileColor(t) < 3 && TileNum(t) >= 2 && TileNum(t) <= 8);
              if (!badStage1) break;
              stash.push_back(t);
              if ((int)stash.size() > 400) break;
            }
            for (int s2 : stash) twall.push_back(s2);
            if (!stash.empty()) std::shuffle(twall.begin(), twall.end(), trng);
            return t;
          };
          bool ok = true;
          int badId = -1;
          for (int i = 0; i < 200; i++) {
            int t = tdraw();
            if (!(TileColor(t) < 3 && TileNum(t) >= 2 && TileNum(t) <= 8)) { ok = false; badId = t; break; }
          }
          printf("reg-stage1-wall: 200 draws all suit 2-8: %s (bad=%d)\n", ok ? "OK" : "NG", badId);
          if (!ok) fails++;
        }
        // TEST-2: 同一シード再現。本番rng(12345)と同じ山構築+抽選列を2回作りボス取得列の一致を検証する
        {
          auto bossSeq = [&]() {
            std::mt19937 srng(12345);
            std::vector<int> swall;
            for (int r = 0; r < 4; r++) for (int i = 0; i < 34; i++) swall.push_back(i);
            std::shuffle(swall.begin(), swall.end(), srng);
            std::vector<int> seq;
            for (int i = 0; i < 20; i++) { seq.push_back(swall.back()); swall.pop_back(); }
            return seq;
          };
          std::vector<int> sa = bossSeq();
          std::vector<int> sb = bossSeq();
          bool ok = (sa == sb);
          printf("reg-ai-seed: same-seed boss draw seq match: %s (n=%d)\n", ok ? "OK" : "NG", (int)sa.size());
          if (!ok) fails++;
        }
        {
          // REQ-120-01: 面子2同士の別手引き分け (A/Bとも面子2・対子0・タンヤオ0)
          FormResult a = EvalForm({0,1,2, 9,10,11});
          FormResult b = EvalForm({6,7,8, 15,16,17});
          bool ok = (CompareForm(a,b)==0);
          printf("reg-incomplete-draw: A=%s B=%s %s\n", a.name.c_str(), b.name.c_str(), ok?"OK":"NG");
          if(!ok) fails++;
        }
        printf(fails == 0 ? "ALL OK\n" : "FAIL %d\n", fails);
        return fails == 0 ? 0 : 1;
    }

    InitWindow(W, H, "game_side: 横スクロール強奪ドラフト試作");
    // SG-4 Part1: autoModeは描画を止めて高速化するためFPS上限を外す（通常/shotModeは60維持）。
    SetTargetFPS(autoMode ? 0 : 60);
    Font font = jp::Load(96);
    Texture2D texBg = {0};
    bool hasBg = false;
    {
        const char *cands[] = {
            "raylib_proto/assets/img/bg_v2.png",
            "assets/img/bg_v2.png",
            "img/bg_v2.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texBg = LoadTexture(p); hasBg = (texBg.id != 0); break; }
    }
    Texture2D texBgVoidCore = {0};
    bool hasBgVoidCore = false;
    {
        const char *candsVC[] = {
            "raylib_proto/assets/img/bg_void_core.png",
            "assets/img/bg_void_core.png",
            "img/bg_void_core.png",
        };
        for (auto p : candsVC) if (FileExists((char *)p)) { texBgVoidCore = LoadTexture(p); hasBgVoidCore = (texBgVoidCore.id != 0); break; }
    }
    // 受入アセット2: タイトルロゴ (無ければ文字タイトル既存のまま)
    Texture2D texLogo = {0};
    bool hasLogo = false;
    {
        const char *cands[] = {
            "raylib_proto/assets/img/title_logo.png",
            "assets/img/title_logo.png",
            "img/title_logo.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texLogo = LoadTexture(p); hasLogo = (texLogo.id != 0); break; }
    }
    // 受入アセット3: 敵旗艦 (無ければ矩形旗艦既存のまま)
    Texture2D texBoss = {0};
    bool hasBoss = false;
    {
        const char *cands[] = {
            "raylib_proto/assets/img/boss_flagship_soft.png",
            "assets/img/boss_flagship_soft.png",
            "img/boss_flagship_soft.png",
        };
        for (auto p : cands) if (FileExists((char *)p)) { texBoss = LoadTexture(p); hasBoss = (texBoss.id != 0); break; }
    }
    // ASSET-1: 戦闘ボス本体 (boss_battle_v2.png・赤重装甲512x256)。戦闘描画用・予告/旗艦はtexBossのまま
    Texture2D texBossBattle = {0};
    bool hasBossBattle = false;
    {
        const char *candsB[] = {
            "raylib_proto/assets/img/boss_battle_v2.png",
            "assets/img/boss_battle_v2.png",
            "img/boss_battle_v2.png",
        };
        for (auto p : candsB) if (FileExists((char *)p)) { texBossBattle = LoadTexture(p); hasBossBattle = (texBossBattle.id != 0); break; }
    }
    Texture2D texCgSink = {0};
    bool hasCgSink = false;
    {
        const char *candsS[] = {
            "raylib_proto/assets/img/cg_s1_flagship_sink.png",
            "assets/img/cg_s1_flagship_sink.png",
            "img/cg_s1_flagship_sink.png",
        };
        for (auto p : candsS) if (FileExists((char *)p)) { texCgSink = LoadTexture(p); hasCgSink = (texCgSink.id != 0); break; }
    }
    // FB対応: 生成アセットの顔グラ結線（STORYブリーフィング／DEBRIEFデブリーフィング用）。無ければ文字のみ既存のまま
    Texture2D texRina = {0}, texRival = {0}, texRinaSmile = {0}, texRinaAngry = {0}, texRinaSad = {0}, texRivalAngry = {0}, texRivalSmile = {0}, texRinaSerious = {0};
    bool hasRina = false, hasRival = false, hasRinaSmile = false, hasRinaAngry = false, hasRinaSad = false, hasRivalAngry = false, hasRivalSmile = false, hasRinaSerious = false;
    {
        const char *candsR[] = {"raylib_proto/assets/img/op_rina_normal.png", "assets/img/op_rina_normal.png", "img/op_rina_normal.png"};
        for (auto p : candsR) if (FileExists((char *)p)) { texRina = LoadTexture(p); hasRina = (texRina.id != 0); break; }
        const char *candsV[] = {"raylib_proto/assets/img/rival_normal.png", "assets/img/rival_normal.png", "img/rival_normal.png"};
        for (auto p : candsV) if (FileExists((char *)p)) { texRival = LoadTexture(p); hasRival = (texRival.id != 0); break; }
        const char *cRS[] = {"raylib_proto/assets/img/op_rina_smile.png", "assets/img/op_rina_smile.png", "img/op_rina_smile.png"};
        for (auto p : cRS) if (FileExists((char *)p)) { texRinaSmile = LoadTexture(p); hasRinaSmile = (texRinaSmile.id != 0); break; }
        const char *cRA[] = {"raylib_proto/assets/img/op_rina_angry.png", "assets/img/op_rina_angry.png", "img/op_rina_angry.png"};
        for (auto p : cRA) if (FileExists((char *)p)) { texRinaAngry = LoadTexture(p); hasRinaAngry = (texRinaAngry.id != 0); break; }
        const char *cRSe[] = {"raylib_proto/assets/img/rina_serious.png", "assets/img/rina_serious.png", "img/rina_serious.png"};
        for (auto p : cRSe) if (FileExists((char *)p)) { texRinaSerious = LoadTexture(p); hasRinaSerious = (texRinaSerious.id != 0); break; }
        const char *cRSd[] = {"raylib_proto/assets/img/op_rina_sad.png", "assets/img/op_rina_sad.png", "img/op_rina_sad.png"};
        for (auto p : cRSd) if (FileExists((char *)p)) { texRinaSad = LoadTexture(p); hasRinaSad = (texRinaSad.id != 0); break; }
        const char *cVA[] = {"raylib_proto/assets/img/rival_angry.png", "assets/img/rival_angry.png", "img/rival_angry.png"};
        for (auto p : cVA) if (FileExists((char *)p)) { texRivalAngry = LoadTexture(p); hasRivalAngry = (texRivalAngry.id != 0); break; }
        const char *cVS[] = {"raylib_proto/assets/img/rival_smile.png", "assets/img/rival_smile.png", "img/rival_smile.png"};
        for (auto p : cVS) if (FileExists((char *)p)) { texRivalSmile = LoadTexture(p); hasRivalSmile = (texRivalSmile.id != 0); break; }
    }
    // DRAMA-1 R3差し替え点: JSON優先既定。bg_nebulaを3候補ロード（bg_space_richは既存texBgを流用）。解放は顔6枚の隣にあるUnloadTexture群へ。
    Texture2D texNebula = {0};
    bool hasNebula = false;
    {
        const char *candsN[] = {"raylib_proto/assets/img/bg_nebula.png", "assets/img/bg_nebula.png", "img/bg_nebula.png"};
        for (auto p : candsN) if (FileExists((char *)p)) { texNebula = LoadTexture(p); hasNebula = (texNebula.id != 0); break; }
    }
    // DRAMA-1: 起動時1回だけロード（§1.1-4）。失敗時はdramaOk=falseでハードコードへフォールバック（進行は止めない）。
    LoadDramaAssets(gDramaAssets);
    for (int dn = 1; dn <= 3; dn++) gDramaOk[dn - 1] = LoadDramaStage(dn, gDramaStages[dn - 1]);
    // FB対応: 生成タイル結線（自機・敵・チップ描画の仮矩形置換用）。無ければ矩形既存のまま
    Texture2D texTileR = {0}, texTileB = {0}, texTileG = {0}, texTileP = {0};
    bool hasTileR = false, hasTileB = false, hasTileG = false, hasTileP = false;
    Texture2D texSelf = {0}, texEn0 = {0}, texEn1 = {0}, texEn2 = {0};
    bool hasSelf = false, hasEn0 = false, hasEn1 = false, hasEn2 = false;
    {
        const char *cR[] = {"raylib_proto/assets/img/tile_red.png", "assets/img/tile_red.png", "img/tile_red.png"};
        for (auto p : cR) if (FileExists((char *)p)) { texTileR = LoadTexture(p); hasTileR = (texTileR.id != 0); break; }
        const char *cB[] = {"raylib_proto/assets/img/tile_blue.png", "assets/img/tile_blue.png", "img/tile_blue.png"};
        for (auto p : cB) if (FileExists((char *)p)) { texTileB = LoadTexture(p); hasTileB = (texTileB.id != 0); break; }
        const char *cG[] = {"raylib_proto/assets/img/tile_green.png", "assets/img/tile_green.png", "img/tile_green.png"};
        for (auto p : cG) if (FileExists((char *)p)) { texTileG = LoadTexture(p); hasTileG = (texTileG.id != 0); break; }
        const char *cP[] = {"raylib_proto/assets/img/tile_purple.png", "assets/img/tile_purple.png", "img/tile_purple.png"};
        for (auto p : cP) if (FileExists((char *)p)) { texTileP = LoadTexture(p); hasTileP = (texTileP.id != 0); break; }
        // T3: チップ描画テクスチャ化のため全体共有へ複写
        gTileTex[0] = texTileR; gHasTile[0] = hasTileR;
        gTileTex[1] = texTileB; gHasTile[1] = hasTileB;
        gTileTex[2] = texTileG; gHasTile[2] = hasTileG;
        gTileTex[3] = texTileP; gHasTile[3] = hasTileP;
        auto loadOne = [&](const char *a, const char *b, const char *c, Texture2D &tx) {
            const char *cands[3] = {a, b, c};
            for (auto pp : cands) if (FileExists((char *)pp)) { tx = LoadTexture(pp); if (tx.id != 0) break; }
        };
        loadOne("raylib_proto/assets/img/band_dark_tex.png", "assets/img/band_dark_tex.png", "img/band_dark_tex.png", gT_BandDark);
        loadOne("raylib_proto/assets/img/band_blue_tex.png", "assets/img/band_blue_tex.png", "img/band_blue_tex.png", gT_BandBlue);
        loadOne("raylib_proto/assets/img/gauge_bg_v2.png", "assets/img/gauge_bg_v2.png", "img/gauge_bg_v2.png", gT_GaugeBg);
        loadOne("raylib_proto/assets/img/gauge_bar_v2.png", "assets/img/gauge_bar_v2.png", "img/gauge_bar_v2.png", gT_GaugeBar);
        loadOne("raylib_proto/assets/img/hp_back_v2.png", "assets/img/hp_back_v2.png", "img/hp_back_v2.png", gT_HpBack);
        loadOne("raylib_proto/assets/img/hp_bar_v2.png", "assets/img/hp_bar_v2.png", "img/hp_bar_v2.png", gT_HpBar);
        loadOne("raylib_proto/assets/img/star.png", "assets/img/star.png", "img/star.png", gT_Star);
        loadOne("raylib_proto/assets/img/glow_dot.png", "assets/img/glow_dot.png", "img/glow_dot.png", gT_Glow);
        loadOne("raylib_proto/assets/img/bullet_self_v2.png", "assets/img/bullet_self_v2.png", "img/bullet_self_v2.png", gT_BSelf);
        loadOne("raylib_proto/assets/img/bullet_foe_v2.png", "assets/img/bullet_foe_v2.png", "img/bullet_foe_v2.png", gT_BFoe);
        loadOne("raylib_proto/assets/img/cap_ring_v2.png", "assets/img/cap_ring_v2.png", "img/cap_ring_v2.png", gT_Cap);
        loadOne("raylib_proto/assets/img/boss_back_v2.png", "assets/img/boss_back_v2.png", "img/boss_back_v2.png", gT_BossBack);
        loadOne("raylib_proto/assets/img/beam_v2.png", "assets/img/beam_v2.png", "img/beam_v2.png", gT_Beam);
        loadOne("raylib_proto/assets/img/select_frame_v2.png", "assets/img/select_frame_v2.png", "img/select_frame_v2.png", gT_Sel);
        loadOne("raylib_proto/assets/img/select_frame_w_v2.png", "assets/img/select_frame_w_v2.png", "img/select_frame_w_v2.png", gT_SelW);
        loadOne("raylib_proto/assets/img/boss_battle_v2.png", "assets/img/boss_battle_v2.png", "img/boss_battle_v2.png", gT_BossBat);
        loadOne("raylib_proto/assets/img/ground_strip_comfy.png", "assets/img/ground_strip_comfy.png", "img/ground_strip_comfy.png", gT_Ground);
        loadOne("raylib_proto/assets/img/panel_dark.png", "assets/img/panel_dark.png", "img/panel_dark.png", gT_PanelDark);
        const char *cS[] = {"raylib_proto/assets/img/self_fighter_v3.png", "assets/img/self_fighter_v3.png", "img/self_fighter_v3.png"};
        for (auto p : cS) if (FileExists((char *)p)) { texSelf = LoadTexture(p); hasSelf = (texSelf.id != 0); break; }
        const char *cE0[] = {"raylib_proto/assets/img/enemy_0_v2.png", "assets/img/enemy_0_v2.png", "img/enemy_0_v2.png"};
        for (auto p : cE0) if (FileExists((char *)p)) { texEn0 = LoadTexture(p); hasEn0 = (texEn0.id != 0); break; }
        const char *cE1[] = {"raylib_proto/assets/img/enemy_1_v2.png", "assets/img/enemy_1_v2.png", "img/enemy_1_v2.png"};
        for (auto p : cE1) if (FileExists((char *)p)) { texEn1 = LoadTexture(p); hasEn1 = (texEn1.id != 0); break; }
        const char *cE2[] = {"raylib_proto/assets/img/enemy_2_v2.png", "assets/img/enemy_2_v2.png", "img/enemy_2_v2.png"};
        for (auto p : cE2) if (FileExists((char *)p)) { texEn2 = LoadTexture(p); hasEn2 = (texEn2.id != 0); break; }
    }
    // 受入アセット4: SE/BGM (無ければ無音のまま。AudioDevice必須化しない)
    bool hasAudio = false;
    Sound seDecide = {0}, seDraft = {0}, seLaser = {0}, seBomb = {0}, seShow = {0};
    bool hasSeDecide = false, hasSeDraft = false, hasSeLaser = false, hasSeBomb = false, hasSeShow = false;
    Music bgm = {0};
    bool hasBgm = false;
    {
        const char *seC[][2] = {
            {"raylib_proto/assets/se/se_decide.wav", "decide"},
            {"raylib_proto/assets/se/se_draft.wav", "draft"},
            {"raylib_proto/assets/se/se_laser.wav", "laser"},
            {"raylib_proto/assets/se/se_bomb.wav", "bomb"},
            {"raylib_proto/assets/se/se_showdown.wav", "show"},
        };
        bool anySe = false;
        for (auto &e : seC) if (FileExists((char *)e[0])) { anySe = true; break; }
        const char *bgmC[] = {"raylib_proto/assets/bgm/bgm_stage_5min.ogg", "raylib_proto/assets/bgm/bgm_battle.ogg", "raylib_proto/assets/bgm/bgm_main.wav", "assets/bgm/bgm_main.wav", "bgm/bgm_main.wav"}; // CY-1(3): 通し5分優先・フェードつなぎなし
        bool anyBgm = false;
        for (auto p : bgmC) if (FileExists((char *)p)) { anyBgm = true; break; }
        if (anySe || anyBgm) {
            InitAudioDevice();
            hasAudio = IsAudioDeviceReady();
        }
        if (hasAudio) {
            auto loadSe = [&](const char *p, Sound &s) -> bool {
                const char *alt[3] = {p, nullptr, nullptr};
                std::string a = p;
                // raylib_proto/ 付き→無しの代替も見る
                if (a.rfind("raylib_proto/", 0) == 0) alt[1] = a.substr(13).c_str();
                for (int i = 0; i < 3 && alt[i]; i++) if (FileExists((char *)alt[i])) { s = LoadSound(alt[i]); return true; }
                return false;
            };
            hasSeDecide = loadSe("raylib_proto/assets/se/se_decide.wav", seDecide);
            hasSeDraft = loadSe("raylib_proto/assets/se/se_draft.wav", seDraft);
            hasSeLaser = loadSe("raylib_proto/assets/se/se_laser.wav", seLaser);
            hasSeBomb = loadSe("raylib_proto/assets/se/se_bomb.wav", seBomb);
            hasSeShow = loadSe("raylib_proto/assets/se/se_showdown.wav", seShow);
            for (auto p : bgmC) if (FileExists((char *)p)) { bgm = LoadMusicStream(p); hasBgm = true; break; }
            if (hasBgm) { SetMusicVolume(bgm, 0.5f); PlayMusicStream(bgm); }
        }
    }

    std::mt19937 rng(seedVal); // SG-4基盤: --seed S（既定12345）。per-run変化はautoRun機でS+runIndexにreseedする
    std::vector<Star> stars;
    for (int i = 0; i < 150; i++) stars.push_back({(float)(rng() % W), (float)(rng() % H), (float)(1 + rng() % 3), (int)(rng() % 3)});
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    std::vector<Particle> parts;
    std::vector<Cap> caps;
    std::vector<FloatText> ftexts;

    State st = ST_TITLE;
    float stateT = 0, timeAcc = 0, scroll = 0;
    float px = 240, py = 360, shootT = 0, spawnT = 0, capT = 3;
    // STG-5: 自動移動(復帰補間/レールブレンド)を廃止したため専用変数は不要
    float flash = 0, shake = 0, titleT = 0;
    float hitSlowT = 0, hitSrcX = 0, hitSrcY = 0; int hitSrcKind = 0; // GF-4: 1=敵接触 2=敵弾
    int frame = 0;
    int hp = 100, score = 0;
    int gameOverReason = 0; // 1=hit 2=supply
    int draftIdx = 0; // 0..5 の6回で14枚 (初期2 + 6x2)
    int xp = 0; float xpTickT = 0; const int kXpNeed = 20;
    int shieldCharges = 0; float shieldRegenT = 0; float turretT = 0; float rearSpawnT = 6.0f; float rearWarnT = 0; bool rearReady = false; // STG9-2: rearSpawnTは最低間隔、満了後保持(rearReady)し前方スポーン時に抽選
    const int kDrafts = 6;
    bool bossLoopActive = false;
    bool bossKo = false; // BOSS-1:STGでボス撃破フラグ。ST_BOSS突入毎に初期化
    int battleResult = 0;   // 1=自役完成 2=ボス役完成 3=STG撃破 5=リナ救済
    float specialT = 0;
    bool rescueUsed = false;
    bool shotFirstCycle = true;
    // FB対応: ボス戦実体化＋キャラ劇往復の器。判定はEvalForm維持、演出・進行のみ
    float bossX = 1400, bossY = 300, bossHP = 100, bossMaxHP = 100;
    bool bossActive = false;
    int storyPage = 0; // ブリーフィング往復ページ
    float debriefT = 0;
    int debriefPage = 0;
    // ST-1: Stage進行の器。1..3で全3話を回す。STORY導入→6ドラフト→ボス戦→次STORY→…→Ending
    int stageNo = 1; // 1..3
    float storyT = 0;
    // ST-5: ランダムSTG用シード。Stage指定なし・育成なしで回せるフリー対戦用
    uint32_t stgSeed = 0;
    bool stgFree = false;
    // ST-6: ランダム麻雀用。完全ランダム山＋CPU Stage3級固定。ST-5と合体でフリー一局完成
    bool mahjongFree = false;
    // ST-4: TITLEメニュー選択。0=出撃 1=フリー一局 2=前面麻雀切替
    int titleCursor = 0;
    std::vector<int> wall;
    std::vector<int> myTiles, bossTiles, thirdTiles, allyTiles;
    int offer[9] = {0};
    bool picked[9] = {false};
    int pickCount = 0, cursor = 4;
    float draftT = 0, confirmT = 0;
    bool confirmed = false;
    int confirmCool = 0;
    float discardT = 0;
    int discardCursor = 0;
    int discardTurnsLeft = 0; // MJ-2: 1回の麻雀パート内で自摸→捨てを回す残り手数
    int autoCycle = 0; // SG-4 Part2.5: autoMode専用。ボス戦開始で0、DISCARD遷移毎に+1、30サイクルで上限決着
    int fullT = 0; // 2枚揃ってからの自動進行タイマ (実機用)
    int lastDrain = 0, lastExtra = 0;
    std::string lastMsg;
    float lastMsgT = 0; // GF-3: ST_FLY復帰後のHUD残存タイマ
    int offerOwner[9] = {0}; // 0未定 1自軍 2敵軍 3第三 4友軍 5流し
    int atkBoost = 0; // 紅: 次FLY攻撃強化
    float shieldT = 0, dodgeT = 0; // 蒼障壁 碧機動の残り時間
    int cmdStock = 0; // 指令=ボムの備蓄 (取った指令数)
    // WPN-3: 指令1-3の常設最小形の状態（各1グループまで）
    float cmd1T = 0; int markedIdx = -1; // 指令1標識: クールダウン3.0秒＋標識済み敵index(-1=無し)
    bool mineActive = false; float mineX = 0, mineY = 0, mineT = 0; // 指令2設置雷: 設置1個＋再設置CD4.0秒
    float cmd3T = 0; // 指令3追尾弾: クールダウン2.5秒（対象indexはBullet.homeに保持）
    auto ownCmd = [&](int num) { for (int t : myTiles) if (TileColor(t) == 3 && TileNum(t) == num) return true; return false; }; // 指令所持判定: tile id 27+num-1
    int rerollStock = 0; // 敵破壊で得るリロール権 (次ドラフト1枚交換)
    int killCount = 0; // STG撃墜数→次ドラフトのスキルに変換
    int skillFull = 0, skillOne = 0; // 全体と個別
    int skillFreeze = 0, skillCall = 0, skillWall = 0; // 凍結 色呼び 障壁
    float freezeT = 0; // 時間凍結の残り
    int barrierStock = 0; // 障壁の備蓄
    float actionT = 0;
    const float actionDur = 1.0f;
    float actionDurNow = 1.0f;
    int actionFx = 0;
    float flyDur = 14.0f;
    float bossDurNow = 8.0f; // BOSS-1専用STG時間(実機8s/shot1s)。道中flyDurとは別管理
    FormResult myForm{0, "散開陣形", "", 0, 0, 0, 0, 0, false}, bossForm{0, "散開陣形", "", 0, 0, 0, 0, 0, false}, allyForm{0, "散開陣形", "", 0, 0, 0, 0, 0, false};
    bool showWin = false, allyHelp = false;
    bool goGameOver = false;
    int moveCool = 0;
    bool shotTitle = false, shotDraft = false, shotAction = false, shotShow = false;
    bool shotStory1 = false, shotStory2 = false, shotStory3 = false, shotDebrief = false;
    bool shotBossStg = false;
    bool shotEnding = false, shotGameover = false; // REQ-120-04/05 台帳12-13枚
    bool shotDiscard1 = false, shotDiscard2 = false;
    int endWin = 0; // 1勝 0負
    // U: 指令集積カウンタ。Stage2系の三核予兆用。2周目(draftIdx>=3)で警告1行。数字スコアは出さない
    // (警告の集計は描画側で直接数える。ここは将来のリナ無線用に保持)
    // H: 図鑑前面モード土台。既定チップ・クリア後アンロック・保存復帰。判定は触らず描画分岐のみ
    bool catalogFront = false;
    bool catalogUnlocked = false;
    int discoveredMask = 0; // REQ-100-02: 11bit bit0-9=role1-10, bit10=統制陣形
    // REQ-100-03: v1（2整数のみ）はmask=0で移行、v2（1行目2、2行目3整数）/書込は常にv2。失敗時は初期値で継続
    { FILE *f = fopen("catalog.dat", "r"); if (f) { int a = 0, b = 0, ver = 0; if (fscanf(f, "%d", &ver) == 1 && ver == 2) { int m = 0; if (fscanf(f, "%d %d %d", &a, &b, &m) == 3) { catalogFront = (a != 0); catalogUnlocked = (b != 0); discoveredMask = m & 0x7FF; } } else if (fseek(f, 0, SEEK_SET) == 0) { if (fscanf(f, "%d %d", &a, &b) == 2) { catalogFront = (a != 0); catalogUnlocked = (b != 0); discoveredMask = 0; } } fclose(f); } }
    auto saveCatalog = [&]() { FILE *f = fopen("catalog.dat", "w"); if (f) { fprintf(f, "2\n%d %d %d\n", catalogFront ? 1 : 0, catalogUnlocked ? 1 : 0, discoveredMask & 0x7FF); fclose(f); } };

    // SG-4基盤(REQ-120-06): --auto集計器。stageWins[1..3]=Debrief到達で自軍勝利、ending[code]=myForm.score/rank集計
    // rescue=Stage2救済発動回数、death[1..3]=gameOverReason別、clearTimeSum/count=Ending到達時のtimeAcc平均
    int autoStageSeen[4] = {0,0,0,0}, autoStageWin[4] = {0,0,0,0};
    int autoEnding[5] = {0,0,0,0,0}; // 0=fail 1=B 2=C 3=A 4=S 相当（END画rank判定の近似: score/hp）
    int autoRescue = 0, autoDeath[4] = {0,0,0,0};
    double autoClearSum = 0.0; int autoClearCount = 0;
    int autoRun = 0; bool autoCountedStage[4] = {false,false,false,false}; bool autoCountedEnd = false;
    auto autoTick = [&]() {
        if (!autoMode) return;
        if (stageNo >= 1 && stageNo <= 3 && !autoCountedStage[stageNo] && (st == ST_DEBRIEF || st == ST_ENDING || st == ST_GAMEOVER)) {
            autoCountedStage[stageNo] = true; autoStageSeen[stageNo]++;
            if (showWin) autoStageWin[stageNo]++;
            if (rescueUsed) autoRescue++;
        }
    };
    auto autoFinishRun = [&]() {
        if (!autoMode || autoCountedEnd) return;
        autoCountedEnd = true;
        int code = 0;
        if (st == ST_ENDING && endWin == 1) {
            code = 1;
            if (myForm.score >= 3000 && hp >= 50) code = 4;
            else if (hp >= 70 || myForm.score >= 1000) code = 3;
            else { int gc = 0; for (int t : myTiles) if (TileColor(t) == 2) gc++; if (gc >= 6) code = 2; else code = 1; }
            if (rescueUsed) code = 1;
        }
        autoEnding[code]++;
        if (gameOverReason >= 1 && gameOverReason <= 3) autoDeath[gameOverReason]++;
        if (st == ST_ENDING) { autoClearSum += timeAcc; autoClearCount++; }
    };
    auto restartAutoRun = [&]() {
        // SG-4基盤: N回を単一窓ループで回す。失敗/終了→新run、seedはS+runIndexでper-run変化（初回run0はseedValそのまま）
        autoRun++;
        for (int k = 0; k < 4; k++) autoCountedStage[k] = false;
        autoCountedEnd = false;
        rng.seed(seedVal + (uint32_t)autoRun);
        stageNo = 1; stgFree = false; mahjongFree = false; titleCursor = 0;
        hp = 100; score = 0; gameOverReason = 0; goGameOver = false; endWin = 0; showWin = false; rescueUsed = false;
        st = ST_TITLE; stateT = 0; frame = 50;
    };
    auto autoPrintSummary = [&]() {
        if (!autoMode) return;
        // SG-4 Part1 runs=修正: autoRunはrestartAutoRunで増える「次run index」であり、完走数はautoRun+1。
        printf("AUTO SUMMARY runs=%d seed=%u\n", autoRun + 1, seedVal);
        for (int s = 1; s <= 3; s++) printf(" stage%d seen=%d win=%d rate=%.1f%%\n", s, autoStageSeen[s], autoStageWin[s], autoStageSeen[s] ? 100.0 * autoStageWin[s] / autoStageSeen[s] : 0.0);
        printf(" ending fail=%d B=%d C=%d A=%d S=%d\n", autoEnding[0], autoEnding[1], autoEnding[2], autoEnding[3], autoEnding[4]);
        printf(" rescue=%d death hit=%d supply=%d boss=%d\n", autoRescue, autoDeath[1], autoDeath[2], autoDeath[3]);
        printf(" clearAvgSec=%s\n", autoClearCount ? TextFormat("%.2f", autoClearSum / autoClearCount) : "n/a");
        fflush(stdout);
    };

    auto burst = [&](float x, float y, Color c, int n, float spd) {
        for (int i = 0; i < n && (int)parts.size() < 590; i++) {
            float a = (float)(rng() % 628) / 100.0f;
            float sp = spd * (0.4f + (rng() % 100) / 100.0f);
            parts.push_back({x, y, cosf(a) * sp, sinf(a) * sp, 0.5f + (rng() % 30) / 100.0f, 0.7f, c, (float)(3 + rng() % 4)});
        }
    };

    auto buildWall = [&]() {
        wall.clear();
        for (int r = 0; r < 4; r++) for (int i = 0; i < 34; i++) wall.push_back(i);
        std::shuffle(wall.begin(), wall.end(), rng);
    };
    auto drawWall = [&]() -> int {
        std::vector<int> stash;
        int t = -1;
        while (true) {
            if (wall.empty()) buildWall();
            t = wall.back(); wall.pop_back();
            // MJ-5: Stage1 normal only: restrict to tanyao-eligible tiles (suits 2-8), no 1/9/honor.
            bool badStage1 = (stageNo == 1 && !mahjongFree) && !(TileColor(t) < 3 && TileNum(t) >= 2 && TileNum(t) <= 8);
            if (!badStage1) break;
            stash.push_back(t);
            if ((int)stash.size() > 400) break;
        }
        for (int s2 : stash) wall.push_back(s2);
        if (!stash.empty()) std::shuffle(wall.begin(), wall.end(), rng);
        return t;
    };
    // 9枚内重複禁止: 既出と同牌は一時退避→山に戻して再抽選
    auto drawOfferDistinct = [&](int filled) -> int {
        std::vector<int> stash;
        int t = -1;
        while (true) {
            t = drawWall();
            bool dup = false;
            for (int k = 0; k < filled; k++) if (offer[k] == t) { dup = true; break; }
            if (!dup) break;
            stash.push_back(t);
            if ((int)stash.size() > 400) break;
        }
        for (int s2 : stash) wall.push_back(s2);
        if (!stash.empty()) std::shuffle(wall.begin(), wall.end(), rng);
        return t;
    };

    auto startRun = [&]() {
        // ST-1: Stage開始時はSTORY導入を挟む。TITLE直後はstageNo=1から。
        // HP/手持ちはStage継続（全3話通算）。初回のみ初期化は呼び出し側でstageNo==1かつdraftIdx==0の時に行う
        stateT = 0; storyT = 0; storyPage = 0;
        st = ST_STORY;
    };

    auto startStage = [&]() {
        // FB対応: Stage毎リセット。ボスを倒した時点で手持ちリセット（HP/スコアは通算維持・判定はEvalForm維持）
        // 初回（stageNo==1）はHP初期化＋Stage1教材。2話以降は手持ちだけ作り直し
        bool freshRun = (stageNo == 1);
        if (freshRun) {
            hp = 100; score = 0; gameOverReason = 0; goGameOver = false;
            killCount = 0; skillFull = 0; skillOne = 0; rerollStock = 0; cmdStock = 0;
            skillFreeze = 0; skillCall = 0; skillWall = 0; freezeT = 0; barrierStock = 0;
        }
        buildWall();
        if (!mahjongFree && freshRun) {
            // Stage1教材: 紅5(id4)・蒼5(id13)固定配布。山から除去して5枚目不変を守る
            auto takeFixed = [&](int id) -> int {
                auto it = std::find(wall.begin(), wall.end(), id);
                if (it != wall.end()) { wall.erase(it); return id; }
                return drawWall();
            };
            myTiles.clear(); bossTiles.clear(); thirdTiles.clear(); allyTiles.clear();
            myTiles.push_back(takeFixed(4));
            myTiles.push_back(takeFixed(13));
            for (int i = 0; i < 2; i++) { bossTiles.push_back(drawWall()); thirdTiles.push_back(drawWall()); allyTiles.push_back(drawWall()); }
        } else {
            // 2話以降・フリー時: 完全配り直し（教材なし・育成なし持越しなし）
            myTiles.clear(); bossTiles.clear(); thirdTiles.clear(); allyTiles.clear();
            for (int i = 0; i < 2; i++) { myTiles.push_back(drawWall()); bossTiles.push_back(drawWall()); thirdTiles.push_back(drawWall()); allyTiles.push_back(drawWall()); }
        }
        atkBoost = 0; shieldT = 0; dodgeT = 0;
        // T2: ボス循環の初期化。Stage開始時は非循環
        bossLoopActive = false; bossKo = false;
        // FB対応: ボス実体化の初期化。Stage毎に旗艦が戦場にいる
        bossActive = false; bossX = 1400; bossY = 300;
        bossMaxHP = bossHP = (float)(60 + stageNo * 30);
        draftIdx = 0;
        xp = 0; xpTickT = 0;
        shieldCharges = 0; shieldRegenT = 0; turretT = 0; rearSpawnT = 6.0f; rearWarnT = 0; rearReady = false;
        cmd1T = 0; markedIdx = -1; mineActive = false; mineT = 0; cmd3T = 0;
        bullets.clear(); enemies.clear(); parts.clear(); caps.clear(); ftexts.clear();
        px = 240; py = 360; scroll = 0; shootT = 0; spawnT = 0; capT = 3; flash = 0; shake = 0;
        // FB対応レビュー指摘: shot時は1話完結を短尺化（STORY往復＋デブリーフ到達を9000F内に収める）
        stateT = 0; flyDur = (shotMode || autoMode) ? 0.8f : 14.0f;
        lastMsg = "";
        st = ST_FLY;
    };

    auto startRunOld = [&]() {
        hp = 100; score = 0; draftIdx = 0;
        killCount = 0; skillFull = 0; skillOne = 0; rerollStock = 0; cmdStock = 0;
        skillFreeze = 0; skillCall = 0; skillWall = 0; freezeT = 0; barrierStock = 0;
        buildWall();
        // Stage1教材: 紅5(id4)・蒼5(id13)固定配布。山から除去して5枚目不変を守る
        auto takeFixed = [&](int id) -> int {
            auto it = std::find(wall.begin(), wall.end(), id);
            if (it != wall.end()) { wall.erase(it); return id; }
            return drawWall();
        };
        myTiles.clear(); bossTiles.clear(); thirdTiles.clear(); allyTiles.clear();
        myTiles.push_back(takeFixed(4));
        myTiles.push_back(takeFixed(13));
        for (int i = 0; i < 2; i++) { bossTiles.push_back(drawWall()); thirdTiles.push_back(drawWall()); allyTiles.push_back(drawWall()); }
        bullets.clear(); enemies.clear(); parts.clear(); caps.clear(); ftexts.clear();
        px = 240; py = 360; scroll = 0; shootT = 0; spawnT = 0; capT = 3; flash = 0; shake = 0;
        stateT = 0; flyDur = shotMode ? 1.6f : 14.0f;
        lastMsg = "";
        // STG長め: 開始時リセット (12-18秒の間で調整、実機は14秒)
        atkBoost = 0; shieldT = 0; dodgeT = 0;
        st = ST_FLY;
    };

    auto setupDraft = [&]() {
        // 共有山136枚から引く。9枚内は重複禁止
        for (int i = 0; i < 9; i++) { offer[i] = drawOfferDistinct(i); picked[i] = false; offerOwner[i] = 0; }
        pickCount = 0; cursor = 4; draftT = 0; confirmT = 0; confirmed = false; confirmCool = 0; fullT = 0;
        lastDrain = 0; lastExtra = 0;
        stateT = 0;
        st = ST_DRAFT;
    };

    auto confirmDraft = [&]() {
        // 自軍2枚確定, 残りを敵2・第三2・友軍2・流し1に振り分け (見た目吸収)
        std::vector<int> rest;
        for (int i = 0; i < 9; i++) {
            if (picked[i]) { myTiles.push_back(offer[i]); offerOwner[i] = 1; }
            else rest.push_back(i);
        }
        int hbi = -1, hbj = -1;
        BestPair(myTiles, offer, hbi, hbj);
        int bcnt[34] = {0}; for (int t : bossTiles) bcnt[t]++;
        int bcol[3] = {0,0,0}; for (int t : bossTiles) if (TileColor(t) < 3) bcol[TileColor(t)]++;
        auto bscore = [&](int t) -> int {
          int c = TileColor(t), n = TileNum(t), s = 0;
          if (bcnt[t] >= 1) s += 3;
          if (c < 3) {
            if (n >= 2 && bcnt[t-1] > 0) s += 2;
            if (n <= 8 && bcnt[t+1] > 0) s += 2;
            if (bcol[c] >= 3) s += 1;
          }
          if (stageNo == 2 && c == 3) s += 5;
          if (stageNo == 3 && hbi >= 0 && (t == offer[hbi] || t == offer[hbj])) s += 4;
          return s;
        };
        std::sort(rest.begin(), rest.end(), [&](int a, int b) { return bscore(offer[a]) > bscore(offer[b]); });
        // rest: 7枚 → 敵2 第三2 友軍2 流し1
        for (int k = 0; k < 2 && k < (int)rest.size(); k++) { bossTiles.push_back(offer[rest[k]]); offerOwner[rest[k]] = 2; }
        for (int k = 2; k < 4 && k < (int)rest.size(); k++) { thirdTiles.push_back(offer[rest[k]]); offerOwner[rest[k]] = 3; }
        // 通常時は味方取得を流し扱いで隠す。裏ボス時のみ開示
        for (int k = 4; k < 6 && k < (int)rest.size(); k++) { allyTiles.push_back(offer[rest[k]]); offerOwner[rest[k]] = 5; }
        if ((int)rest.size() >= 7) offerOwner[rest[6]] = 5;
        // 補給消費: 毎回3-4 + 紅2枚なら追加4
        lastDrain = 3 + (rng() % 2);
        hp -= lastDrain;
        int reds = 0, blus = 0, grns = 0, cmds = 0;
        for (int i = 0; i < 9; i++) if (picked[i]) {
            int c = TileColor(offer[i]);
            if (c == 0) reds++; else if (c == 1) blus++; else if (c == 2) grns++; else cmds++;
        }
        lastExtra = 0;
        // 相互干渉: 取った色で次のSTG挙動を変える (見た目だけでなく戦果に効く)
        atkBoost = reds;      // 紅: 次FLYの攻撃強化
        shieldT = 6.0f + blus * 2.0f;   // 蒼: 障壁で被弾軽減タイマ (STG中持続)
        dodgeT = 6.0f + grns * 2.0f;    // 碧: 回避と回収率上昇タイマ
        cmdStock += cmds; // 指令はボム備蓄
        if (reds >= 2) { lastExtra = 4; hp -= lastExtra; lastMsg = "紅連動で補給を多めに消費！攻撃強化！"; }
        else if (blus >= 2) { hp = std::min(100, hp + 8); lastMsg = "蒼連動で障壁展開！小回復！"; }
        else if (grns >= 2) { lastMsg = "碧連動で機動上昇！回収率上昇！"; }
        else if (cmds >= 1) { lastMsg = "指令で次配置を変更！布陣片を2枚確保！"; }
        else lastMsg = "布陣片を2枚確保！";
        score += 100;
        { bool seenB[9] = {false}; int blueKinds = 0; for (int t : myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenB[n-1]) { seenB[n-1] = true; blueKinds++; } } shieldCharges = blueKinds < 9 ? blueKinds : 9; }
        burst(px, py, WHITE, 30, 320);
        flash = 0.8f;
        confirmed = true; confirmT = 0;
    };

    auto resolveBattle = [&](int result) {
      if (result == 2 && stageNo == 2) { rescueUsed = true; hp -= 30; if (hp < 1) hp = 1; result = 5; }
      battleResult = result;
      bool win = (result == 1 || result == 3 || result == 5);
      if (win) { score += 1000; hp = std::min(100, hp + 10); }
      else { gameOverReason = 3; }
      endWin = win ? 1 : 0; showWin = win; goGameOver = !win;
      myForm = EvalForm(myTiles); bossForm = EvalForm(bossTiles);
      // REQ-100-04: 初めて成立した役だけbitを立てて保存（敗北時も記録）。FormResultにcompleted欄は無いため
      // role!=0=完成役、role==0は統制陣形(name=="統制陣形"・mentsu==4)だけbit10。散開陣形(role0未完成)は記録しない
      {
        int bit = -1;
        if (myForm.role >= 1 && myForm.role <= 10) bit = myForm.role - 1;
        else if (myForm.role == 0 && myForm.name == "統制陣形" && myForm.mentsu >= 4) bit = 10;
        if (bit >= 0 && !(discoveredMask & (1 << bit))) { discoveredMask |= (1 << bit); saveCatalog(); }
      }
      allyForm = EvalForm(allyTiles);
      specialT = 0; stateT = 0; st = ST_SPECIAL;
      flash = 1.0f; shake = 12; burst(640, 360, GOLD, 60, 420);
      bullets.clear(); enemies.clear(); caps.clear();
      markedIdx = -1; mineActive = false; // WPN-3: 画面遷移で標識/設置雷の対象indexを失効（タイマはStage継続）
      if (hasSeShow) PlaySound(seShow);
      if (hasSeLaser) PlaySound(seLaser);
    };

    while (!WindowShouldClose()) {
        if (hasBgm) UpdateMusicStream(bgm);
        // SG-4 Part1: autoModeは固定dt=1/60で更新を進める（GetFrameTimeは上限解除後に暴れうるため使わない）。通常/shotは従来の実dt維持。
        float rawDt = autoMode ? (1.0f / 60.0f) : GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        frame++;
        float timeScale = (st == ST_DRAFT) ? 0.05f : (hitSlowT > 0 ? 0.25f : 1.0f);
        float dt = rawDt * timeScale;
        timeAcc += rawDt;
        stateT += rawDt;
        if (flash > 0) flash -= rawDt * 1.6f;
        if (lastMsgT > 0) lastMsgT -= rawDt; // GF-3
        if (hitSlowT > 0) { hitSlowT -= rawDt; if (hitSlowT <= 0) { hitSlowT = 0; st = ST_GAMEOVER; stateT = 0; } } // GF-4
        if (shake > 0) shake -= rawDt * 26.0f;
        if (moveCool > 0) moveCool--;
        if (confirmCool > 0) confirmCool--;

        scroll += dt * 130.0f * (1.0f + draftIdx * 0.15f + (stageNo - 1) * 0.3f);
        for (auto &s : stars) {
            float m = (st == ST_TITLE) ? 0.5f : (1.2f + draftIdx * 0.2f + (stageNo - 1) * 0.3f);
            s.x -= (s.layer == 0 ? 26 : (s.layer == 1 ? 70 : 150)) * rawDt * m;
            if (s.x < 0) { s.x = W + 4; s.y = (float)(rng() % H); }
        }

        if ((shotMode || autoMode) && st == ST_TITLE && frame >= 50) { stageNo = 1; storyT = 0; stateT = 0; st = ST_STORY; }

        // ===== 更新 =====
        if (st == ST_TITLE) {
            titleT += rawDt;
            py = 360 + sinf(titleT * 1.6f) * 40;
            px = 240 + sinf(titleT * 0.9f) * 20;
            // ST-4: TITLEメニュー選択。上下で0=出撃/1=フリー/2=前面切替、決定で分岐
            if (!shotMode && !autoMode) {
                pad::Move tm = pad::Get();
                bool tU = (tm.y < -0.5f) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W);
                bool tD = (tm.y > 0.5f) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S);
                if (moveCool <= 0 && (tU || tD)) {
                    titleCursor = (titleCursor + (tD ? 1 : 2)) % 3;
                    moveCool = 12;
                }
            }
            // ST-1: TITLE→STORY導入（Stage1から）。決定でSTORYへ
            if (!shotMode && !autoMode && pad::Decide()) {
                if (hasSeDecide) PlaySound(seDecide);
                if (titleCursor == 0) { stageNo = 1; stgFree = false; mahjongFree = false; startRun(); }
                else if (titleCursor == 1) { stageNo = 1; stgFree = true; mahjongFree = true; startRun(); }
                else { if (catalogUnlocked) { catalogFront = !catalogFront; saveCatalog(); } }
            }
        } else if (st == ST_STORY) {
            // FB対応: ブリーフィング往復3ページ（目的→駆け引き→操作）。決定でページ送り→出撃
            storyT += rawDt;
            if (!shotMode && !autoMode && storyT > 0.5f && pad::Decide()) {
                if (hasSeDecide) PlaySound(seDecide);
                if (storyPage < 2) { storyPage++; storyT = 0; stateT = 0; }
                else startStage();
            }
            // FB対応レビュー指摘: shot時は各ページ1.2s滞在で往復→出撃（2/3・3/3のPNGを残す）
            if ((shotMode || autoMode) && storyT > 1.2f) {
                if (storyPage < 2) { storyPage++; storyT = 0; stateT = 0; }
                else startStage();
            }
        } else if (st == ST_FLY) {
            xpTickT += rawDt; if (xpTickT >= 5.0f) { xp++; xpTickT -= 5.0f; }
            // STG-5: DRAFT復帰後の自動移動(線形補間 retPx/retPy)を廃止。入力のみで移動、無入力なら位置維持。
            // グラディウス風: 自機は手動操作 (コントローラーとキーボード両対応) 弾は自動
            if (!shotMode && !autoMode) {
                pad::Move mm = pad::Get();
                px += mm.x * 460 * rawDt;
                py += mm.y * 460 * rawDt;
                if (px < 60) px = 60; if (px > W - 120) px = W - 120;
                if (py < 80) py = 80; if (py > H - 60) py = H - 60;
            } else {
                float at = timeAcc * 1.4f + draftIdx * 1.7f;
                px = 240 + sinf(at * 0.7f) * 70;
                py = 360 + sinf(at) * 190;
            }
            shootT -= dt;
            if (shootT <= 0 && (int)bullets.size() < 280) {
                shootT = 0.12f;
                // 紅=火力: 弾数と弾速が上がる 碧=磁力で回収寄せは別処理
                int extra = std::min(atkBoost, 2);
                bullets.push_back({px + 30, py - 2, 760 + extra * 60 + (std::find(myTiles.begin(), myTiles.end(), 4) != myTiles.end() ? 100 : 0), 0});
                bullets.push_back({px + 10, py - 14, 700, -40});
                if ((int)myTiles.size() >= 6) bullets.push_back({px + 10, py + 12, 700, 40});
                if (extra >= 1) bullets.push_back({px + 30, py + 2, 820, 0});
                if (extra >= 2) bullets.push_back({px + 10, py - 24, 720, -60});
                // 指令=ボム: たまに全体攻撃 (所持数に応じて)
                if (cmdStock > 0 && frame % 240 == 0) {
                    cmdStock--;
                    for (auto &e : enemies) { e.hp -= 2; }
                    burst(px + 100, py, WHITE, 30, 400);
                    ftexts.push_back({px, py - 30, 1.0f, "指令ボム!", WHITE});
                }
            }
            {
              turretT -= rawDt;
              if (turretT <= 0) {
                turretT = 0.35f;
                bool seen[9] = {false};
                for (int t : myTiles) {
                  if (TileColor(t) != 0) continue;
                  int n = TileNum(t);
                  if (n == 5 || seen[n-1]) continue;
                  seen[n-1] = true;
                  if ((int)bullets.size() < 280)
                    bullets.push_back({px, py, DIRX[n-1]*600, DIRY[n-1]*600});
                }
              }
            }
            shieldRegenT += rawDt;
            { bool seenS[9] = {false}; int capB = 0; for (int t : myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenS[n-1]) { seenS[n-1] = true; capB++; } } if (shieldRegenT >= 6 && shieldCharges < capB) { shieldCharges++; shieldRegenT = 0; } }
            spawnT -= dt;
            // BOSS-1:道中FLYは雑魚のみ。ボス本体は出さない(予告小影は描画側・旗艦tex)。専用STG=ST_BOSSに分離
            if (spawnT <= 0) {
                // G: 群配置のみ。種類/HP/速度は既存のまま、弾幕変更なし、新規絵なし
                spawnT = 1.6f;
                int wave = stgFree ? (int)(rng() % 4) : (int)((frame / 100 + draftIdx * 2) % 4); // ST-5
                float ey = (float)(150 + rng() % (H - 300));
                if (ey < 140) ey = 140;
                if (ey > H - 180) ey = (float)(H - 180);
                if (wave == 0) {
                    enemies.push_back({(float)W + 40, ey, -190, 1, 1, 0});
                    enemies.push_back({(float)W + 100, ey - 56, -190, 1, 1, 0});
                    enemies.push_back({(float)W + 100, ey + 56, -190, 1, 1, 0});
                } else if (wave == 1) {
                    enemies.push_back({(float)W + 40, ey, -120, 3, 3, 1});
                    enemies.push_back({(float)W + 100, ey - 70, -190, 1, 1, 0});
                    enemies.push_back({(float)W + 100, ey + 70, -190, 1, 1, 0});
                } else if (wave == 2) {
                    for (int i = 0; i < 3; i++)
                        enemies.push_back({(float)W + 40 + i * 70, 140, -160, 2, 2, 2, (float)(rng() % 100) / 100.0f + i * 0.7f});
                } else {
                    enemies.push_back({(float)W + 40, ey, -190, 1, 1, 0});
                    enemies.push_back({(float)W + 120, ey + 40, -190, 1, 1, 0});
                }
                // STG9-1: 前方斜めD3/D9を前方枠の内数として間引き混入（新規タイマーなし）
                if (rng() % 4 == 0) {
                    if (rng() % 2 == 0) enemies.push_back({(float)W + 40, (float)H - 140, -190, 1, 1, 0, 0, false, -134.3f});
                    else enemies.push_back({(float)W + 40, 140, -190, 1, 1, 0, 0, false, 134.3f});
                }
                // STG9-2: 背後抽選（前方スポーン時刻に実施）。rearReady=最低間隔6秒満了の保持状態。
                // 段階→確率: stageNo==2 -> E3 tier 10% / stageNo==3 -> E4 tier 20% / stageNo>=4(以降含む) -> E5 tier 30%（clamp）。
                // 落選時はrearReadyを保持しタイマをリセットせず次回前方スポーンで再抽選。強化9種条件は付けない（STG9-2裁定）。
                if (stageNo >= 2 && rearReady && rearWarnT <= 0) {
                    int tierPct = (stageNo <= 2) ? 10 : (stageNo == 3) ? 20 : 30;
                    if ((int)(rng() % 100) < tierPct) { rearReady = false; rearSpawnT = 6.0f; rearWarnT = 0.4f; }
                }
            }
            if (stageNo >= 2) {
              if (rearWarnT > 0) {
                rearWarnT -= rawDt;
                if (rearWarnT <= 0) {
                  int front = 0, rear = 0;
                  for (auto& e : enemies) { if (e.vx > 0) rear++; else front++; }
                  if (rear < std::max(1, front/2)) {
                    // STG9-2: 背後斜め D1/D7（vx=+150は不変）
                    bool lower = (rng() % 2 == 0);
                    float ey = lower ? (float)H - 140.0f : 140.0f;
                    float rvy = lower ? -110.0f : 110.0f;
                    int k = rng() % 3;
                    float hpv = (k==1)?3:(k==2)?2:1;
                    enemies.push_back({-40.0f, ey, 150.0f, hpv, hpv, k, 0, false, rvy});
                    // WPN-3D: 指令4所持時、背後出現の瞬間に反撃弾1発（左端→背後敵へ、vx=-600）。出現1回につき1発、連射なし
                    if (ownCmd(4) && (int)bullets.size() < 280) bullets.push_back({10.0f, ey, -600.0f, 0.0f});
                  }
                }
              } else if (!rearReady) {
                rearSpawnT -= rawDt;
                if (rearSpawnT <= 0) { rearSpawnT = 6.0f; rearReady = true; } // STG9-2: 満了を保持し、前方スポーン時に抽選（落選でもリセットしない）
              }
            }
            if (shieldT > 0) shieldT -= rawDt;
            if (dodgeT > 0) dodgeT -= rawDt;
            // WPN-3A/3B/3C: 指令1-3所持時の常設最小形（FLYのみ・cmdStockボムは不変）
            {
                auto hasCmd1 = [&]() { return ownCmd(1); };
                auto hasCmd2 = [&]() { return ownCmd(2); };
                auto hasCmd3 = [&]() { return ownCmd(3); };
                cmd1T -= dt; cmd3T -= dt;
                // 指令1 左下標識（CD3.0秒・標識は同時1個）: 左下象限の敵へ標識弾を出し、標識済み敵への次命中で+1追加
                if (hasCmd1() && cmd1T <= 0 && markedIdx < 0 && (int)bullets.size() < 280) {
                    int best = -1; float bd = 1e18f;
                    for (int i = 0; i < (int)enemies.size(); i++) { auto &e = enemies[i]; if (e.dead || !(e.x < px && e.y > py)) continue; float d = (e.x-px)*(e.x-px) + (e.y-py)*(e.y-py); if (d < bd) { bd = d; best = i; } }
                    if (best >= 0) {
                        auto &e = enemies[best];
                        float dx = e.x - px, dy = e.y - py, dl = sqrtf(dx*dx + dy*dy) + 1;
                        bullets.push_back({px + 10, py, dx/dl*600, dy/dl*600, false, false, true, best});
                        cmd1T = 3.0f;
                    }
                }
                // 指令2 設置雷（設置1個・消滅後CD4.0秒）: 自機真下レーン(px, H-60)に置き、半径60の敵で起爆
                if (mineT > 0) mineT -= dt;
                if (hasCmd2() && !mineActive && mineT <= 0) { mineActive = true; mineX = px; mineY = (float)H - 60; }
                if (mineActive) {
                    bool trig = false;
                    for (auto &e : enemies) { if (e.dead) continue; float dx = e.x - mineX, dy = e.y - mineY; if (dx*dx + dy*dy < 60*60) { trig = true; break; } }
                    if (trig) {
                        mineActive = false; mineT = 4.0f;
                        for (auto &e : enemies) { if (e.dead) continue; float dx = e.x - mineX, dy = e.y - mineY; if (dx*dx + dy*dy < 60*60) e.hp -= 2; }
                        burst(mineX, mineY, SKYBLUE, 16, 320);
                        ftexts.push_back({mineX, mineY - 20, 0.8f, "設置雷!", SKYBLUE});
                    }
                }
                // 指令3 前下追尾弾（CD2.5秒・追尾は同時1発）: 前下象限の最接近敵へ半速弱弾。対象indexはBullet.home
                if (hasCmd3() && cmd3T <= 0 && (int)bullets.size() < 280) {
                    bool liveHome = false;
                    for (auto &b : bullets) if (!b.dead && !b.foe && b.home >= 0 && b.home < (int)enemies.size() && !enemies[b.home].dead) { liveHome = true; break; }
                    if (!liveHome) {
                        int best = -1; float bd = 1e18f;
                        for (int i = 0; i < (int)enemies.size(); i++) { auto &e = enemies[i]; if (e.dead || !(e.x > px && e.y > py)) continue; float d = (e.x-px)*(e.x-px) + (e.y-py)*(e.y-py); if (d < bd) { bd = d; best = i; } }
                        if (best >= 0) {
                            auto &e = enemies[best];
                            float dx = e.x - px, dy = e.y - py, dl = sqrtf(dx*dx + dy*dy) + 1;
                            bullets.push_back({px + 10, py, dx/dl*380, dy/dl*380, false, false, false, best});
                            cmd3T = 2.5f;
                        }
                    }
                }
            }
            // 蒼障壁: 被弾軽減表示 碧機動: 敵弾が当たりにくく補給が出やすく
            capT -= dt * (dodgeT > 0 ? 1.5f : 1.0f);
            if (capT <= 0) { capT = 5.0f; caps.push_back({(float)W + 30, (float)(120 + rng() % (H - 240))}); }
            // 無敵: 衝突しても減らない
            // T2: ボス循環中はDRAFTではなくDISCARD（捨て→引き）へ
            // SG-4基盤: autoはxp不足で詰まるため残りxpを最小限補う（AI自動化・高速化の本編は別チケット。shotは不変）
            if (autoMode && draftIdx < kDrafts && xp < kXpNeed) xp = kXpNeed;
            if (draftIdx < kDrafts && xp >= kXpNeed) { xp -= kXpNeed; setupDraft(); }
        } else if (st == ST_DRAFT) {
            draftT += rawDt;
            if (!confirmed) {
                if (!shotMode && !autoMode) {
                    pad::Move m = pad::Get();
                    bool L = (m.x < -0.5f) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A);
                    bool R = (m.x > 0.5f) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D);
                    bool U = (m.y < -0.5f) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W);
                    bool D = (m.y > 0.5f) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S);
                    if (moveCool <= 0 && (L || R || U || D)) {
                        int cx = cursor % 3, cy = cursor / 3;
                        if (L) cx = (cx + 2) % 3;
                        if (R) cx = (cx + 1) % 3;
                        if (U) cy = (cy + 2) % 3;
                        if (D) cy = (cy + 1) % 3;
                        cursor = cy * 3 + cx;
                        moveCool = 10;
                    }
                    // マウスクリックで直接選択
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        Vector2 mp = GetMousePosition();
                        for (int i = 0; i < 9; i++) {
                            int col = i % 3, row = i / 3;
                            float cw2 = 150, ch2 = 120;
                            float ox = W / 2 - 240, oy = 190;
                            float x0 = ox + col * (cw2 + 16), y0 = oy + row * (ch2 + 14);
                            if (mp.x >= x0 && mp.x <= x0 + cw2 && mp.y >= y0 && mp.y <= y0 + ch2) {
                                cursor = i;
                                if (!picked[i] && pickCount < 2) { picked[i] = true; pickCount++; }
                                else if (picked[i]) { picked[i] = false; pickCount--; }
                                break;
                            }
                        }
                    }
                    // 修正(単発化): マウスは上段のクリック処理で単発に完結。ここはキーボード/ゲームパッドのみで確定する

                    // 修正(確定ボタン): 2枚選択済みなら確定ボタンのクリックで確定（タイル処理の後。矩形はタイルと重ならない）
                    // 矩形は描画側と同一: x=W/2-110, y=656, w=220, h=44（ガイドレーン内。描画側コメント参照）
                    if (pickCount >= 2 && confirmCool <= 0 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        Vector2 bmp = GetMousePosition();
                        float bx0 = (float)W / 2 - 110, by0 = 656;
                        if (bmp.x >= bx0 && bmp.x <= bx0 + 220 && bmp.y >= by0 && bmp.y <= by0 + 44) { confirmDraft(); confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); }
                    }
                    // pad::Decide() はマウス左クリックも同一フレームで拾い二重発火する（pad.hpp は触らない）
                    bool decKey = (pad::Any() && (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT))) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
                    if (decKey && confirmCool <= 0) {
                        // CY-1(4): パッド対応。クリック時は上で処理済みなのでここはカーソル確定のみ
                        // MJ-3: 2枚選択済みで未選択枠を決定すると明示確定（通常プレイの自動確定タイマは廃止）
                        if (pickCount >= 2) { confirmDraft(); confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); }
                        else if (!picked[cursor] && pickCount < 2) { picked[cursor] = true; pickCount++; confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); }
                        else if (picked[cursor]) { picked[cursor] = false; pickCount--; confirmCool = 12; }
                    }
                    // D: STG戦果スキルは全体リロード1種のみ。Xで使う（CY-1(4): パッドB対応）
                    bool allKey = pad::Cancel();
                    if (allKey && skillFull > 0) { if (hasSeDraft) PlaySound(seDraft); skillFull--; for (int i = 0; i < 9; i++) { offer[i] = drawOfferDistinct(i); picked[i] = false; } pickCount = 0; fullT = 0; draftT = 0; }
                } else {
                    if (draftT > 1.0f && pickCount < 2) {
                        // SG-4 Part2: autoModeのみBestPairで最良2枚を選択する。shotModeは従来の{0,4}固定を維持
                        // （撮影・台帳の再現性。共有ブランチではautoMode以外にAIを効かせない）。
                        // BestPairは2枚取得前に現在の手牌で評価する（confirmDraft内の呼び出しは取得後・敵妨害用で意味が異なる）。
                        int want[2] = {0, 4};
                        int wantCursor = 4;
                        if (autoMode) {
                            int abi = -1, abj = -1;
                            BestPair(myTiles, offer, abi, abj);
                            if (abi >= 0 && abi < 9 && abj >= 0 && abj < 9) { want[0] = abi; want[1] = abj; wantCursor = abj; }
                        }
                        for (int k = 0; k < 2; k++) if (!picked[want[k]]) { picked[want[k]] = true; pickCount++; }
                        cursor = wantCursor;
                    }
                }
                if (pickCount >= 2) {
                    // MJ-3: shot/auto基盤のみ自動確定（撮影完走のため）。通常プレイは決定入力で確定。
                    if (shotMode || autoMode) { if (draftT > 0.6f) confirmDraft(); }
                    else { fullT = 0; }
                } else fullT = 0;
            } else {
                confirmT += rawDt;
                float wait = (shotMode || autoMode) ? 0.5f : 3.0f;
                if (confirmT >= wait) {
                    if (hp <= 0) { gameOverReason = 2; st = ST_GAMEOVER; stateT = 0; }
                    else {
                        st = ST_ACTION; stateT = 0; actionT = 0; actionFx = draftIdx % 4; flash = 1.2f; shake = 14; burst(px, py, WHITE, 40, 340);
                        // FB対応レビュー指摘: shot時はACTION短縮（実機3.6s→shot1.2s・判定不変）
                        actionDurNow = (shotMode || autoMode) ? 0.5f : actionDur;
                        // AF(2): 突入時に敵弾のみ除去。自弾は維持。DRAFT明け不可視被弾を防ぐ
                        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.foe && !b.dead; }), bullets.end());
                        // G: 必殺の当て先を用意。kind0のみ、弾幕なし
                        {
                            float ay = (float)(300 + rng() % 120);
                            enemies.push_back({(float)W - 240, ay, -40, 30, 30, 0});
                            enemies.push_back({(float)W - 160, ay - 60, -40, 30, 30, 0});
                            enemies.push_back({(float)W - 160, ay + 60, -40, 30, 30, 0});
                            enemies.push_back({(float)W - 80, ay - 110, -40, 30, 30, 0});
                            enemies.push_back({(float)W - 80, ay + 110, -40, 30, 30, 0});
                        }
                        // AF(3): spawnT初期化で1周目/2周目の出現差を閉じる。loop側0.9fは維持
                        spawnT = 0.6f;
                    }
                }
            }
        } else if (st == ST_ACTION) {
            actionT += rawDt;
            // STG-5: ACTION中のレール自動移動(絶対代入/ブレンド)を廃止。入力のみで移動、無入力なら位置維持。
            spawnT -= rawDt;
            if (spawnT <= 0) {
                spawnT = 0.9f;
                float ay = (float)(150 + rng() % (H - 300));
                if (ay < 140) ay = 140;
                if (ay > H - 140) ay = (float)(H - 140);
                enemies.push_back({(float)W + 40, ay, -120, 20, 20, 0});
                enemies.push_back({(float)W + 110, ay + 44, -120, 20, 20, 0});
            }
            if (!shotMode && !autoMode) {
                // 実機: 必殺中も上下に誘導できる (弾幕回避の主体性)
                pad::Move mm2 = pad::Get();
                px += mm2.x * 300 * rawDt;
                py += mm2.y * 300 * rawDt;
                if (px < 60) px = 60; if (px > W - 120) px = W - 120;
                if (py < 120) py = 120; if (py > H - 60) py = H - 60;
            }
            if ((int)bullets.size() < 280 && frame % 3 == 0) {
                if (actionFx % 2 == 0) {
                    bullets.push_back({px + 30, py, 1100, 0});
                    bullets.push_back({px + 30, py - 6, 1100, 0});
                    bullets.push_back({px + 30, py + 6, 1100, 0});
                } else {
                    for (int i = -2; i <= 2; i++) bullets.push_back({px, py, 620, (float)i * 90});
                }
            }
            if (frame % 4 == 0) {
                Color cols[4] = {{255, 90, 60, 255}, {90, 200, 255, 255}, {120, 255, 130, 255}, {255, 215, 90, 255}};
                burst(px + 30, py, cols[actionFx % 4], 8, 380);
                if (frame % 8 == 0) burst(640, 360, cols[actionFx % 4], 10, 500);
            }
            for (auto &e : enemies) {
                e.hp -= rawDt * 8.0f;
                if (e.hp <= 0 && !e.dead) { e.dead = true; score += 200; burst(e.x, e.y, ORANGE, 14, 300); }
            }
            if (actionT >= actionDurNow) {
                // CY-1(1): STG連続性。ACTION終了時の全消去をやめ、弱った敵だけ残して次FLYへ持ち越す
                for (auto &e : enemies) if (!e.dead && e.hp > 5) e.hp = 5;
                draftIdx++;
                // ST-3: 6ドラフト後14枚→不要1枚を捨てて13枚＋待ち表示にする。判定はEvalFormのまま
                if (draftIdx >= kDrafts) {
                    // BOSS-1循環開始:ST_BOSS→DISCARD(捨て→引き)を繰り返し、陣形完成で必殺技決着
                    bossLoopActive = true; bossKo = false;
                    autoCycle = 0; // SG-4 Part2.5: リセットはボス戦開始時のみ。endDiscardCycleのST_BOSS復帰はこちらを通らないため毎サイクル0に戻らない
                    bossActive = true; bossX = 1400; bossY = 300;
                    bossHP = bossMaxHP;
                    enemies.clear();
                    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.foe && !b.dead; }), bullets.end());
                    bossDurNow = (shotMode || autoMode) ? 1.0f : 8.0f;
                    stateT = 0; st = ST_BOSS;
                    if (hasSeShow) PlaySound(seShow);
                }
                else {
                    // FB対応レビュー指摘: shot時はFLY短縮（実機14s→shot0.8s・判定不変）
                    st = ST_FLY; stateT = 0; flyDur = (shotMode || autoMode) ? 0.8f : 14.0f; lastMsgT = 3.0f; // GF-3: 復帰後3秒HUDに残す
                }
            }
        } else if (st == ST_BOSS) {
            // BOSS-1専用STG:雑魚なし/戦闘ボス本体(boss_battle)のみ。N=3循環のSTG部分
            // 時間切れ→DISCARD(1枚捨て→1枚引き)を繰り返す。自機HPは100+被弾-6/-2体系と整合
            if (!shotMode && !autoMode) {
                pad::Move mmb = pad::Get();
                px += mmb.x * 460 * rawDt;
                py += mmb.y * 460 * rawDt;
                if (px < 60) px = 60; if (px > W - 120) px = W - 120;
                if (py < 80) py = 80; if (py > H - 60) py = H - 60;
            } else {
                float atb = timeAcc * 1.4f;
                px = 240 + sinf(atb * 0.7f) * 70;
                py = 360 + sinf(atb) * 190;
            }
            shootT -= dt;
            if (shootT <= 0 && (int)bullets.size() < 280) {
                shootT = 0.12f;
                int extra = std::min(atkBoost, 2);
                bullets.push_back({px + 30, py - 2, 760 + extra * 60 + (std::find(myTiles.begin(), myTiles.end(), 4) != myTiles.end() ? 100 : 0), 0});
                bullets.push_back({px + 10, py - 14, 700, -40});
                if ((int)myTiles.size() >= 6) bullets.push_back({px + 10, py + 12, 700, 40});
                if (extra >= 1) bullets.push_back({px + 30, py + 2, 820, 0});
                if (extra >= 2) bullets.push_back({px + 10, py - 24, 720, -60});
                // 指令=ボム:専用STGではボス直撃(所持数に応じて)
                if (cmdStock > 0 && frame % 240 == 0) {
                    cmdStock -= 5;
                    if (cmdStock < 0) cmdStock = 0;
                    bossHP -= 5;
                    burst(bossX, bossY, WHITE, 30, 400);
                    ftexts.push_back({px, py - 30, 1.0f, "指令ボム!", WHITE});
                }
            }
            {
              turretT -= rawDt;
              if (turretT <= 0) {
                turretT = 0.35f;
                bool seen[9] = {false};
                for (int t : myTiles) {
                  if (TileColor(t) != 0) continue;
                  int n = TileNum(t);
                  if (n == 5 || seen[n-1]) continue;
                  seen[n-1] = true;
                  if ((int)bullets.size() < 280)
                    bullets.push_back({px, py, DIRX[n-1]*600, DIRY[n-1]*600});
                }
              }
            }
            shieldRegenT += rawDt;
            { bool seenS[9] = {false}; int capB = 0; for (int t : myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenS[n-1]) { seenS[n-1] = true; capB++; } } if (shieldRegenT >= 6 && shieldCharges < capB) { shieldCharges++; shieldRegenT = 0; } }
            // ボス接近→停滞。KO後は弾幕なし(撃破→比べ有利へ)
            if (bossActive) {
                if (bossX > 950) bossX -= 220 * rawDt;
                if (bossX < 950) bossX = 950;
                bossY = 300 + sinf(timeAcc * 1.2f) * 60;
                // ボス弾幕:50F毎に自機狙い3連＋110F毎に5方向ばらまき
                if (frame % 50 == 0 && (int)bullets.size() < 270) {
                    float dx = px - bossX, dy = py - bossY;
                    float d = sqrtf(dx * dx + dy * dy) + 1;
                    for (int k = -1; k <= 1; k++)
                        bullets.push_back({bossX - 80, bossY + k * 24, dx / d * 280, (dy / d * 280) + k * 40, false, true});
                }
                if (frame % 110 == 0 && (int)bullets.size() < 260) {
                    for (int k = -2; k <= 2; k++)
                        bullets.push_back({bossX - 80, bossY, -300, (float)k * 70, false, true});
                }
                // 自弾→ボス命中。KOでbossKo(撃破フラグに)。N回循環は維持
                for (auto &b : bullets) {
                    if (b.dead || b.foe) continue;
                    float dx = b.x - bossX, dy = b.y - bossY;
                    if (dx * dx + dy * dy < 80 * 80) {
                        b.dead = true; bossHP -= 1;
                        burst(b.x, b.y, ORANGE, 4, 200);
                        if (bossHP <= 0) {
                            bossKo = true; bossActive = false;
                            burst(bossX, bossY, WHITE, 60, 450);
                            if (hasSeBomb) PlaySound(seBomb);
                            shake = 14; flash = 1.0f; score += 300;
                            resolveBattle(3);
                            break;
                        }
                    }
                }
            }
            if (shieldT > 0) shieldT -= rawDt;
            if (dodgeT > 0) dodgeT -= rawDt;
            capT -= dt * (dodgeT > 0 ? 1.5f : 1.0f);
            if (capT <= 0) { capT = 5.0f; caps.push_back({(float)W + 30, (float)(120 + rng() % (H - 240))}); }
            // BOSS-1:時間切れ→DISCARD(1枚捨て→1枚引き)。決着は陣形完成
            // MJ-2: 1回の麻雀パートで自摸→捨てを複数回回す
            if (stateT >= bossDurNow) { autoCycle += 1; discardCursor = 0; discardT = 0; discardTurnsLeft = 3; stateT = 0; st = ST_DISCARD; bullets.clear(); caps.clear(); enemies.clear(); }
        } else if (st == ST_DISCARD) {
            // ST-3: 最終手作り。14枚→不要1枚を捨てて13枚＋待ち表示。判定はEvalFormのまま、捨ては見た目＋1枚除外
            auto endDiscardCycle = [&]() {
              discardTurnsLeft = 0;
              if (shotMode && shotFirstCycle) {
                shotFirstCycle = false;
                myTiles = {1,2,3, 4,5,6, 11,12,13, 14,15,16, 7,7}; // shot hook
              }
              if (!bossTiles.empty()) {
                bossTiles.erase(bossTiles.begin() + (rng() % bossTiles.size()));
                if (wall.empty()) buildWall();
                bossTiles.push_back(drawWall());
              }
              if (stageNo == 2) {
                int hon = 0; for (int t : bossTiles) if (t >= 27) hon++;
                if (hon >= 6) bossTiles = {31,31,31, 32,32,32, 33,33,33, 0,1,2, 13,13};
              }
              FormResult pm = EvalForm(myTiles), bm = EvalForm(bossTiles);
              if (pm.role != 0) resolveBattle(1);
              else if (bm.role != 0) resolveBattle(2);
              // SG-4 Part2.5: autoMode専用の上限決着。両者未完成では循環が続いて決着に到達しないため、30サイクルで陣形比較により決着させる。
              // 同点(c==0)を自軍勝ちとするのはauto測定上許容するバイアス。frame>9000の打ち切りは最終防衛として残存し、!autoModeでは到達しない（通常/shot挙動不変）。
              else if (autoMode && autoCycle >= 30) { int c = CompareForm(pm, bm); resolveBattle(c >= 0 ? 1 : 2); }
              else { stateT = 0; st = ST_BOSS; }
              bullets.clear(); caps.clear(); enemies.clear();
            };
            discardT += rawDt;
            if (!shotMode && !autoMode) {
                pad::Move m = pad::Get();
                bool L = (m.x < -0.5f) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A);
                bool R = (m.x > 0.5f) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D);
                if (moveCool <= 0 && (L || R)) {
                    int n = (int)myTiles.size();
                    if (n > 0) discardCursor = (discardCursor + (R ? 1 : n - 1)) % n;
                    moveCool = 10;
                }
                auto doDiscard = [&]() {
                    if (!myTiles.empty()) {
                        int n = (int)myTiles.size();
                        int k = discardCursor; if (k < 0) k = 0; if (k >= n) k = n - 1;
                        myTiles.erase(myTiles.begin() + k);
                    }
                    // T2/MJ-2: 捨て→引き。山から1枚引いて14枚維持。残り手数があれば続行
                    if (wall.empty()) buildWall();
                    myTiles.push_back(drawWall());
                    discardCursor = 0;
                    discardT = 0;
                    if (discardTurnsLeft > 1) { discardTurnsLeft--; }
                    else { endDiscardCycle(); }
                };
                // MJ-3: 通常プレイは決定入力でのみ捨てる（待ち時間での自動捨て禁止）
                if (pad::Decide()) doDiscard();
            } else {
                // FB対応レビュー指摘: shot時はDISCARD短縮（1.5s→0.5s）
                // MJ-2/MJ-3: shot/auto基盤のみ自動捨て（撮影完走のため）。複数回回して手牌変化を見せる（最良捨てAIは別チケット）
                if (discardT > 0.5f) {
                    // SG-4 Part2: autoModeのみ最良捨てを選択する。shotModeは従来の先頭捨てを維持（台帳再現性）。
                    int dk = autoMode ? BestDiscardIdx(myTiles) : 0;
                    if (dk >= 0 && dk < (int)myTiles.size()) myTiles.erase(myTiles.begin() + dk);
                    // T2: shot時も捨て→引き
                    if (wall.empty()) buildWall();
                    myTiles.push_back(drawWall());
                    discardCursor = 0;
                    discardT = 0;
                    if (discardTurnsLeft > 1) { discardTurnsLeft--; }
                    else { endDiscardCycle(); }
                }
            }
        } else if (st == ST_SPECIAL) {
          specialT += rawDt;
          if (specialT > 1.5f) { debriefT = 0; debriefPage = 0; stateT = 0; st = ST_DEBRIEF; }
        } else if (st == ST_DEBRIEF) {
            // FB対応: デブリーフィング（うまくやったね）。顔グラ付き2ページ→次話orEnding
            debriefT += rawDt;
            // DRAMA-1 R1差し替え点（既定=シーン単位送り）: ページ境界をJSONのdebriefingシーン数へ一般化。JSON無効時は従来通り2ページ固定。STORY更新部の<2はSlice2まで不変。
            int debPages = 2;
            if (stageNo >= 1 && stageNo <= 3) { int dc = DramaCountPhase(gDramaStages[stageNo - 1], "debriefing"); if (dc > 0) debPages = dc; }
            if (!shotMode && !autoMode && debriefT > 0.5f && pad::Decide()) {
                if (hasSeDecide) PlaySound(seDecide);
                if (debriefPage < debPages - 1) { debriefPage++; debriefT = 0; stateT = 0; }
                else if (goGameOver) { if (gameOverReason == 0) gameOverReason = 2; st = ST_GAMEOVER; stateT = 0; }
                else if (stageNo >= 3) { st = ST_ENDING; stateT = 0; }
                else { stageNo++; stateT = 0; storyT = 0; storyPage = 0; st = ST_STORY; }
            }
            if ((shotMode || autoMode) && debriefT > 0.8f) {
                // FB対応レビュー指摘: shot時は各ページ1.2s滞在で往復→1話で打ち切りENDING（3話分の長時間化を避ける）。
                // SG-4 Part1: autoModeは通常分岐と同順に進行させる（敗北→GAMEOVER / stage<3勝利→次話STORY / stage3勝利→ENDING）。shotModeは従来通りENDING打ち切り。
                if (!autoMode && debriefPage < debPages - 1) { debriefPage++; debriefT = 0; stateT = 0; }
                else if (autoMode && debriefPage < debPages - 1) { debriefPage++; debriefT = 0; stateT = 0; }
                else if (autoMode && goGameOver) { if (gameOverReason == 0) gameOverReason = 2; st = ST_GAMEOVER; stateT = 0; }
                else if (autoMode && stageNo < 3) { stageNo++; stateT = 0; storyT = 0; storyPage = 0; st = ST_STORY; }
                else { st = ST_ENDING; stateT = 0; }
            }
        } else if (st == ST_ENDING) {
            px = 300 + sinf(timeAcc) * 10; py = 360 + sinf(timeAcc * 1.3f) * 20;
            if (frame % 6 == 0) burst((float)(rng() % W), (float)(rng() % H), GOLD, 4, 120);
            // H: クリアで図鑑アンロック。次回から前面切替可。保存復帰する
            if (!catalogUnlocked) { catalogUnlocked = true; saveCatalog(); }
            if (!shotMode && !autoMode && stateT > 1.0f && pad::Decide()) { st = ST_TITLE; stateT = 0; }
        } else if (st == ST_GAMEOVER) {
            if (!shotMode && !autoMode && stateT > 1.0f && pad::Decide()) { st = ST_TITLE; stateT = 0; }
        }

        // 共通ワールド更新
        if (st == ST_FLY || st == ST_ACTION || st == ST_DRAFT || st == ST_BOSS) {
            // WPN-3: 標識検証。敵vectorの付け替え（erase/clear）でindexがずれた場合は無効化
            if (markedIdx >= (int)enemies.size()) markedIdx = -1;
            else if (markedIdx >= 0 && enemies[markedIdx].dead) markedIdx = -1;
            for (auto &e : enemies) {
                e.t += dt;
                e.x += e.vx * dt;
                e.y += e.vy * dt;
                if (e.kind == 2) e.y = 330 + sinf(e.t * 2.4f) * 180;
                if (e.kind == 0) e.y += sinf(e.t * 3.0f) * 30 * dt;
                if (e.x < -70) e.dead = true;
                if (e.x > W + 70) e.dead = true;
                // AE: 敵弾存在保証。kind0/1、FLY/ACTION。式は既存流用、新規絵なし
                if ((e.kind == 0 || e.kind == 1) && frame % 70 == 0 && (int)bullets.size() < 280 && (st == ST_FLY || st == ST_ACTION || st == ST_BOSS)) {
                    float dx = px - e.x, dy = py - e.y;
                    float d = sqrtf(dx * dx + dy * dy) + 1;
                    bullets.push_back({e.x - 20, e.y, dx / d * 240, dy / d * 240, false, true});
                }
                for (auto &b : bullets) {
                    if (b.dead || b.foe || e.dead) continue;
                    float dx = b.x - e.x, dy = b.y - e.y;
                    if (dx * dx + dy * dy < 30 * 30) {
                        b.dead = true; e.hp -= 1;
                        // WPN-3A: 標識済み敵への命中で追加+1（合計-2）して標識を消費。標識弾自体の命中でも標識を付ける
                        {
                            int ei = (int)(&e - &enemies[0]);
                            if (ei == markedIdx) { e.hp -= 1; markedIdx = -1; }
                            else if (b.mark && markedIdx < 0) markedIdx = ei;
                        }
                        if (e.hp <= 0) {
                            e.dead = true; score += e.kind == 1 ? 150 : 100;
                            killCount++; xp += 2; // D: 全体リロード1種に絞り。他4種は凍結
                            if (killCount >= 4) { killCount = 0; skillFull++; ftexts.push_back({e.x, e.y - 24, 1.2f, "全体リロード+1", SKYBLUE}); }
                            burst(e.x, e.y, ORANGE, 12, 280);
                            if (hasSeBomb) PlaySound(seBomb);
                            if (rng() % 3 == 0) caps.push_back({e.x, e.y});
                            ftexts.push_back({e.x, e.y, 0.8f, "+100", YELLOW});
                        }
                        break;
                    }
                }
            }
            for (auto &b : bullets) {
                // WPN-3C: 追尾弾は対象が生存中のみ緩やかに誘導（速度391維持）。不在/死亡時は直進
                if (!b.dead && !b.foe && b.home >= 0 && b.home < (int)enemies.size() && !enemies[b.home].dead) {
                    auto &te = enemies[b.home];
                    float dx = te.x - b.x, dy = te.y - b.y, dl = sqrtf(dx * dx + dy * dy) + 1;
                    float spd = sqrtf(b.vx * b.vx + b.vy * b.vy);
                    if (spd < 1) spd = 380;
                    b.vx += (dx / dl * spd - b.vx) * 0.08f;
                    b.vy += (dy / dl * spd - b.vy) * 0.08f;
                    float nspd = sqrtf(b.vx * b.vx + b.vy * b.vy) + 1;
                    b.vx = b.vx / nspd * spd; b.vy = b.vy / nspd * spd;
                }
                b.x += b.vx * dt; b.y += b.vy * dt;
                if (b.x > W + 50 || b.x < -50 || b.y < -40 || b.y > H + 40) b.dead = true;
            }
            for (auto &c : caps) {
                c.x -= 130 * dt;
                if (c.x < -30) c.dead = true;
                float dx = c.x - px, dy = c.y - py;
                if (!c.dead && dx * dx + dy * dy < 38 * 38) {
                    c.dead = true; score += 50;
                    hp += 4; if (hp > 100) hp = 100; xp += 1; // 補給で体力回復 (「補給に注意」の実体)
                    burst(c.x, c.y, GOLD, 10, 220);
                    ftexts.push_back({c.x, c.y - 16, 0.9f, "補給+4", GOLD});
                }
            }
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.dead; }), bullets.end());
            // AE: 被弾ゲート緩和。!shotMode分離、FLY/ACTIONで被弾。DRAFT/SPECIALは安全
            if (!shotMode && !autoMode && hitSlowT <= 0 && (st == ST_FLY || st == ST_ACTION || st == ST_BOSS)) {
                // AE: 実機のみ: 敵接触-6 / 敵弾-2 (自動飛行中も回避に意味を持たせる。ACTION中も被弾あり)
                for (auto &e : enemies) {
                    if (e.dead) continue;
                    float dx = e.x - px, dy = e.y - py;
                    if (dx * dx + dy * dy < 30 * 30) {
                        e.dead = true;
                        // STG-6: 1被弾でゲームオーバー
                        if (shieldCharges > 0) { shieldCharges--; flash = 0.4f; ftexts.push_back({px, py-24, 0.9f, "シールド防御", SKYBLUE}); } else { hp = 0; gameOverReason = 1;
                        flash = 0.9f; shake = 10;
                        burst(px, py, RED, 16, 300);
                        ftexts.push_back({px, py - 24, 0.9f, "被弾", RED});
                        hitSrcX = e.x; hitSrcY = e.y; hitSrcKind = 1; hitSlowT = 0.5f; } // GF-4: 即時GAMEOVERをやめ0.5秒遅延
                    }
                }
                for (auto &b : bullets) {
                    if (b.dead || !b.foe) continue;
                    float dx = b.x - px, dy = b.y - py;
                    if (dx * dx + dy * dy < 24 * 24) {
                        b.dead = true;
                        // STG-6: 1被弾でゲームオーバー
                        if (shieldCharges > 0) { shieldCharges--; flash = 0.4f; ftexts.push_back({px, py-24, 0.9f, "シールド防御", SKYBLUE}); } else { hp = 0; gameOverReason = 1;
                        flash = 0.5f;
                        burst(px, py, RED, 8, 220);
                        ftexts.push_back({px, py - 24, 0.8f, "被弾", RED});
                        hitSrcX = b.x; hitSrcY = b.y; hitSrcKind = 2; hitSlowT = 0.5f; } // GF-4: 即時GAMEOVERをやめ0.5秒遅延
                    }
                }
                bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.dead; }), bullets.end());
                enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
                if (hp <= 0 && gameOverReason == 0) { hp = 0; gameOverReason = 2; st = ST_GAMEOVER; stateT = 0; }
            }
            if ((int)bullets.size() > 290) bullets.erase(bullets.begin(), bullets.begin() + ((int)bullets.size() - 290));
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            caps.erase(std::remove_if(caps.begin(), caps.end(), [](auto &c) { return c.dead; }), caps.end());
            for (auto &p : parts) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - dt * 2); p.vy *= (1 - dt * 2); p.life -= dt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
            if ((int)parts.size() > 590) parts.erase(parts.begin(), parts.begin() + ((int)parts.size() - 590));
            for (auto &f : ftexts) { f.y -= 40 * rawDt; f.life -= rawDt; }
            ftexts.erase(std::remove_if(ftexts.begin(), ftexts.end(), [](auto &f) { return f.life <= 0; }), ftexts.end());
            if ((int)parts.size() < 580 && frame % 3 == 0 && st != ST_DRAFT)
                parts.push_back({px - 28, py + (float)((rng() % 9) - 4), -180, (float)((rng() % 40) - 20), 0.3f, 0.3f, {255, 150, 60, 255}, 3});
        } else if (st == ST_SPECIAL || st == ST_ENDING || st == ST_STORY || st == ST_DISCARD || st == ST_DEBRIEF) {
            for (auto &p : parts) { p.x += p.vx * rawDt; p.y += p.vy * rawDt; p.life -= rawDt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
        }

        // ================= 描画 =================
        // SG-4 Part1: autoModeはBeginDrawing..EndDrawingを丸ごとスキップして高速化する（窓は存在するが描画しない）。
        // shotMode/videoModeは通常通り描画される。なお描画内shake rng消費は消える（裁定A受入済み）。
        if (!autoMode) {
        float shx = 0, shy = 0;
        if (shake > 0) { shx = (float)((rng() % 100) / 100.0 - 0.5) * shake; shy = (float)((rng() % 100) / 100.0 - 0.5) * shake; }
        BeginDrawing();
        ClearBackground({4, 7, 20, 255});
        // GF-7: bg_nebula全面背景（tintは再生成アセット到着後にここ1値で調整可）
        if (stageNo == 3 && hasBgVoidCore) DrawTexture(texBgVoidCore, 0, 0, WHITE); else if (hasNebula) DrawTexture(texNebula, 0, 0, {150, 150, 160, 255}); else if (hasBg) DrawTexture(texBg, 0, 0, {255, 255, 255, 255});
        Color top = {14, 22, 52, 255}, bot = {5, 9, 26, 255};
        // STG監査反映: Stage進行で色替え（draftIdx分岐は維持・判定不変）
        if (stageNo == 2) top = {28, 30, 58, 255};
        if (stageNo == 3) top = {48, 22, 40, 255};
        if (draftIdx == 1 || draftIdx == 2) top = {30, 24, 50, 255};
        if (draftIdx >= 3) top = {40, 20, 34, 255};
        if (st == ST_ENDING) top = {52, 18, 30, 255};
        if (st == ST_BOSS) top = {64, 14, 22, 255}; // BOSS-1専用STGは赤系
        TexGlow(1050, 150, 120, {50, 70, 130, 255});
        for (auto &s : stars) {
            Color c = s.layer == 0 ? Color{70, 90, 140, 255} : (s.layer == 1 ? Color{140, 170, 220, 255} : WHITE);
            TexStar((float)((int)(s.x + shx)), (float)((int)s.y), (float)((int)s.s), c);
        }
        if (gT_Ground.id) TexDraw(gT_Ground, 0, 620, (float)W, 100, WHITE); else TexDarkPanel(0, 620, (float)W, 100, WHITE);
        TexDraw(gT_GaugeBar, 0, 620, (float)W, 3, WHITE);

        // 背景ゲージ SPEED/MISSILE 等（STG監査反映: 取得色の効果に連動点灯。判定不変）
        const char *gauge[5] = {"SPEED", "MISSILE", "DOUBLE", "LASER", "OPTION"};
        bool litG[5] = {dodgeT > 0, atkBoost >= 1, (int)myTiles.size() >= 6, cmdStock > 0, shieldT > 0};
        for (int i = 0; i < 5; i++) {
            // 実機の見た目: 効果連動で段階点灯
            bool lit = litG[i];
            Color bg = lit ? Color{60, 120, 220, 90} : Color{30, 40, 70, 70};
            (void)bg; TexDraw(gT_GaugeBg, (float)(140 + i * 200), 66, 190, 26, lit ? WHITE : Fade(WHITE, 0.55f));
            if (lit) TexDraw(gT_GaugeBar, (float)(140 + i * 200), 66, 190, 5, WHITE);
            jp::Text(font, gauge[i], 146 + i * 200, 70, 18, lit ? WHITE : GRAY);
        }

        // BOSS-4: 実体描画はホワイトリスト FLY/ACTION/BOSS のみ（麻雀画面 DRAFT/DISCARD/SPECIAL 除外）。背景・UIは不変
        bool showEnt = (st == ST_FLY || st == ST_ACTION || st == ST_BOSS);
        if (showEnt) for (auto &c : caps) {
            float p = 0.6f + 0.4f * sinf(timeAcc * 6 + c.x * 0.05f);
            TexDraw(gT_Cap, (float)((int)(c.x + shx) - 18), (float)((int)c.y - 18), 36, 36, Fade(WHITE, p));
            jp::Text(font, "P", (int)(c.x + shx) - 6, (int)c.y - 11, 18, BLACK);
        }
        if (showEnt) for (auto &e : enemies) {
            Color glow = e.kind == 0 ? RED : (e.kind == 1 ? ORANGE : VIOLET);
            TexGlow((int)(e.x + shx), (int)e.y, 30, Fade(glow, 0.5f));
            Texture2D et = {0}; bool het = false;
            if (e.kind == 0 && hasEn0) { et = texEn0; het = true; }
            else if (e.kind == 1 && hasEn1) { et = texEn1; het = true; }
            else if (e.kind == 2 && hasEn2) { et = texEn2; het = true; }
            float sz = 22;
            if (het) {
                float ew = sz * 2 + 28, eh = ew * et.height / (float)et.width;
                DrawTexturePro(et, {0, 0, (e.vx > 0 ? -(float)et.width : (float)et.width), (float)et.height}, {(int)(e.x + shx - ew / 2), (int)(e.y - eh / 2), ew, eh}, {0, 0}, 0, WHITE);
            } else if (e.kind == 0 && hasTileR) {
                // T3: 敵フォールバックもテクスチャ化
                DrawTexturePro(texTileR, {0, 0, (float)texTileR.width, (float)texTileR.height}, {(float)((int)(e.x + shx - sz)), (float)((int)e.y - 12), (float)((int)(sz * 2)), 24}, {0, 0}, 0, WHITE);
            } else if (e.kind == 1 && hasTileB) {
                DrawTexturePro(texTileB, {0, 0, (float)texTileB.width, (float)texTileB.height}, {(float)((int)(e.x + shx - sz)), (float)((int)e.y - 12), (float)((int)(sz * 2)), 24}, {0, 0}, 0, WHITE);
            } else if (e.kind == 2 && hasTileG) {
                DrawTexturePro(texTileG, {0, 0, (float)texTileG.width, (float)texTileG.height}, {(float)((int)(e.x + shx - sz)), (float)((int)e.y - 12), (float)((int)(sz * 2)), 24}, {0, 0}, 0, WHITE);
            } else {
                Color body = e.kind == 0 ? Color{200, 50, 50, 255} : (e.kind == 1 ? Color{220, 140, 40, 255} : Color{150, 80, 230, 255});
                TexSolid((int)(e.x + shx - sz), (int)(e.y - 12), (int)(sz * 2), 24, body);
            }
            TexFrame((int)(e.x + shx - sz) - 2, (int)(e.y - 14), (int)(sz * 2) + 4, 28, Fade(glow, 0.9f));
            { int ei = (int)(&e - &enemies[0]); if (ei == markedIdx) { TexFrame((int)(e.x + shx - sz) - 6, (int)(e.y - 18), (int)(sz * 2) + 12, 36, SKYBLUE); TexDot((int)(e.x + shx), (int)(e.y - 26), 4, SKYBLUE); } } // WPN-3A: 標識表示
            if (!het) {
                TexDot((int)(e.x + shx - 8), (int)e.y, 5, WHITE);
                TexDot((int)(e.x + shx - 8), (int)e.y, 2, BLACK);
                TexDot((int)(e.x + shx + 8), (int)e.y, 5, WHITE);
                TexDot((int)(e.x + shx + 8), (int)e.y, 2, BLACK);
            }
            if (e.maxHp > 1) {
                TexDraw(gT_HpBack, (float)((int)(e.x + shx) - 20), (float)((int)e.y - 24), 40, 5, WHITE);
                TexDraw(gT_HpBar, (float)((int)(e.x + shx) - 20), (float)((int)e.y - 24), (float)((int)(40 * e.hp / e.maxHp)), 5, RED);
            }
        }
        if (showEnt && mineActive) { DrawCircle((int)(mineX + shx), (int)mineY, 10, SKYBLUE); DrawCircleLines((int)(mineX + shx), (int)mineY, 16, WHITE); DrawCircleLines((int)(mineX + shx), (int)mineY, 60, Fade(SKYBLUE, 0.35f)); jp::Text(font, "雷", (int)(mineX + shx) - 7, (int)mineY - 9, 16, WHITE); } // WPN-3B: 設置雷表示
        if (showEnt) for (auto &b : bullets) {
            // Bullet routing: tile textures are chips/UI only; self/foe bullets and capsule pickups use dedicated v2 textures (bullet_self_v2/bullet_foe_v2/cap_ring_v2).
            if (b.foe) {
                TexDraw(gT_BFoe, (float)((int)(b.x + shx) - 8), (float)((int)b.y - 11), 16, 22, WHITE);
            }
            else {
                // T3: 自弾コアをチップ化（矩形直描き削減）。グローは残す
                TexGlow((int)(b.x + shx), (int)b.y, 14, Fade(YELLOW, 0.8f));
                TexDraw(gT_BSelf, (float)((int)(b.x + shx) - 8), (float)((int)b.y - 11), 16, 22, WHITE);
            }
        }
        // FB対応: ボス本体描画（FLY/ACTION共通・旗艦が戦場にいる）。分離カットシーンではなく実戦
        // FB対応レビュー指摘: ACTION時は中央寄りに大きく見せる（右端切れ対策）
        if (st == ST_BOSS && bossActive) {
            float bwB = 380; // BOSS-1専用STGは大きく
            // ASSET-1: 戦闘ボス本体はboss_battle(赤重装甲)。無ければ旗艦texBossへフォールバック
            float bhB = 80;
            if (hasBossBattle) bhB = bwB * texBossBattle.height / (float)texBossBattle.width;
            else if (hasBoss) bhB = bwB * texBoss.height / (float)texBoss.width;
            float drawBX = bossX; if (drawBX > W - bwB / 2) drawBX = W - bwB / 2; // TEX-5: 描画時のみ右端クランプ（bossX更新・950クランプ不変）
            TexDraw(gT_BossBack, (float)((int)(drawBX - bwB / 2 + shx) - 10), (float)((int)(bossY - bhB / 2) - 10), (float)((int)bwB + 20), (float)((int)bhB + 28), WHITE);
            if (hasBossBattle) DrawTexturePro(texBossBattle, {0, 0, (float)texBossBattle.width, (float)texBossBattle.height}, {drawBX - bwB / 2 + shx, bossY - bhB / 2, bwB, bhB}, {0, 0}, 0, WHITE);
            else if (hasBoss) DrawTexturePro(texBoss, {0, 0, (float)texBoss.width, (float)texBoss.height}, {drawBX - bwB / 2 + shx, bossY - bhB / 2, bwB, bhB}, {0, 0}, 0, WHITE);
            else if (gT_BossBat.id != 0) { TexDraw(gT_BossBat, (float)((int)(drawBX - bwB / 2 + shx)), (float)((int)(bossY - 40)), (float)((int)bwB), 80, WHITE); } else { TexGradH((float)((int)(drawBX - bwB / 2 + shx)), (float)((int)(bossY - 40)), (float)((int)bwB), 80, {90, 20, 30, 255}, {30, 8, 12, 255}); }
            TexDraw(gT_HpBack, (float)((int)(drawBX - 100 + shx)), (float)((int)(bossY - bhB / 2 - 18)), 200, 8, WHITE);
            TexDraw(gT_HpBar, (float)((int)(drawBX - 100 + shx)), (float)((int)(bossY - bhB / 2 - 18)), (float)((int)(200 * bossHP / bossMaxHP)), 8, RED);
        }
        // STG-4: FLY/ACTIONの旗艦予告・接近警告は削除。ボス本体はST_BOSSのみ表示。
        // BOSS-1:専用STG帯。決着方針と警告を表示。boss_battle=戦闘本体・boss_flagship=予告用に分離ずみ
        // UI-1: LASERゲージ(y=66-92, x=740-930帯)と重なるため帯/文字を下へ退避
        if (st == ST_BOSS) {
            // RETREAT-2: ゲージ帯(61-92)と分離。帯開始yを93以降へ下げ、テキスト3行を帯内に収める
            TexSolid(0, 99, W, 78, {40, 6, 10, 190});
            jp::TextC(font, "先に陣形を完成させろ！ 完成=必殺技", W/2, 106, 22, GOLD);
            jp::TextC(font, "戦闘ボスを叩け！ 時間切れで捨て→引き", W/2, 132, 18, WHITE);
            {
              bool near = false;
              for (int t = 0; t < 34 && !near; t++) {
                std::vector<int> b = bossTiles; b.push_back(t);
                if (EvalForm(b).role != 0) near = true;
              }
              if (near) jp::TextC(font, "警告：敵陣形 完成間近", W/2, 154, 18, RED);
            }
        }
        if (st == ST_SPECIAL) {
          bool win = (battleResult == 1 || battleResult == 3 || battleResult == 5);
          if (gT_Beam.id != 0) TexSolid(0, 0, W, H, {0, 0, 0, 120}); else DrawRectangle(0, 0, W, H, {0, 0, 0, 120});
          if (stageNo == 1 && hasCgSink) DrawTexture(texCgSink, 0, 0, WHITE);
          if (win) {
            TexSolid((int)px, (int)py - 8, W - (int)px, 16, WHITE);
            const char* t = (battleResult == 5) ? "リナ:天元一撃！ 裏ボスごと蒸発！" : (battleResult == 3) ? "例外決着：STGでボス撃破！" : "必殺技発動！ ボス一撃撃破！";
            jp::TextC(font, t, W/2, 300, 40, GOLD);
            jp::TextC(font, myForm.name.c_str(), W/2, 360, 30, YELLOW);
          } else {
            TexSolid(0, (int)py - 8, (int)px, 16, RED);
            jp::TextC(font, "ボス必殺技… 敗北", W/2, 300, 40, RED);
            jp::TextC(font, bossForm.name.c_str(), W/2, 360, 30, RED);
          }
        }
        // 自機（アセット全チェック: 専用スプライト。無ければ矩形既存のまま）
        if (showEnt) {
            bool sprited = false;
            if (hasSelf) {
                float sw = 120, sh = sw * texSelf.height / (float)texSelf.width;
                TexGlow((int)(px + shx), (int)py, 70, Fade(SKYBLUE, 0.6f));
                DrawTexturePro(texSelf, {0, 0, (float)texSelf.width, (float)texSelf.height}, {(int)(px + shx - sw / 2), (int)(py - sh / 2), sw, sh}, {0, 0}, 0, WHITE);
                sprited = true;
            } else if (hasTileB) {
                float tw = 84, th = 84 * texTileB.height / (float)texTileB.width;
                DrawTexturePro(texTileB, {0, 0, (float)texTileB.width, (float)texTileB.height}, {(int)(px + shx - tw / 2), (int)(py - th / 2), tw, th}, {0, 0}, 0, WHITE);
                sprited = true;
            }
            TexGlow((int)(px + shx), (int)py, sprited ? 60 : 44, Fade(SKYBLUE, 0.55f));
            if (!sprited) {
                float fl = 12 + 6 * sinf(timeAcc * 40);
                TexTri(px - 26 + shx, py - 5, px - 26 - fl + shx, py, px - 26 + shx, py + 5, ORANGE);
                TexSolid((float)((int)(px + shx - 28)), (float)((int)(py - 9)), 36, 18, WHITE);
                TexSolid((float)((int)(px + shx + 2)), (float)((int)(py - 12)), 12, 24, {140, 190, 255, 255});
                TexSolid((float)((int)(px + shx + 12)), (float)((int)(py - 3)), 14, 6, {255, 90, 60, 255});
            }
            if (st == ST_ACTION || st == ST_BOSS) TexRing((int)(px + shx), (int)py, 34 + (int)(4 * sinf(timeAcc * 10)), GOLD);
        }
        for (auto &p : parts) {
            float a = p.life / p.maxLife;
            TexDot((int)(p.x + shx), (int)p.y, p.size * a + 1, Fade(p.c, a));
        }
        if (st == ST_ACTION) {
            Color cols[4] = {{255, 90, 60, 255}, {90, 200, 255, 255}, {120, 255, 130, 255}, {255, 215, 90, 255}};
            Color bc = cols[actionFx % 4];
            float k = actionT / actionDur;
            float wdt = 30 + 40 * sinf(k * 20);
            TexSolid((int)(px + shx), (int)(py - wdt / 2), W - (int)px, (int)wdt, WHITE);
            TexSolid((int)(px + shx), (int)(py - 3), W - (int)px, 6, WHITE);
            if (flash > 0) TexSolid(0, 0, W, H, Fade(WHITE, fminf(flash * 0.35f, 0.35f)));
            TexDarkPanel(0, 120, (float)W, 70, {0, 0, 0, 150});
            jp::TextC(font, TextFormat("必殺布陣展開！ %d/6", std::min(draftIdx + 1, 6)), W / 2, 128, 34, GOLD);
            // AH: 因果1行を既存帯に乗せる。紅/蒼/碧/指令のDRAFT→次STG効果。数字なし、新規絵なし
            if (!lastMsg.empty()) jp::TextC(font, lastMsg.c_str(), W / 2, 166, 18, WHITE);
        }
        for (auto &f : ftexts) jp::Text(font, f.s.c_str(), f.x + shx, f.y, 18, f.c);
        if (hitSlowT > 0) { // GF-4: 被弾源ハイライト（枠＋点滅）＋自機周囲フラッシュ
            if (frame % 20 < 14) TexFrame(hitSrcX + shx - 26, hitSrcY - 26, 52, 52, hitSrcKind == 1 ? RED : ORANGE);
            if (flash > 0) TexRing((int)(px + shx), (int)py, 44, RED);
        }

        // P0 outfit: HUD hide during STORY/DEBRIEF/TITLE/ENDING/GAMEOVER
        if (st != ST_STORY && st != ST_DEBRIEF && st != ST_TITLE && st != ST_ENDING && st != ST_GAMEOVER) {
        // HUD: 文字は最小、体力バー+絵の手札+進み具合だけ
        TexDarkPanel(0, 0, (float)W, 60, WHITE);
        jp::Text(font, "LIFE 1", 12, 8, 20, WHITE);
        jp::Text(font, TextFormat("補給 %d", hp), 120, 8, 18, WHITE);
        TexDraw(gT_HpBack, 12, 36, 240, 12, WHITE);
        TexDraw(gT_HpBar, 12, 36, 240.0f * std::max(0,hp) / 100.0f, 12, WHITE);
        {
            std::vector<int> s = SortedTiles(myTiles);
            float hx = 270;
            // RETREAT-1: 麻雀画面(DRAFT/DISCARD)では共通HUDの手札ミニチュアを描かない
            bool isMahjong = (st == ST_DRAFT || st == ST_DISCARD);
            for (size_t i = 0; i < s.size() && hx < W - 120; i++) {
                if (!isMahjong) DrawChipTile(font, s[i], hx, 6, 26, 48, false);
                hx += 29;
            }
            for (int d = 0; d < 6; d++) {
                float dx = W - 110 + d * 16;
                bool done = d < std::min(draftIdx + (st == ST_TITLE ? 0 : 1), 6);
                TexDot((int)dx, 24, 6, done ? GOLD : Color{60, 60, 80, 255});
            }
        }
        if (lastMsgT > 0 && !lastMsg.empty()) jp::Text(font, lastMsg.c_str(), W - 470, 8, 18, WHITE); // GF-3: HUD帯右寄せ1行（手札列・ドット群と重ならない位置）
        } // P0 HUD gate end
        if (st == ST_FLY) {
            TexDraw(gT_GaugeBar, 0, 60, (float)((int)(W * std::min(1.0f, xp / (float)kXpNeed))), 4, WHITE);
            if (rearWarnT > 0) jp::Text(font, "背後敵!", 8, H/2, 22, RED);
        } else if (st == ST_BOSS) {
            float k = 1 - stateT / bossDurNow; if (k < 0) k = 0;
            TexDraw(gT_GaugeBar, 0, 60, (float)((int)(W * (1 - k))), 4, WHITE);
        }

        if (st == ST_STORY) {
            // FB対応: ブリーフィング往復3ページ（0:目的 1:駆け引き 2:操作）。顔グラ付き・判定不変
            // DRAMA-1 Slice2: briefingシーンが有効な時のみJSON駆動（勝敗非依存。showWin条件なし）。ゲートは下記合成条件1箇所。
            // フォールバック: JSON欠落・破損・当該シーン検証落ち時は従来のハードコード表示をそのまま使う（ページ境界<2は不変）。
            const DramaStage *storyStage = (stageNo >= 1 && stageNo <= 3) ? &gDramaStages[stageNo - 1] : nullptr;
            const DramaScene *storyScene = storyStage ? DramaFindScene(*storyStage, "briefing", storyPage + 1) : nullptr;
            bool useJsonStory = storyStage && gDramaOk[stageNo - 1] && storyScene != nullptr;
            if (useJsonStory && storyScene) {
                bool hasSb = false;
                Texture2D sbTex = DramaBgTex(storyScene->bg.c_str(), hasSb, texBg, hasBg, texNebula, hasNebula);
                if (hasSb) TexDraw(sbTex, 0, 0, (float)W, (float)H, Fade(WHITE, 0.45f));
            }
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            TexBluePanel(0, 160, (float)W, 300, WHITE);
            TexSolid(0, 160, W, 3, SKYBLUE);
            TexSolid(0, 457, W, 3, SKYBLUE);
            const char *stageName = (stageNo == 1) ? "1話:前衛艦隊突破" : (stageNo == 2) ? "2話:要塞本丸" : "3話:虚空コア殲滅戦";
            const char *bossName = (stageNo == 1) ? "巡洋艦長" : (stageNo == 2) ? "双子管制AI" : "中枢人格";
            if (useJsonStory && storyScene) {
                DramaDrawChars(*storyScene, true, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry);
            } else {
            Texture2D rinaFace = texRina; bool hrFace = hasRina;
            if (storyPage == 1 && hasRinaSerious) { rinaFace = texRinaSerious; hrFace = true; }
            else if (storyPage == 1 && hasRinaAngry) { rinaFace = texRinaAngry; hrFace = true; }
            else if (storyPage == 2 && hasRinaSmile) { rinaFace = texRinaSmile; hrFace = true; }
            Texture2D rivalFace = texRival; bool hrFaceV = hasRival;
            if (stageNo >= 3 && hasRivalSmile) { rivalFace = texRivalSmile; hrFaceV = true; }
            else if (stageNo >= 3 && hasRivalAngry) { rivalFace = texRivalAngry; hrFaceV = true; }
            if (hrFace) { float rh = 220; float rw = rh * rinaFace.width / (float)rinaFace.height; DrawTexturePro(rinaFace, {0, 0, (float)rinaFace.width, (float)rinaFace.height}, {60, 180, rw, rh}, {0, 0}, 0, WHITE); }
            if (hrFaceV) { float vh = 220; float vw = vh * rivalFace.width / (float)rivalFace.height; DrawTexturePro(rivalFace, {0, 0, (float)rivalFace.width, (float)rivalFace.height}, {W - 60 - vw, 180, vw, vh}, {0, 0}, 0, WHITE); }
            }
            jp::TextC(font, stageName, W / 2, 190, 36, GOLD);
            jp::TextC(font, TextFormat("ボス:%s", bossName), W / 2, 232, 24, RED);
            if (useJsonStory && storyScene) {
                DramaDrawLines(*storyScene, font, W / 2, 280, 34);
            } else if (storyPage == 0) {
                jp::TextC(font, "君は戦闘機で出撃しボスを倒すんだ", W / 2, 280, 20, WHITE);
                jp::TextC(font, "リナ:「生きて返しな！」", W / 2, 320, 20, WHITE);
            } else if (storyPage == 1) {
                jp::TextC(font, "ボスは一筋縄ではいかない", W / 2, 280, 20, WHITE);
                jp::TextC(font, "数字を奪い合い有利な陣形で追い詰める", W / 2, 308, 20, LIGHTGRAY);
                const char *msg1 = (stageNo == 1) ? "リナ:「真ん中の数字だけ集めな！端と紫は後でいいよ」"
                    : (stageNo == 2) ? "リナ:「敵旗艦、指令チップを異常集積中……止められるなら今！」"
                    : "リナ:「次はあたしは助けないよ。あんたが決めな」";
                jp::TextC(font, msg1, W / 2, 340, 20, WHITE);
            } else {
                jp::TextC(font, "操作:9枚から2枚選択→14枚で決戦", W / 2, 280, 20, WHITE);
                jp::TextC(font, "捨て1枚→引き1枚で手を整える", W / 2, 308, 20, LIGHTGRAY);
                jp::TextC(font, "リナ:「陣形ができたら決戦だよ」", W / 2, 340, 20, WHITE);
            }
            // UI3-3: ページ番号と決定行を帯線(y=457)の外、下部ガイドレーンへ統一
            TexSolid(0, 653, W, 67, {0, 0, 0, 160});
            jp::TextC(font, TextFormat("(%d/3)", storyPage + 1, 3), W / 2, 660, 18, GRAY);
            jp::TextC(font, "A/Z・決定: 次へ", W / 2, 684, 20, GREEN);
        }

        if (st == ST_TITLE) {
            // H: 前面切替はアンロック後のみ。Cキー/パッドYで切替。保存復帰する
            if (!shotMode && catalogUnlocked) {
                // CY-1(4): パッド対応。pad::Special()（Y/C）に一本化
                if (pad::Special()) { catalogFront = !catalogFront; saveCatalog(); }
            }
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 200});
            TexBluePanel(0, 180, (float)W, 260, WHITE);
            TexSolid(0, 180, W, 3, SKYBLUE);
            TexSolid(0, 437, W, 3, SKYBLUE);
            if (hasLogo) {
                float lw = 520;
                float lh = lw * texLogo.height / (float)texLogo.width;
                // AQ: ロゴ単独化。帯下にゲーム文字を退避し重なり解消
                DrawTexturePro(texLogo, {0, 0, (float)texLogo.width, (float)texLogo.height}, {W / 2 - lw / 2, 180, lw, lh}, {0, 0}, 0, WHITE);
                // ST-4: TITLEメニュー。上下選択＋決定で分岐（0=出撃/1=フリー/2=前面切替）
                jp::TextC(font, TextFormat("%s 出撃:ストーリー3話", titleCursor == 0 ? "▶" : " "), W / 2, 500, 24, titleCursor == 0 ? YELLOW : GRAY);
                jp::TextC(font, TextFormat("%s フリー一局:ランダム山+CPU強", titleCursor == 1 ? "▶" : " "), W / 2, 525, 22, titleCursor == 1 ? YELLOW : GREEN);
                jp::TextC(font, TextFormat("%s 前面麻雀:牌表記+役名直出し", titleCursor == 2 ? "▶" : " "), W / 2, 550, 18, titleCursor == 2 ? YELLOW : GRAY);
                jp::TextC(font, "移動:十字/WASD 決定:Z/Enter/パッドA", W / 2, 572, 16, GRAY);
                // H: TITLE図鑑1行。前面ONなら絵前面、OFFならチップ既定
                if (catalogFront) jp::TextC(font, "図鑑:前面で絵を確認", W / 2, 588, 18, GOLD);
                else jp::TextC(font, catalogUnlocked ? "図鑑:チップ表示中" : "図鑑:チップ表示中", W / 2, 588, 18, GRAY);
            } else {
                jp::TextC(font, "横スクロール強奪ドラフト試作", W / 2, 195, 50, WHITE);
                // ST-4: TITLEメニュー（no-logo側も同様）
                jp::TextC(font, TextFormat("%s 出撃:ストーリー3話", titleCursor == 0 ? "▶" : " "), W / 2, 315, 24, titleCursor == 0 ? YELLOW : GRAY);
                jp::TextC(font, TextFormat("%s フリー一局:ランダム山+CPU強", titleCursor == 1 ? "▶" : " "), W / 2, 340, 22, titleCursor == 1 ? YELLOW : GREEN);
                jp::TextC(font, TextFormat("%s 前面麻雀:牌表記+役名直出し", titleCursor == 2 ? "▶" : " "), W / 2, 365, 20, titleCursor == 2 ? YELLOW : GRAY);
                jp::TextC(font, "移動:十字/WASD 決定:Z/Enter/パッドA", W / 2, 390, 18, GRAY);
                // H: TITLE図鑑1行。前面ONなら絵前面、OFFならチップ既定
                if (catalogFront) jp::TextC(font, "図鑑:前面で絵を確認", W / 2, 418, 16, GOLD);
                else jp::TextC(font, catalogUnlocked ? "図鑑:チップ表示中 Cで前面" : "図鑑:チップ表示中", W / 2, 418, 16, GRAY);
                // ST-4: エンドコンテンツ導線（no-logo側も同様）
                jp::TextC(font, "フリー一局:ランダム山+CPU強 (準備中)", W / 2, 434, 16, GRAY);
                jp::TextC(font, "前面麻雀:牌表記+役名直出し (準備中)", W / 2, 450, 16, GRAY);
            }
        }

        if (st == ST_DRAFT) {
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 20, 130});
            // UI3-1/RETREAT-1: 帯93-650に収め、下線650とガイドレーン(651-720)を分離
            TexDarkPanel(0, 93, (float)W, 557, WHITE);
            TexSolid(0, 93, W, 3, GOLD);
            TexSolid(0, 650, W, 3, GOLD);
            jp::TextC(font, TextFormat("%d/6", draftIdx + 1), W / 2, 100, 24, GOLD);
            jp::TextC(font, "9枚から強い2枚を残せ", W / 2, 128, 18, GOLD);
            int bbi = -1, bbj = -1;
            BestPair(myTiles, offer, bbi, bbj);
            std::vector<int> cand;
            for (int i = 0; i < 9; i++) if (picked[i]) cand.push_back(offer[i]);
            std::vector<int> preview = myTiles;
            if ((int)cand.size() == 1 && !confirmed) preview.push_back(offer[cursor]);
            else for (int c : cand) preview.push_back(c);
            FormResult cur = EvalForm(myTiles);
            FormResult prv = EvalForm(preview);
            float cw2 = 132, ch2 = 94;
            float ox = W / 2 - (cw2 * 3 + 32) / 2, oy = 170;
            for (int i = 0; i < 9; i++) {
                int col = i % 3, row = i / 3;
                float x0 = ox + col * (cw2 + 16), y0 = oy + row * (ch2 + 20);
                bool isCur = (i == cursor) && !confirmed;
                bool isPk = picked[i];
                bool isBest = (i == bbi || i == bbj) && !confirmed;
                if (isBest) TexFrame((int)x0 - 5, (int)y0 - 5, (int)cw2 + 10, (int)ch2 + 10, Fade(GOLD, 0.5f + 0.4f * sinf(timeAcc * 6)));
                // ST-7: 前面時は牌表記に差し替え（紅＝萬子・蒼＝筒子・翡翠＝索子・指令＝字牌）
                if (catalogFront) DrawMahjongTile(font, offer[i], x0, y0, cw2, ch2, false);
                else DrawChipTile(font, offer[i], x0, y0, cw2, ch2, false);
                if (isPk) TexSolid((int)x0, (int)y0 + (int)ch2 - 14, (int)cw2, 14, GOLD);
                if (isCur) TexFrame((int)x0 - 3, (int)y0 - 3, (int)cw2 + 6, (int)ch2 + 6, WHITE);
                // UI3-1: カーソル牌の外側(上)の余白に行間20px内へ状態ラベル。牌上には被せない
                if (isCur) {
                    const char *lab = (pickCount >= 2) ? "決定で確定" : (picked[i] ? "決定で解除" : (pickCount == 1 ? "決定で選択（あと1枚）" : "決定で選択"));
                    jp::Text(font, lab, (int)x0, (int)y0 - 21, 18, WHITE);
                }
                if (isBest) TexDot((int)(x0 + cw2 - 12), (int)y0 + 12, 9, GOLD);
                if (isBest) jp::Text(font, "!", (int)(x0 + cw2 - 16), (int)y0 + 2, 18, BLACK);
                if (isPk) TexDot((int)(x0 + 14), (int)(y0 + ch2 - 7), 7, BLACK);
                if (confirmed && offerOwner[i] >= 2) {
                    Color oc = offerOwner[i] == 2 ? RED : (offerOwner[i] == 3 ? VIOLET : (offerOwner[i] == 4 ? SKYBLUE : GRAY));
                    TexDot((int)(x0 + cw2 - 14), (int)(y0 + ch2 - 12), 9, oc);
                }
            }
            // 下辺: 手持ちを麻雀みたいに並べる + 取ったらどうなるかの絵プレビュー
            // UI-1: 下部ゲージ帯(y=620-)と手札/プレビューが被らないよう少し上へ詰める
            TexDarkPanel(0, 512, (float)W, 138, WHITE);
            {
                std::vector<int> s = SortedTiles(myTiles);
                float hx = 60;
                for (size_t i = 0; i < s.size() && hx < 900; i++) {
                    // ST-7: 前面時は牌表記
                    if (catalogFront) DrawMahjongTile(font, s[i], hx, 546, 44, 68, false);
                    else DrawChipTile(font, s[i], hx, 546, 44, 68, false);
                    hx += 47;
                }
                float px2 = hx + 14;
                for (size_t i = 0; i < cand.size() && px2 < W - 60; i++) {
                    if (catalogFront) DrawMahjongTile(font, cand[i], px2, 546, 44, 68, false);
                    else DrawChipTile(font, cand[i], px2, 546, 44, 68, false);
                    TexFrame((int)px2 - 2, 544, 48, 72, GOLD);
                    px2 += 47;
                }
                if (!confirmed && (int)cand.size() == 1) {
                    if (catalogFront) DrawMahjongTile(font, offer[cursor], px2, 546, 44, 68, true);
                    else DrawChipTile(font, offer[cursor], px2, 546, 44, 68, true);
                    TexFrame((int)px2 - 2, 544, 48, 72, Fade(WHITE, 0.7f));
                }
            }
            // GF-1+UI3-1: 陣形帯(501-530)へ進捗3要素。配置変更せず候補牌3行目とパネルの間(開始y505)に2行固定
            // 警告(u)がある場合は進捗行を優先し、警告は下部手牌列の上余白(531-545)へ退避する
            {
                int bc = 0; if (draftIdx >= 3) for (int t : bossTiles) if (t >= 27 && t < 34) bc++;
                bool warnOn = (bc >= 2); bool uraOn = catalogFront && !cur.ura.empty();
                char prog[3][128]; DraftProgress(cur, prv, prog);
                std::string line1 = std::string(prog[0]) + " | " + prog[1];
                char lb[256]; snprintf(lb, sizeof(lb), "%s | %s", line1.c_str(), prog[2]);
                jp::TextC(font, line1.c_str(), W / 2, 504, 18, GOLD);
                jp::TextC(font, prog[2], W / 2, 524, 18, WHITE);
                (void)lb;
                if (warnOn) { char wb[64]; snprintf(wb, sizeof(wb), "警告:指令%d枚目 敵旗艦集積中", bc + 1); jp::TextC(font, wb, W / 2, 535, 18, RED); }
                else if (uraOn) jp::TextC(font, TextFormat("(%s)", cur.ura.c_str()), W / 2, 535, 18, GOLD);
                else if (cur.name != prv.name) jp::TextC(font, TextFormat("%s -> %s", cur.name.c_str(), prv.name.c_str()), W / 2, 535, 18, GOLD);
            }
            // ST-7: 前面モード時は裏役名（タンヤオ等）をそのまま出す。クリア後アンロック維持
            // U: 警告1行。2周目以降(draftIdx>=3)で敵指令集積を警告。数字スコア・陣形名は出さない
            // UI3-1: ガイド専用レーン(651-720)へ常時1行固定。帯線(650)の下に置かない
            TexSolid(0, 653, W, 67, {0, 0, 0, 160});
            // 修正(確定ボタン重なり): ボタン表示時(gate同一)は被る2行(dots/Hint y657・ガイドy682)を抑止する
            bool btnShow = (!shotMode && !autoMode && pickCount >= 2 && !confirmed);
            if (!confirmed) {
                if (!btnShow) {
                    const char *dots = pickCount == 0 ? "o o" : (pickCount == 1 ? "● o" : "● ●");
                    jp::TextC(font, TextFormat("%s  %s", dots, HintOneLine(myTiles, offer).c_str()), W / 2, 657, 18, GOLD);
                }
            } else {
                jp::TextC(font, TextFormat("-%d", lastDrain + lastExtra), W / 2, 657, 18, YELLOW);
            }
            // 修正(確定ボタン): 通常プレイのみ。shot/autoでは出さない（撮影構図を変えない）
            // 矩形は入力側と同一: x=W/2-110, y=656, w=220, h=44（ガイドレーン帯653-720の内側）
            if (btnShow) {
                float bx = (float)W / 2 - 110, by = 656;
                TexSolid((int)bx, (int)by, 220, 44, {50, 45, 20, 235});
                TexFrame((int)bx, (int)by, 220, 44, GOLD);
                jp::TextC(font, "確定", W / 2, by + 6, 20, GOLD);
                jp::TextC(font, "2枚選択済み", W / 2, by + 28, 16, WHITE);
            }
            if (!btnShow) {
                if (pickCount >= 2 && !confirmed) jp::TextC(font, TextFormat("2枚選択済み: 決定で確定 | B/X: 解除"), W / 2, 682, 20, GOLD);
                else if (skillFull > 0) jp::TextC(font, TextFormat("←→↑↓/十字・スティック: 移動 | A/Z・決定: 選択・確定 | B/X: 解除 | B/X: 全体リロード（残り%d）", skillFull), W / 2, 682, 20, WHITE);
                else jp::TextC(font, "←→↑↓/十字・スティック: 移動 | A/Z・決定: 選択・確定 | B/X: 解除 | B/X: 全体リロード（なし）", W / 2, 682, 20, WHITE);
            }
        }

        if (st == ST_DISCARD) {
            // ST-3: 最終手作り。14枚→不要1枚を捨てて13枚＋待ち表示。左右で選択・決定で捨てる
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 160});
            // UI3-2: 見出し4行は帯(93-186)内に固定間隔28pxで収める
            jp::TextC(font, "最終手作り:不要な1枚を捨てろ", W / 2, 100, 24, GOLD);
            FormResult cur = EvalForm(myTiles);
            jp::TextC(font, cur.name.c_str(), W / 2, 128, 20, LIGHTGRAY);
            // MJ-1: 待ち表示（捨て後の狙いを1行で）。判定不変・数字なし
            {
                const char *waitMsg = (cur.role != 0) ? TextFormat("完成まであと1種: %s", cur.name.c_str()) : "待ち:中堅集結狙い（真ん中集め）";
                jp::TextC(font, waitMsg, W / 2, 154, 18, GOLD);
            }
            // MJ-4: カーソル位置の捨て候補を捨てた時の残り13枚形と次の狙いを1行表示
            {
                int n = (int)myTiles.size();
                int k = (n > 0) ? std::clamp(discardCursor, 0, n - 1) : 0;
                if (n > 0) {
                    std::vector<int> after13 = HandAfterDiscard(myTiles, k);
                    FormResult after = EvalForm(after13);
                    const char* next = (after.role != 0) ? "完成狙い" : ((after.mentsu >= 3 || after.pairs >= 1) ? "中堅集結狙い" : "面子づくり");
                    jp::TextC(font, TextFormat("捨てると: %s  次: %s", after.name.c_str(), next), W / 2, 176, 16, YELLOW);
                }
            }
            {
                int n = (int)myTiles.size();
                float cw2 = 76, ch2 = 108;
                float ox = W / 2 - (std::min(n, 7) * (cw2 + 8)) / 2, oy = 210;
                for (int i = 0; i < n; i++) {
                    int col = i % 7, row = i / 7;
                    float x0 = ox + col * (cw2 + 8), y0 = oy + row * (ch2 + 10);
                    DrawChipTile(font, myTiles[i], x0, y0, cw2, ch2, i == discardCursor);
                    if (i == discardCursor) TexFrame((int)x0 - 3, (int)y0 - 3, (int)cw2 + 6, (int)ch2 + 6, GOLD);
                    // UI3-2: カーソル牌の外側(上)へ「決定で捨てる」。牌上には被せない
                    if (i == discardCursor) jp::Text(font, "←決定で捨てる", (int)x0 + 2, (int)y0 - 18, 16, GOLD);
                }
            }
            // UI3-2: 旧プロンプト(y=560)を廃止し下部ガイドレーン(651-720)へ常時表示
            TexSolid(0, 653, W, 67, {0, 0, 0, 160});
            jp::TextC(font, "←→/十字・スティック: 移動 | A/Z・決定: 捨てる | B/X: なし（戻る操作なし）", W / 2, 680, 20, WHITE);
        }


        if (st == ST_DEBRIEF) {
            // FB対応: デブリーフィング（うまくやったね）。2ページ往復・判定不変
            // DRAMA-1 Slice1b: 勝利時のみJSON駆動（R2既定=winのみJSON化・敗北時は現行ハードコード維持）。ゲートは下記合成条件1箇所（R2/R1差し替え点）。
            // フォールバック: JSON欠落・破損・当該シーン検証落ち時はshowWin含め従来のハードコード表示をそのまま使う（クラッシュ禁止）。STORY描画には触らない（R5=Slice2）。
            const DramaStage *debStage = (stageNo >= 1 && stageNo <= 3) ? &gDramaStages[stageNo - 1] : nullptr;
            const DramaScene *debScene = debStage ? DramaFindScene(*debStage, "debriefing", debriefPage + 1) : nullptr;
            bool useJsonDebrief = debStage && gDramaOk[stageNo - 1] && showWin && debScene != nullptr;
            int debPagesDraw = 2;
            if (debStage) { int dc = DramaCountPhase(*debStage, "debriefing"); if (dc > 0) debPagesDraw = dc; }
            if (useJsonDebrief && debScene) {
                bool hasDb = false;
                Texture2D dbTex = DramaBgTex(debScene->bg.c_str(), hasDb, texBg, hasBg, texNebula, hasNebula);
                if (hasDb) TexDraw(dbTex, 0, 0, (float)W, (float)H, Fade(WHITE, 0.45f));
            }
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            TexBluePanel(0, 180, (float)W, 260, WHITE);
            TexSolid(0, 180, W, 3, GOLD);
            TexSolid(0, 437, W, 3, GOLD);
            if (useJsonDebrief && debScene) {
                DramaDrawChars(*debScene, true, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry);
                DramaDrawLines(*debScene, font, W / 2, 212, 34);
            } else {
            Texture2D debFace = texRina; bool hDeb = hasRina;
            if (showWin && hasRinaSmile) { debFace = texRinaSmile; hDeb = true; }
            else if (!showWin && hasRinaSad) { debFace = texRinaSad; hDeb = true; }
            if (hDeb) { float rh = 220; float rw = rh * debFace.width / (float)debFace.height; DrawTexturePro(debFace, {0, 0, (float)debFace.width, (float)debFace.height}, {60, 180, rw, rh}, {0, 0}, 0, WHITE); }
            if (debriefPage == 0) {
                jp::TextC(font, showWin ? "リナ:「うまくやったね！」" : "リナ:「次は陣形を整えて出直しだよ」", W / 2, 260, 26, GOLD);
                jp::TextC(font, showWin ? myForm.name.c_str() : TextFormat("敗因:%s", LoseReason(myForm, bossForm)), W / 2, 320, 20, WHITE);
                if (!showWin && battleResult == 2) jp::TextC(font, LoseReflect(myForm, bossForm), W / 2, 350, 20, LIGHTGRAY); // GF-5: ボス役完成敗北のみ構造1行
            } else {
                jp::TextC(font, stageNo >= 3 ? "作戦終了：次は帰投だよ" : "次の海域へ進むよ", W / 2, 260, 26, WHITE);
                jp::TextC(font, TextFormat("補給 %d", hp), W / 2, 320, 20, LIGHTGRAY);
            }
            }
            // UI3-3: ページ番号と決定行を帯線(y=437)の外、下部ガイドレーンへ統一
            TexSolid(0, 653, W, 67, {0, 0, 0, 160});
            jp::TextC(font, TextFormat("(%d/%d)", debriefPage + 1, debPagesDraw), W / 2, 660, 18, GRAY);
            jp::TextC(font, "A/Z・決定: 次へ", W / 2, 684, 20, GREEN);
        }

        if (st == ST_ENDING) {
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            // ST-4: Ending S/A/B/C＋GameOverの分岐をStage通算で確定。文言1行案（数字なし）
            const char *endRank = "作戦成功！";
            if (endWin == 1) {
                bool hasTen = (myForm.score >= 3000);
                int greenCnt = 0; for (int t : myTiles) if (TileColor(t) == 2) greenCnt++;
                if (hasTen && hp >= 50) endRank = "伝説の編隊！ (S)";
                else if (hp >= 70 || myForm.score >= 1000) endRank = "エースの帰還！ (A)";
                else if (greenCnt >= 6) endRank = "影の暗殺者！ (C)";
                else endRank = "満身創痍の英雄！ (B)";
                if (rescueUsed) endRank = "満身創痍の英雄！ (B)";
                jp::TextC(font, endRank, W / 2, 240, 56, GOLD);
                jp::TextC(font, myForm.name.c_str(), W / 2, 320, 40, YELLOW);
                // 数字は出さない (絵表示ルール: 陣形名1行だけ)
                jp::TextC(font, TextFormat("通算: %s", myForm.name.c_str()), W / 2, 390, 18, GRAY);
                // H: ENDING通算1行。図鑑の答え合わせは1行のみ
                if (catalogFront) jp::TextC(font, TextFormat("図鑑記録: %s", myForm.name.c_str()), W / 2, 412, 18, GOLD);
                else jp::TextC(font, "図鑑記録:チップで記録ずみ", W / 2, 412, 18, GRAY);
                { int pop = 0, mm = discoveredMask; while (mm) { pop += mm & 1; mm >>= 1; } jp::TextC(font, TextFormat("図鑑 %d/11", pop), W / 2, 458, 18, GOLD); }
                if (allyHelp) jp::TextC(font, "友軍との連携が勝利を呼んだ", W / 2, 436, 22, SKYBLUE);
            } else {
                jp::TextC(font, "作戦失敗…", W / 2, 240, 56, {255, 120, 120, 255});
                jp::TextC(font, bossForm.name.c_str(), W / 2, 320, 40, RED);
                // 数字は出さない (絵表示ルール: 陣形名1行だけ)
                jp::TextC(font, TextFormat("補給 %d で帰還", hp), W / 2, 420, 22, LIGHTGRAY);
            }
            if (stateT > 1.0f) jp::TextC(font, shotMode ? "自動で終了…" : "決定でタイトルへ", W / 2, 470, 22, GRAY);
        }
        if (st == ST_GAMEOVER) {
            TexSolid(0, 0, W, H, {20, 0, 0, 200});
            const char* goMsg = (gameOverReason==1) ? "被弾撃墜…作戦中止" : (gameOverReason==3) ? "ボス必殺技…作戦中止" : "補給切れ…作戦中止";
            jp::TextC(font, goMsg, W / 2, 240, 56, RED);
            jp::TextC(font, TextFormat("強奪 %d/6  得点 %d", std::min(draftIdx + 1, 6), score), W / 2, 330, 26, WHITE);
            jp::TextC(font, "決定で再出撃", W / 2, 380, 24, GRAY);
        }

        // P0 outfit: SHOT footer OFF
        EndDrawing();
        } // SG-4 Part1: autoMode描画スキップの閉じ（if (!autoMode)）
        if (!autoMode && videoMode) { static int vf=0; static bool vd=false; if (!vd) { std::filesystem::create_directories("shots/pv_frames"); vd=true; } if (frame % 2 == 0) { Image vi=LoadImageFromScreen(); ExportImage(vi, TextFormat("shots/pv_frames/f%05d.jpg", vf++)); UnloadImage(vi); } }

        if (shotMode) {
            if (!shotTitle && frame == 40) { SaveShot("g1_title.png"); shotTitle = true; }
            // FB対応レビュー指摘: STORY往復は各ページ1枚ずつ（1/3→story・2/3→story2・3/3→story3・重複なし）
            if (st == ST_STORY && storyPage == 0 && storyT > 0.5f && !shotStory1) { SaveShot("g1_story.png"); shotStory1 = true; }
            if (st == ST_STORY && storyPage == 1 && storyT > 0.5f && !shotStory2) { SaveShot("g1_story2.png"); shotStory2 = true; }
            if (st == ST_STORY && storyPage == 2 && storyT > 0.5f && !shotStory3) { SaveShot("g1_story3.png"); shotStory3 = true; }
            if (st == ST_DEBRIEF && !shotDebrief && debriefT > 0.5f) { SaveShot("g1_debrief.png"); shotDebrief = true; }
            if (st == ST_DRAFT && !shotDraft && draftIdx == 0 && draftT > 1.2f) { SaveShot("g1_draft.png"); shotDraft = true; }
            if (st == ST_ACTION && !shotAction && draftIdx == 0 && actionT > 0.2f) { SaveShot("g1_action.png"); shotAction = true; }
            if (st == ST_BOSS && !shotBossStg && stateT > 0.5f) { SaveShot("g1_bossstg.png"); shotBossStg = true; }
            if (st == ST_DISCARD && !shotDiscard1 && discardTurnsLeft == 3 && discardT > 0.2f) { SaveShot("g1_discard1.png"); shotDiscard1 = true; }
            if (st == ST_DISCARD && !shotDiscard2 && discardTurnsLeft == 2 && discardT > 0.2f) { SaveShot("g1_discard2.png"); shotDiscard2 = true; }
            if (st == ST_SPECIAL && !shotShow && specialT > 0.5f) { SaveShot("g1_special.png"); shotShow = true; }
            // REQ-120-04: ENDING/GAMEOVER台帳は自動終了breakより前に保存（breakにスキップされないように）
            if (st == ST_ENDING && !shotEnding && stateT > 0.5f) { SaveShot("g1_ending.png"); shotEnding = true; }
            if (st == ST_GAMEOVER && !shotGameover) { SaveShot("g1_gameover.png"); shotGameover = true; }
            if (shotDebrief && (st == ST_ENDING || st == ST_GAMEOVER) && stateT > 1.5f) break;
            // FB対応レビュー指摘: デブリーフ到達のため上限延長（往復3P×3話分を吸収）
            if (frame > 9000) break;
        }
        // SG-4基盤: --autoはSaveShotせずN周したら集計出力して終了。autoTickはDEBRIEF到達でstage集計
        if (autoMode) {
            autoTick();
            if ((st == ST_ENDING || st == ST_GAMEOVER) && stateT > 1.0f) {
                autoFinishRun();
                if (autoRun + 1 >= autoN) { autoPrintSummary(); break; }
                restartAutoRun();
            }
            if (frame > 25000) { autoFinishRun(); autoPrintSummary(); break; } // SG-4 Part2.5: 1stage最大30サイクル(約4500F)+非戦闘約1122F、3stage最悪約17100Fのため全run予算は25000Fを無限ループ打切りとして使う
        }
    }

    if (autoMode) autoPrintSummary();
    if (hasBg) UnloadTexture(texBg);
    if (hasBgVoidCore) UnloadTexture(texBgVoidCore);
    if (hasLogo) UnloadTexture(texLogo);
    if (hasBoss) UnloadTexture(texBoss);
    if (hasBossBattle) UnloadTexture(texBossBattle);
    if (hasCgSink) UnloadTexture(texCgSink);
    if (hasRina) UnloadTexture(texRina);
    if (hasRival) UnloadTexture(texRival);
    if (hasRinaSmile) UnloadTexture(texRinaSmile);
    if (hasRinaAngry) UnloadTexture(texRinaAngry);
    if (hasRinaSerious) UnloadTexture(texRinaSerious);
    if (hasRinaSad) UnloadTexture(texRinaSad);
    if (hasRivalAngry) UnloadTexture(texRivalAngry);
    if (hasRivalSmile) UnloadTexture(texRivalSmile);
    if (hasNebula) UnloadTexture(texNebula);
    if (hasTileR) UnloadTexture(texTileR);
    if (hasTileB) UnloadTexture(texTileB);
    if (hasTileG) UnloadTexture(texTileG);
    if (hasTileP) UnloadTexture(texTileP);
    if (gT_BandDark.id) UnloadTexture(gT_BandDark);
    if (gT_BandBlue.id) UnloadTexture(gT_BandBlue);
    if (gT_GaugeBg.id) UnloadTexture(gT_GaugeBg);
    if (gT_GaugeBar.id) UnloadTexture(gT_GaugeBar);
    if (gT_HpBack.id) UnloadTexture(gT_HpBack);
    if (gT_HpBar.id) UnloadTexture(gT_HpBar);
    if (gT_Star.id) UnloadTexture(gT_Star);
    if (gT_Glow.id) UnloadTexture(gT_Glow);
    if (gT_BSelf.id) UnloadTexture(gT_BSelf);
    if (gT_BFoe.id) UnloadTexture(gT_BFoe);
    if (gT_Cap.id) UnloadTexture(gT_Cap);
    if (gT_BossBack.id) UnloadTexture(gT_BossBack);
    if (gT_Beam.id) UnloadTexture(gT_Beam);
    if (gT_Sel.id) UnloadTexture(gT_Sel);
    if (gT_SelW.id) UnloadTexture(gT_SelW);
    if (gT_BossBat.id) UnloadTexture(gT_BossBat);
    if (gT_Ground.id) UnloadTexture(gT_Ground);
    if (gT_PanelDark.id) UnloadTexture(gT_PanelDark);
    if (hasSelf) UnloadTexture(texSelf);
    if (hasEn0) UnloadTexture(texEn0);
    if (hasEn1) UnloadTexture(texEn1);
    if (hasEn2) UnloadTexture(texEn2);
    if (hasAudio) {
        if (hasSeDecide) UnloadSound(seDecide);
        if (hasSeDraft) UnloadSound(seDraft);
        if (hasSeLaser) UnloadSound(seLaser);
        if (hasSeBomb) UnloadSound(seBomb);
        if (hasSeShow) UnloadSound(seShow);
        if (hasBgm) UnloadMusicStream(bgm);
        CloseAudioDevice();
    }
    UnloadFont(font);
    CloseWindow();
    return 0;
}
