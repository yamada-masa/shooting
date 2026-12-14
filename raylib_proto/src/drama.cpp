#include "drama.hpp"
#include "jp.hpp"
#include "raylib.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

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
DramaAssets gDramaAssets;
DramaStage gDramaStages[3];
bool gDramaOk[3] = {false, false, false};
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
    const std::string exe = jp::ExeDir();
    // exe相対候補(配布形態): exe/drama/ < exe/../docs/drama/ < exe/../drama/ < exe/<cand> < exe/../<cand> < CWD相対。exeフォルダ直下に drama/ を置けば読める
    for (int i = 0; i < n; i++) {
        if (!exe.empty()) {
            const char *base = strrchr(cands[i], '/');
            const char *fname = base ? base + 1 : cands[i];
            const char *edirs[] = {"drama/", "../docs/drama/", "../drama/", "", "../"};
            for (int e = 0; e < 5; e++) {
                std::string ep = exe + "/" + edirs[e] + fname;
                if (FileExists((char *)ep.c_str())) { char *t = LoadFileText(ep.c_str()); if (t) return t; }
            }
        }
        if (!FileExists((char *)cands[i])) continue;
        char *t = LoadFileText(cands[i]);
        if (t) return t;
    }
    return nullptr;
}
bool LoadDramaAssets(DramaAssets &out) {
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
bool LoadDramaStage(int no, DramaStage &out) {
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
const DramaScene *DramaFindScene(const DramaStage &st, const char *phase, int index1based) {
    for (auto &sc : st.scenes) {
        if (sc.dropped) continue;
        if (sc.phase == phase && sc.index == index1based) return &sc;
    }
    return nullptr;
}
int DramaCountPhase(const DramaStage &st, const char *phase) {
    int c = 0;
    for (auto &sc : st.scenes) if (!sc.dropped && sc.phase == phase) c++;
    return c;
}
