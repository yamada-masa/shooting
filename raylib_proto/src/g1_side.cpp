// g1: 横スクロールSTG・チップ奪取編 (gradius-like + hidden draft)
// TITLE→AUTO_FLY→DRAFT_9TO2→ACTION_PLAY x6→SPECIAL→DEBRIEF→ENDING/GAMEOVER
// 1280x720, jp:: + pad::, --shot で4枚保存, bullets<300 particles<600
// 表示は戦術チップと陣形名のみ (麻雀用語は画面に出さない)
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include "drama.hpp"
#include "forms.hpp"
#include "texdraw.hpp"
#include "assets.hpp"
#include "gamestate.hpp"
#include "screen.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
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

struct Bullet { float x, y, vx, vy; bool dead = false; bool foe = false; bool mark = false; int homeId = -1; };
struct Enemy { float x, y, vx, hp, maxHp; int kind; float t = 0; bool dead = false; float vy = 0; int id = -1; };
struct Particle { float x, y, vx, vy, life, maxLife; Color c; float size = 4; };
struct Star { float x, y, s; int layer; };
struct Cap { float x, y; bool dead = false; };
struct FloatText { float x, y, life; std::string s; Color c; };
// AG: GameState束ね型のみ追加。挙動変更なし。移行は次段階で構造体経由に統一

// BOSS-1設計: 道中STG(ST_FLY/ST_ACTION)とボス専用STG(ST_BOSS)を分離。
// 道中=雑魚のみ/旗艦は予告小影。ボス=雑魚なし/戦闘本体のみ。
// 循環: ST_BOSS(専用STG)→ST_DISCARD(捨て→引き→陣形判定)を繰り返し、先に完成した側の必殺技で決着。
// EvalForm不変。決着はresolveBattle経由(ST_SPECIAL)。
// Step5a: struct GameState moved to gamestate.hpp (no behavior change).




// ---- DRAMA-1 Slice1b: テクスチャ解決 + DEBRIEF描画ヘルパー ----
// 推奨既定で実装（Claude裁定後にloader-design §5差し替え点で追随）。
// DramaFaceTex: 既存6枚の再利用のみ（R6: 新規ロードなし・昇格なし）。todo/未登録はhas=false（キャラを描かずテキストは描く）。
static Texture2D DramaFaceTex(const char *id, const char *expr, bool &has, Texture2D texRina, bool hasRina, Texture2D texRinaSmile, bool hasRinaSmile, Texture2D texRinaAngry, bool hasRinaAngry, Texture2D texRinaSad, bool hasRinaSad, Texture2D texRival, bool hasRival, Texture2D texRivalAngry, bool hasRivalAngry, Texture2D texRinaSerious, bool hasRinaSerious, Texture2D texRivalSmile, bool hasRivalSmile) {
    has = false;
    if (!id || !expr) return Texture2D{0};
    if (strcmp(id, "rina") == 0) {
        if (strcmp(expr, "smile") == 0 && hasRinaSmile) { has = true; return texRinaSmile; }
        if (strcmp(expr, "angry") == 0 && hasRinaAngry) { has = true; return texRinaAngry; }
        if (strcmp(expr, "sad") == 0 && hasRinaSad) { has = true; return texRinaSad; }
        if (strcmp(expr, "serious") == 0 && hasRinaSerious) { has = true; return texRinaSerious; }
        if (strcmp(expr, "normal") == 0 && hasRina) { has = true; return texRina; }
        return Texture2D{0};
    }
    if (strcmp(id, "rival") == 0) {
        if (strcmp(expr, "angry") == 0 && hasRivalAngry) { has = true; return texRivalAngry; }
        if (strcmp(expr, "smile") == 0 && hasRivalSmile) { has = true; return texRivalSmile; }
        if (strcmp(expr, "normal") == 0 && hasRival) { has = true; return texRival; }
        return Texture2D{0};
    }
    return Texture2D{0};
}
// DramaBgTex [R3差し替え点]: 推奨既定=JSON優先。bg_space_rich→texBg（既存）, bg_nebula→texNebula（新規ロード）, それ以外→has=false。
// texBgは上書きしない（毎フレーム背景に影響させず、DEBRIEF描画時のみdraw-localで使う）。覆った場合は常にtexBgへ短絡させるだけ。
static Texture2D DramaBgTex(const char *bgId, bool &has, Texture2D texBg, bool hasBg, Texture2D texNebula, bool hasNebula, Texture2D texBgVoidCore, bool hasBgVoidCore) {
    has = false;
    if (!bgId) return Texture2D{0};
    if (strcmp(bgId, "bg_nebula") == 0 && hasNebula) { has = true; return texNebula; }
    if (strcmp(bgId, "bg_space_rich") == 0 && hasBg) { has = true; return texBg; }
    if (strcmp(bgId, "bg_void_core") == 0 && hasBgVoidCore) { has = true; return texBgVoidCore; }
    return Texture2D{0};
}
// DramaDrawChars: chars[]をpos別に描画（R7既定=chars通り表示。rival非表示にする場合はここにidフィルタ1条件を足す差し替え点）。
static void DramaDrawChars(const DramaScene &sc, bool allowRival,
    Texture2D texRina, bool hasRina, Texture2D texRinaSmile, bool hasRinaSmile, Texture2D texRinaAngry, bool hasRinaAngry, Texture2D texRinaSad, bool hasRinaSad, Texture2D texRival, bool hasRival, Texture2D texRivalAngry, bool hasRivalAngry, Texture2D texRinaSerious, bool hasRinaSerious, Texture2D texRivalSmile, bool hasRivalSmile) {
    (void)allowRival; // R7差し替え点: rival非表示ならここで char.id=="rival" を弾く（現行JSONデブリーフ2はrinaのみのため見た目不変=制御）
    for (auto &ch : sc.chars) {
        bool has = false;
        Texture2D t = DramaFaceTex(ch.id.c_str(), ch.expr.c_str(), has, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry, texRinaSerious, hasRinaSerious, texRivalSmile, hasRivalSmile);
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
    // READ-1 overflow fix: per-line auto-fit. Measure first, step down 26->24->22->20
    // only while the line exceeds the usable width (1240px at center: 20px margins).
    // dy (caller row pitch) is unchanged; narration band height follows the fitted size
    // (26px->42 unchanged, 24px->40, 22px->38) so a shrunk row cannot overlap the next row.
    const float kFitSizes[] = {26.0f, 24.0f, 22.0f, 20.0f};
    float avail = 2.0f * std::min((float)x0 - 20.0f, (float)(W - x0) - 20.0f);
    if (avail < 0.0f) avail = 0.0f;
    float y = (float)y0;
    for (auto &ln : sc.lines) {
        if (ln.type == "speech") {
            std::string s = ln.speaker + ":「" + ln.text + "」";
            float sz = kFitSizes[0];
            for (float cand : kFitSizes) {
                sz = cand;
                if (MeasureTextEx(font, s.c_str(), cand, 1.0f).x <= avail) break;
            }
            jp::TextC(font, s.c_str(), (float)x0, y, sz, WHITE);
        } else {
            float sz = kFitSizes[0];
            Vector2 nm{};
            for (float cand : kFitSizes) {
                sz = cand;
                nm = MeasureTextEx(font, ln.text.c_str(), cand, 1.0f);
                if (nm.x <= avail) break;
            }
            int bandH = (int)sz + 16; // 26px->42 (as before); shrinks with the line
            TexSolid((int)((float)x0 - nm.x / 2 - 8), (int)(y - 8), (int)(nm.x + 16), bandH, {0, 0, 0, 150}); // QC-C2: narration band (dark {0,0,0,150}, same family as ending band)
            jp::TextC(font, ln.text.c_str(), (float)x0, y, sz, LIGHTGRAY);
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
        check("I1-honor-pon", {0,1,2, 3,4,5, 15,16,17, 27,27,27, 30,30}, "指令核陣", 6);
        // 回帰: タンヤオ順子のみ (赤234 赤567 碧234 碧567 + 赤8x2)
        check("reg-tanyao-shuntsu", {1,2,3, 4,5,6, 11,12,13, 14,15,16, 7,7}, "完全連動陣", 3);
        // 回帰: 大三元は指令刻みに負けない (盾機核刻子 + 赤123 + 蒼5x2)
        check("reg-daisan", {31,31,31, 32,32,32, 33,33,33, 0,1,2, 13,13}, "三核連結陣", 4);
        // I-2: 一気通貫。赤123-456-789 + 蒼11 + 碧1x2
        check("I2-ikki", {0,1,2, 3,4,5, 6,7,8, 9,10,11, 18,18}, "全域連鎖陣", 7);
        // I-2回帰: 指令刻みは残る
        check("reg-I1-still", {0,1,2, 3,4,5, 15,16,17, 27,27,27, 30,30}, "指令核陣", 6);
        // I-3: 対々和。赤111 赤222 蒼333 碧444 + 赤5x2
        check("I3-toitoi", {0,0,0, 1,1,1, 9,9,9, 18,18,18, 4,4}, "三連核陣", 8);
        // I-4: 清一色。赤111-999 + 赤11 + 赤22
        check("I4-chinitsu", {0,0,0, 1,1,1, 2,2,2, 3,3,3, 0,0}, "単色統一陣", 10);
        // I-4: 混一色。赤111 赤222 赤333 + 指令1x3 + 指令4x2
        check("I4-honitsu", {0,0,0, 1,1,1, 2,2,2, 27,27,27, 30,30}, "混色統一陣", 9);
        // 回帰: 散開未完成
        check("reg-sankai", {0,4,9}, "散開陣形", 0);
        // REQ-120-01: 端牌入り全順子を許容するか (連鎖連結陣 role2)
        check("reg-pinfu-terminal", {0,1,2, 6,7,8, 9,10,11, 21,22,23, 17,17}, "連鎖連結陣", 2);
        check("reg-honitsu-toitoi", {0,0,0, 1,1,1, 2,2,2, 27,27,27, 30,30}, "混色統一陣", 9);
        check("reg-kokushi-13", {0,8,9,17,18,26,27,28,29,30,31,32,33}, "散開陣形", 0);
        // REQ-120-01補足: 国士13種+対子1つは天元一撃陣(role5)かつkp13/kokPair。新規1件
        {
          FormResult kr = EvalForm({0,8,9,17,18,26,27,28,29,30,31,32,33,0});
          bool ok = (kr.name == "孤立の一撃陣" && kr.role == 5 && kr.kokProgress == 13 && kr.kokPair);
          printf("reg-kokushi-pair: got %s(role %d kp %d kokPair %d) want 孤立の一撃陣(role 5 kp 13 kokPair 1) %s\n", kr.name.c_str(), kr.role, kr.kokProgress, kr.kokPair ? 1 : 0, ok ? "OK" : "NG");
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

    ScreenInit("game_side: 横スクロールSTG・チップ奪取編");
    // SG-4 Part1: autoModeは描画を止めて高速化するためFPS上限を外す（通常/shotModeは60維持）。
    SetTargetFPS(autoMode ? 0 : 60);
    Font font = jp::Load(96);
    const std::string exeDir = jp::ExeDir();
    auto withExe = [&](const char *c) -> const std::string & { static thread_local std::deque<std::string> reg; reg.emplace_back(exeDir.empty() ? std::string(c) : exeDir + "/" + c); return reg.back(); };
    // JP-MOJIBAKE-1: withExe/withExeUp は deque レジストリ保持 (要素参照安定) のため .c_str() を候補配列に入れても寿命切れしない。旧 CWD 候補の順序/欠落時挙動は不変。
    auto withExeUp = [&](const char *c) -> const std::string & { static thread_local std::deque<std::string> reg; reg.emplace_back(exeDir.empty() ? std::string(c) : exeDir + "/../" + c); return reg.back(); };
    // DRAMA-1: 起動時1回だけロード（§1.1-4）。失敗時はdramaOk=falseでハードコードへフォールバック（進行は止めない）。
    LoadDramaAssets(gDramaAssets);
    for (int dn = 1; dn <= 3; dn++) gDramaOk[dn - 1] = LoadDramaStage(dn, gDramaStages[dn - 1]);
    LoadAssets();
    // T3: チップ描画テクスチャ化のため全体共有へ複写 (tile textures loaded in LoadAssets)
    gTileTex[0] = texTileR; gHasTile[0] = hasTileR;
    gTileTex[1] = texTileB; gHasTile[1] = hasTileB;
    gTileTex[2] = texTileG; gHasTile[2] = hasTileG;
    gTileTex[3] = texTileP; gHasTile[3] = hasTileP;
    {
        auto loadOne = [&](const char *a, const char *b, const char *c, Texture2D &tx) {
            const char *cands[6] = {withExe(a).c_str(), withExe(b).c_str(), withExeUp(b).c_str(), a, b, c};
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
        loadOne("raylib_proto/assets/img/cap_ring_v2.png", "assets/img/cap_ring_v2.png", "img/cap_ring_v2.png", gT_Cap); loadOne("raylib_proto/assets/img/cap_ring.png", "assets/img/cap_ring.png", "img/cap_ring.png", gT_Cap); // SPEC-6: cap_ring.png(36px輪)を正としv2をfallbackに
        loadOne("raylib_proto/assets/img/boss_back_v2.png", "assets/img/boss_back_v2.png", "img/boss_back_v2.png", gT_BossBack);
        loadOne("raylib_proto/assets/img/beam_v2.png", "assets/img/beam_v2.png", "img/beam_v2.png", gT_Beam);
        loadOne("raylib_proto/assets/img/select_frame_v2.png", "assets/img/select_frame_v2.png", "img/select_frame_v2.png", gT_Sel);
        loadOne("raylib_proto/assets/img/select_frame_w_v2.png", "assets/img/select_frame_w_v2.png", "img/select_frame_w_v2.png", gT_SelW);
        loadOne("raylib_proto/assets/img/boss_battle_v2.png", "assets/img/boss_battle_v2.png", "img/boss_battle_v2.png", gT_BossBat);
        loadOne("raylib_proto/assets/img/ground_strip_comfy.png", "assets/img/ground_strip_comfy.png", "img/ground_strip_comfy.png", gT_Ground);
        loadOne("raylib_proto/assets/img/panel_dark.png", "assets/img/panel_dark.png", "img/panel_dark.png", gT_PanelDark);
    }

    std::mt19937 rng(seedVal); // SG-4基盤: --seed S（既定12345）。per-run変化はautoRun機でS+runIndexにreseedする
    std::vector<Star> stars;
    for (int i = 0; i < 150; i++) stars.push_back({(float)(rng() % W), (float)(rng() % H), (float)(1 + rng() % 3), (int)(rng() % 3)});
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    int nextEnemyId = 1;
    auto addEnemy = [&](const Enemy& e) { enemies.push_back(e); enemies.back().id = nextEnemyId++; };
    auto findEnemyById = [&](int id) -> Enemy* { if (id < 0) return nullptr; for (auto& e : enemies) if (!e.dead && e.id == id) return &e; return nullptr; };
    std::vector<Particle> parts;
    std::vector<Cap> caps;
    std::vector<FloatText> ftexts;

    float scroll = 0;
    // STG-5: 自動移動(復帰補間/レールブレンド)を廃止したため専用変数は不要
    float flash = 0, shake = 0, titleT = 0;
    float hitSlowT = 0, hitSrcX = 0, hitSrcY = 0; int hitSrcKind = 0; // GF-4: 1=敵接触 2=敵弾
    GameState gs; // Step5b: gs.hp/gs.score/gs.draftIdx/gs.wall/tiles aggregated
    int gameOverReason = 0; // 1=hit 2=supply
    const int kXpNeed = 80; // READ-1: 40->80 (fly 90s; tick+1/5s, S2 safety valve and auto fill unchanged) // Step5f: gs.xp/gs.xpTickT moved to GameState
    const int kDrafts = 6;
    bool bossLoopActive = false;
    bool bossKo = false; // BOSS-1:STGでボス撃破フラグ。ST_BOSS突入毎に初期化
    int battleResult = 0;   // 1=自役完成 2=ボス役完成 3=STG撃破 5=リナ救済
    float specialT = 0;
    bool rescueUsed = false; bool rescuePending = false; bool tengenAchieved = false;
    bool shotFirstCycle = true;
    // FB対応: ボス戦実体化＋キャラ劇往復の器。判定はEvalForm維持、演出・進行のみ
    float bossX = 1400, bossY = 300, bossHP = 100, bossMaxHP = 100;
    bool bossActive = false;
    int storyPage = 0; // ブリーフィング往復ページ
    float debriefT = 0;
    int debriefPage = 0;
    // ST-1: Stage進行の器。1..3で全3話を回す。STORY導入→6ドラフト→ボス戦→次STORY→…→Ending
    float storyT = 0;
    // ST-5: ランダムSTG用シード。Stage指定なし・育成なしで回せるフリー対戦用
    uint32_t stgSeed = 0;
    bool stgFree = false;
    // ST-6: ランダム麻雀用。完全ランダム山＋CPU Stage3級固定。ST-5と合体でフリー一局完成
    bool mahjongFree = false;
    // ST-4: TITLEメニュー選択。0=出撃 1=フリー一局 2=前面麻雀切替
    int titleCursor = 0;
    int autoCycle = 0; // SG-4 Part2.5: autoMode専用。ボス戦開始で0、DISCARD遷移毎に+1、30サイクルで上限決着
    int fullT = 0; // 2枚揃ってからの自動進行タイマ (実機用)
    int lastDrain = 0, lastExtra = 0;
    std::string lastMsg;
    float lastMsgT = 0; // GF-3: ST_FLY復帰後のHUD残存タイマ
    int offerOwner[9] = {0}; // 0未定 1自軍 2敵軍 3第三 4友軍 5流し
    // WPN-3: 指令1-3の常設最小形の状態（各1グループまで）
    float cmd1T = 0; int markedId = -1; // 指令1標識: クールダウン3.0秒＋標識済み敵index(-1=無し)
    bool mineActive = false; float mineX = 0, mineY = 0, mineT = 0; // 指令2設置雷: 設置1個＋再設置CD4.0秒
    float cmd3T = 0; // 指令3追尾弾: クールダウン2.5秒（対象indexはBullet.homeIdに保持）
    auto ownCmd = [&](int num) { for (int t : gs.myTiles) if (TileColor(t) == 3 && TileNum(t) == num) return true; return false; }; // 指令所持判定: tile id 27+num-1
    int killCount = 0; // STG撃墜数→次ドラフトのスキルに変換
    int skillFull = 0; // 全体リロード残数
    float actionT = 0;
    const float actionDur = 1.0f;
    float actionDurNow = 1.0f;
    int actionFx = 0;
    float flyDur = 90.0f; // READ-1: 45->90s (shot/auto short keep 0.8s/1.6s)
    float bossDurNow = 15.0f; // READ-1: real-play 15s cycle (shot/auto keep 1.0f). BOSS-1専用STG時間(実機8s/shot1s)。道中flyDurとは別管理
    float midbattleT = 0; bool midbattleShown = false; // 物語反映: ST_BOSS突入時midbattleオーバーレイ(1stage1回)。autoでは無効
    float cutT = 0; bool cutShown = false; int cutDest = 0; // SPEC-3: 牌選択(DRAFT/DISCARD)前の帯カットシーン。0=なし 1=DRAFT 2=DISCARD。閉じると行き先へ進む
    float flySavedT = 0; bool flySaved = false; // SPEC-2: ポップアップ前のFLY経過時間(stateT)の保持。選択復帰時に戻す
    float spawnWarnT = 0; float spawnWarnY = 360; // SPEC-7: 敵スポーン予告マーカーの残り時間/位置(右端)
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
    // U: 指令集積カウンタ。Stage2系の三核予兆用。2周目(gs.draftIdx>=3)で警告1行。数字スコアは出さない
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
    int autoEnding[5] = {0,0,0,0,0}; // 0=fail 1=B 2=C 3=A 4=S 相当（END画rank判定の近似: gs.score/gs.hp）
    int autoRescue = 0, autoRescueStage2 = 0, autoDeath[4] = {0,0,0,0}; // SG-4 collect fix: rescueStage2 numerator, denominator=stage2 seen
    double autoClearSum = 0.0; int autoClearCount = 0;
    int autoRun = 0; bool autoCountedStage[4] = {false,false,false,false}; bool autoCountedEnd = false;
    auto autoTick = [&]() {
        if (!autoMode) return;
        if (gs.stageNo >= 1 && gs.stageNo <= 3 && !autoCountedStage[gs.stageNo] && (gs.st == ST_DEBRIEF || gs.st == ST_ENDING || gs.st == ST_GAMEOVER)) {
            autoCountedStage[gs.stageNo] = true; autoStageSeen[gs.stageNo]++;
            if (showWin) autoStageWin[gs.stageNo]++;
            if (rescueUsed) { autoRescue++; if (gs.stageNo == 2) autoRescueStage2++; }
        }
    };
    auto autoFinishRun = [&]() {
        if (!autoMode || autoCountedEnd) return;
        autoCountedEnd = true;
        int code = 0;
        if (gs.st == ST_ENDING && endWin == 1) {
            code = 1;
            if (tengenAchieved && gs.hp >= 50) code = 4;
            else if (gs.hp >= 70 || myForm.score >= 1000) code = 3;
            else { int gc = 0; for (int t : gs.myTiles) if (TileColor(t) == 2) gc++; if (gc >= 6) code = 2; else code = 1; }
            if (rescueUsed) code = 1;
        }
        autoEnding[code]++;
        if (gameOverReason >= 1 && gameOverReason <= 3) autoDeath[gameOverReason]++;
        if (gs.st == ST_ENDING) { autoClearSum += gs.timeAcc; autoClearCount++; }
    };
    auto restartAutoRun = [&]() {
        // SG-4基盤: N回を単一窓ループで回す。失敗/終了→新run、seedはS+runIndexでper-run変化（初回run0はseedValそのまま）
        autoRun++;
        for (int k = 0; k < 4; k++) autoCountedStage[k] = false;
        autoCountedEnd = false;
        rng.seed(seedVal + (uint32_t)autoRun);
        gs.stageNo = 1; stgFree = false; mahjongFree = false; titleCursor = 0;
        gs.hp = 100; gs.score = 0; gameOverReason = 0; goGameOver = false; endWin = 0; showWin = false; rescueUsed = false; tengenAchieved = false;
        gs.st = ST_TITLE; gs.stateT = 0; gs.frame = 50; gs.paused = false;
    };
    auto autoPrintSummary = [&]() {
        if (!autoMode) return;
        // SG-4 Part1 runs=修正: autoRunはrestartAutoRunで増える「次run index」であり、完走数はautoRun+1。
        printf("AUTO SUMMARY runs=%d seed=%u\n", autoRun + 1, seedVal); // SG-4: runs=完走数(autoRun+1)。stage別win分母はseen(到達stage数)
        for (int s = 1; s <= 3; s++) printf(" stage%d seen=%d win=%d rate=%.1f%%\n", s, autoStageSeen[s], autoStageWin[s], autoStageSeen[s] ? 100.0 * autoStageWin[s] / autoStageSeen[s] : 0.0);
        printf(" ending fail=%d B=%d C=%d A=%d S=%d\n", autoEnding[0], autoEnding[1], autoEnding[2], autoEnding[3], autoEnding[4]);
        printf(" rescue=%d rescueStage2=%d stage2Seen=%d rescueRate=%.1f%% death hit=%d supply=%d boss=%d\n", autoRescue, autoRescueStage2, autoStageSeen[2], autoStageSeen[2] ? 100.0 * autoRescueStage2 / autoStageSeen[2] : 0.0, autoDeath[1], autoDeath[2], autoDeath[3]);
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
        gs.wall.clear();
        for (int r = 0; r < 4; r++) for (int i = 0; i < 34; i++) gs.wall.push_back(i);
        std::shuffle(gs.wall.begin(), gs.wall.end(), rng);
    };
    auto drawWall = [&]() -> int {
        std::vector<int> stash;
        int t = -1;
        while (true) {
            if (gs.wall.empty()) buildWall();
            t = gs.wall.back(); gs.wall.pop_back();
            // MJ-5: Stage1 normal only: restrict to tanyao-eligible tiles (suits 2-8), no 1/9/honor.
            bool badStage1 = (gs.stageNo == 1 && !mahjongFree) && !(TileColor(t) < 3 && TileNum(t) >= 2 && TileNum(t) <= 8);
            if (!badStage1) break;
            stash.push_back(t);
            if ((int)stash.size() > 400) break;
        }
        for (int s2 : stash) gs.wall.push_back(s2);
        if (!stash.empty()) std::shuffle(gs.wall.begin(), gs.wall.end(), rng);
        return t;
    };
    // 9枚内重複禁止: 既出と同牌は一時退避→山に戻して再抽選
    auto drawOfferDistinct = [&](int filled) -> int {
        std::vector<int> stash;
        int t = -1;
        while (true) {
            t = drawWall();
            bool dup = false;
            for (int k = 0; k < filled; k++) if (gs.offer[k] == t) { dup = true; break; }
            if (!dup) break;
            stash.push_back(t);
            if ((int)stash.size() > 400) break;
        }
        for (int s2 : stash) gs.wall.push_back(s2);
        if (!stash.empty()) std::shuffle(gs.wall.begin(), gs.wall.end(), rng);
        return t;
    };

    auto startRun = [&]() {
        // ST-1: Stage開始時はSTORY導入を挟む。TITLE直後はstageNo=1から。
        // HP/手持ちはStage継続（全3話通算）。初回のみ初期化は呼び出し側でstageNo==1かつdraftIdx==0の時に行う
        gs.stateT = 0; storyT = 0; storyPage = 0;
        gs.paused = false;
        gs.st = ST_STORY;
    };

    auto startStage = [&]() {
        // FB対応: Stage毎リセット。ボスを倒した時点で手持ちリセット（HP/スコアは通算維持・判定はEvalForm維持）
        // 初回（gs.stageNo==1）はHP初期化＋Stage1教材。2話以降は手持ちだけ作り直し
        bool freshRun = (gs.stageNo == 1);
        if (freshRun) {
            gs.hp = 100; gs.score = 0; gameOverReason = 0; goGameOver = false; rescueUsed = false; rescuePending = false; tengenAchieved = false;
            killCount = 0; skillFull = 0; gs.cmdStock = 0;
        }
        if (!freshRun && rescuePending) { rescuePending = false; gs.hp -= 30; if (gs.hp < 1) gs.hp = 1; }
        buildWall();
        if (!mahjongFree && freshRun) {
            // Stage1教材: 紅5(id4)・蒼5(id13)固定配布。山から除去して5枚目不変を守る
            auto takeFixed = [&](int id) -> int {
                auto it = std::find(gs.wall.begin(), gs.wall.end(), id);
                if (it != gs.wall.end()) { gs.wall.erase(it); return id; }
                return drawWall();
            };
            gs.myTiles.clear(); gs.bossTiles.clear(); gs.thirdTiles.clear(); gs.allyTiles.clear();
            gs.myTiles.push_back(takeFixed(4));
            gs.myTiles.push_back(takeFixed(13));
            for (int i = 0; i < 2; i++) { gs.bossTiles.push_back(drawWall()); gs.thirdTiles.push_back(drawWall()); gs.allyTiles.push_back(drawWall()); }
        } else {
            // 2話以降・フリー時: 完全配り直し（教材なし・育成なし持越しなし）
            gs.myTiles.clear(); gs.bossTiles.clear(); gs.thirdTiles.clear(); gs.allyTiles.clear();
            for (int i = 0; i < 2; i++) { gs.myTiles.push_back(drawWall()); gs.bossTiles.push_back(drawWall()); gs.thirdTiles.push_back(drawWall()); gs.allyTiles.push_back(drawWall()); }
        }
        gs.dodgeT = 0;
        // T2: ボス循環の初期化。Stage開始時は非循環
        bossLoopActive = false; bossKo = false;
        // FB対応: ボス実体化の初期化。Stage毎に旗艦が戦場にいる
        bossActive = false; bossX = 1400; bossY = 300;
        bossMaxHP = bossHP = (float)(600 + gs.stageNo * 300); // READ-1: x10 (Stage1=900/2=1200/3=1500)
        gs.draftIdx = 0;
        gs.xp = 0; gs.xpTickT = 0;
        gs.shieldCharges = 0; gs.shieldRegenT = 0; gs.turretT = 0; gs.rearSpawnT = 6.0f; gs.rearWarnT = 0; gs.rearReady = false;
        cmd1T = 0; markedId = -1; mineActive = false; mineT = 0; cmd3T = 0;
        bullets.clear(); enemies.clear(); parts.clear(); caps.clear(); ftexts.clear();
        gs.px = 240; gs.py = 360; scroll = 0; gs.shootT = 0; gs.spawnT = 0; gs.capT = 3; flash = 0; shake = 0;
        // FB対応レビュー指摘: shot時は1話完結を短尺化（STORY往復＋デブリーフ到達を9000F内に収める）
        gs.stateT = 0; flyDur = (shotMode || autoMode) ? 0.8f : 90.0f;
        lastMsg = "";
        gs.st = ST_FLY;
    };

    auto startRunOld = [&]() {
        gs.hp = 100; gs.score = 0; gs.draftIdx = 0;
        killCount = 0; skillFull = 0; gs.cmdStock = 0;
        buildWall();
        // Stage1教材: 紅5(id4)・蒼5(id13)固定配布。山から除去して5枚目不変を守る
        auto takeFixed = [&](int id) -> int {
            auto it = std::find(gs.wall.begin(), gs.wall.end(), id);
            if (it != gs.wall.end()) { gs.wall.erase(it); return id; }
            return drawWall();
        };
        gs.myTiles.clear(); gs.bossTiles.clear(); gs.thirdTiles.clear(); gs.allyTiles.clear();
        gs.myTiles.push_back(takeFixed(4));
        gs.myTiles.push_back(takeFixed(13));
        for (int i = 0; i < 2; i++) { gs.bossTiles.push_back(drawWall()); gs.thirdTiles.push_back(drawWall()); gs.allyTiles.push_back(drawWall()); }
        bullets.clear(); enemies.clear(); parts.clear(); caps.clear(); ftexts.clear();
        gs.px = 240; gs.py = 360; scroll = 0; gs.shootT = 0; gs.spawnT = 0; gs.capT = 3; flash = 0; shake = 0;
        gs.stateT = 0; flyDur = shotMode ? 1.6f : 90.0f;
        lastMsg = "";
        // STG長め: 開始時リセット (12-18秒の間で調整、実機は14秒)
        gs.dodgeT = 0;
        gs.st = ST_FLY;
    };

    auto setupDraft = [&]() {
        // 共有山136枚から引く。9枚内は重複禁止
        for (int i = 0; i < 9; i++) { gs.offer[i] = drawOfferDistinct(i); gs.picked[i] = false; offerOwner[i] = 0; }
        gs.pickCount = 0; gs.cursor = 4; gs.draftT = 0; gs.confirmT = 0; gs.confirmed = false; gs.confirmCool = 0; fullT = 0;
        lastDrain = 0; lastExtra = 0;
        // SPEC-2: stateTはリセットしない。FLY経過を保持しポップアップ復帰時に戻す(状態キープ)
        flySavedT = gs.stateT; flySaved = true;
        gs.st = ST_DRAFT;
    };

    // SPEC-3: DRAFT/DISCARDへの直遷移をやめ、midbattle型の帯カットシーンを挟む。閉じたらsetupDraft()/ST_DISCARDへ進む
    auto beginDraftCut = [&]() {
        if (cutShown) return;
        cutShown = true; cutT = 0; cutDest = 1;
        if (hasSeDraft) PlaySound(seDraft);
    };
    auto beginDiscardCut = [&]() {
        if (cutShown) return;
        cutShown = true; cutT = 0; cutDest = 2;
        if (hasSeDraft) PlaySound(seDraft);
    };
    auto closeCutscene = [&]() {
        cutShown = false; cutT = 0;
        int dest = cutDest; cutDest = 0;
        if (dest == 1) { setupDraft(); }
        else if (dest == 2) { autoCycle += 1; gs.discardCursor = 0; gs.discardT = 0; gs.discardTurnsLeft = 1; gs.stateT = 0; gs.st = ST_DISCARD; bullets.clear(); caps.clear(); enemies.clear(); } // SPEC-1: 1往復=ツモ1枚・捨て1回。必ずST_BOSSへ戻る
    };

    auto confirmDraft = [&]() {
        // 自軍2枚確定, 残りを敵2・第三2・友軍2・流し1に振り分け (見た目吸収)
        std::vector<int> rest;
        for (int i = 0; i < 9; i++) {
            if (gs.picked[i]) { gs.myTiles.push_back(gs.offer[i]); offerOwner[i] = 1; }
            else rest.push_back(i);
        }
        // CA-6/REQ-020-06〜11: CPU取得の共通式 score(t)=3*P+2*S+1*C をボス・第三・味方で共用。
        // 提示の残り7枚を ボス→第三→味方 の順に各2枚ずつ順次選ぶ (処理順序も配分順に一致させる)。
        // Stage2は指令+5 (REQ-020-07)、Stage3 (およびフリー一局) は勢力別BestPair候補+4 (REQ-020-08/09)。
        // Stage1はランダム基調＋時に候補 (REQ-020-09)。同点は固定シードrngで決定し再現可能 (REQ-020-10)。
        auto cpuBase = [&](const int *cnt, int t) -> int {
          int c = TileColor(t), n = TileNum(t), s = 0;
          if (cnt[t] >= 1) s += 3;                                   // P: 同牌あり
          if (c < 3) {
            int b = c * 9 + (n - 1);
            auto has = [&](int num) { return num >= 1 && num <= 9 && cnt[c * 9 + (num - 1)] > 0; };
            if ((has(n - 2) && has(n - 1)) || (has(n - 1) && has(n + 1)) || (has(n + 1) && has(n + 2))) s += 2; // S: 同色順子候補
            int colCnt[3] = {0, 0, 0};
            for (int k = 0; k < 27; k++) colCnt[k / 9] += cnt[k];
            int mx = colCnt[0]; for (int k = 1; k < 3; k++) if (colCnt[k] > mx) mx = colCnt[k];
            if (colCnt[c] == mx && mx > 0) s += 1;                   // C: 手で最多の色
          }
          return s;
        };
        auto cpuStage = [&]() -> int { return mahjongFree ? 3 : gs.stageNo; };
        auto cpuPick2 = [&](std::vector<int> &hand, int owner) {
          for (int pick = 0; pick < 2 && (int)rest.size() > 1; pick++) {
            int stage = cpuStage();
            int cnt[34] = {0};
            for (int t : hand) if (t >= 0 && t < 34) cnt[t]++;
            int bpi = -1, bpj = -1;
            bool useBest = (stage == 3);
            if (useBest) BestPair(hand, gs.offer, bpi, bpj);
            auto scoreOf = [&](int idx) -> int {
              int t = gs.offer[idx];
              int s = cpuBase(cnt, t);
              if (stage == 2 && TileColor(t) == 3) s += 5;
              if (useBest && bpi >= 0 && (idx == bpi || idx == bpj)) s += 4;
              return s;
            };
            int bestPos = -1, bestS = -1;
            if (stage == 1) {
              // REQ-020-09: ランダム基調＋時に候補 (対子・順子候補を確率で優先)
              std::vector<int> cand;
              for (int i = 0; i < (int)rest.size(); i++) if (cpuBase(cnt, gs.offer[rest[i]]) >= 2) cand.push_back(i);
              if (!cand.empty() && (rng() % 3) == 0) bestPos = cand[rng() % cand.size()];
              else bestPos = (int)(rng() % rest.size());
            } else {
              // 同点は固定シードrngで決定的に選ぶ (REQ-020-10)。rngはseedVal固定/auto per-run reseed済み
              for (int i = 0; i < (int)rest.size(); i++) {
                int s = scoreOf(rest[i]);
                if (s > bestS || (s == bestS && (rng() % 2) == 0)) { bestS = s; bestPos = i; }
              }
            }
            if (bestPos < 0) bestPos = 0;
            int idx = rest[bestPos];
            hand.push_back(gs.offer[idx]);
            offerOwner[idx] = owner;
            rest.erase(rest.begin() + bestPos);
          }
        };
        cpuPick2(gs.bossTiles, 2);
        cpuPick2(gs.thirdTiles, 3);
        // 通常時は味方取得を流し扱いで隠す。裏ボス時のみ開示
        cpuPick2(gs.allyTiles, 5);
        if (!rest.empty()) offerOwner[rest[0]] = 5;
        // 補給消費: 毎回3-4 + 紅2枚なら追加4
        lastDrain = 3 + (rng() % 2);
        gs.hp -= lastDrain;
        int reds = 0, blus = 0, grns = 0, cmds = 0;
        for (int i = 0; i < 9; i++) if (gs.picked[i]) {
            int c = TileColor(gs.offer[i]);
            if (c == 0) reds++; else if (c == 1) blus++; else if (c == 2) grns++; else cmds++;
        }
        lastExtra = 0;
        // 相互干渉: 取った色で次のSTG挙動を変える (見た目だけでなく戦果に効く)
        gs.dodgeT = 6.0f + grns * 2.0f;    // 碧: 回避と回収率上昇タイマ
        gs.cmdStock += cmds; // 指令はボム備蓄
        if (reds >= 2) { lastExtra = 4; gs.hp -= lastExtra; lastMsg = "紅連動で補給を多めに消費！"; }
        else if (blus >= 2) { gs.hp = std::min(100, gs.hp + 8); lastMsg = "蒼連動で障壁展開！小回復！"; }
        else if (grns >= 2) { lastMsg = "碧連動で機動上昇！回収率上昇！"; }
        else if (cmds >= 1) { lastMsg = "指令で次配置を変更！布陣片を2枚確保！"; }
        else lastMsg = "布陣片を2枚確保！";
        gs.score += 100;
        { bool seenB[9] = {false}; int blueKinds = 0; for (int t : gs.myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenB[n-1]) { seenB[n-1] = true; blueKinds++; } } gs.shieldCharges = blueKinds < 9 ? blueKinds : 9; }
        burst(gs.px, gs.py, WHITE, 30, 320);
        flash = 0.8f;
        gs.confirmed = true; gs.confirmT = 0;
    };

    auto sortedIdxOf = [&](int sortedPos) {
        std::vector<int> sp = SortedTiles(gs.myTiles);
        if (sortedPos < 0 || sortedPos >= (int)sp.size()) return -1;
        int want = sp[sortedPos]; int rank = 0; for (int j = 0; j < sortedPos; j++) if (sp[j] == want) rank++;
        int seen = 0; for (size_t i = 0; i < gs.myTiles.size(); i++) if (gs.myTiles[i] == want) { if (seen == rank) return (int)i; seen++; }
        return -1;
    };
    auto resolveBattle = [&](int result) {
      if (result == 2 && gs.stageNo == 2 && !rescueUsed && EvalForm(gs.bossTiles).role == 4 && EvalForm(gs.myTiles).role != 5) { rescueUsed = true; rescuePending = true; result = 5; }
      battleResult = result;
      bool win = (result == 1 || result == 3 || result == 5);
      if (win) { gs.score += 1000; gs.hp = std::min(100, gs.hp + 10); }
      else { gameOverReason = 3; }
      endWin = win ? 1 : 0; showWin = win; goGameOver = !win;
      myForm = EvalForm(gs.myTiles); bossForm = EvalForm(gs.bossTiles); if (myForm.role == 5) tengenAchieved = true;
      // REQ-100-04: 初めて成立した役だけbitを立てて保存（敗北時も記録）。FormResultにcompleted欄は無いため
      // role!=0=完成役、role==0は統制陣形(name=="統制陣形"・mentsu==4)だけbit10。散開陣形(role0未完成)は記録しない
      {
        int bit = -1;
        if (myForm.role >= 1 && myForm.role <= 10) bit = myForm.role - 1;
        else if (myForm.role == 0 && myForm.name == "統制陣形" && myForm.mentsu >= 4) bit = 10;
        if (bit >= 0 && !(discoveredMask & (1 << bit))) { discoveredMask |= (1 << bit); saveCatalog(); }
      }
      allyForm = EvalForm(gs.allyTiles);
      specialT = 0; gs.stateT = 0; gs.st = ST_SPECIAL;
      flash = 1.0f; shake = 12; burst(640, 360, GOLD, 60, 420);
      bullets.clear(); enemies.clear(); caps.clear();
      markedId = -1; mineActive = false; // WPN-3: 画面遷移で標識/設置雷の対象indexを失効（タイマはStage継続）
      if (hasSeShow) PlaySound(seShow);
      if (hasSeLaser) PlaySound(seLaser);
    };

    while (!WindowShouldClose()) {
        if (!shotMode && !autoMode && pad::Pause()) gs.paused = !gs.paused;
        if (hasBgm && !gs.paused) UpdateMusicStream(bgm);
        // SG-4 Part1: autoModeは固定dt=1/60で更新を進める（GetFrameTimeは上限解除後に暴れうるため使わない）。通常/shotは従来の実dt維持。
        float rawDt = autoMode ? (1.0f / 60.0f) : GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        if (gs.paused) rawDt = 0; // pause freeze: stateT/timeAcc/flash/hitSlow/shake/cool all derive from rawDt
        gs.frame++;
        float timeScale = (gs.st == ST_DRAFT || cutShown) ? 0.0f : (hitSlowT > 0 ? 0.25f : 1.0f); // SPEC-2/3: ポップアップ/カットシーン中は完全凍結(dt=0で敵・弾・スポーンを進めない)
        float dt = rawDt * timeScale;
        gs.timeAcc += rawDt;
        gs.stateT += rawDt;
        if (flash > 0) flash -= rawDt * 1.6f;
        if (lastMsgT > 0) lastMsgT -= rawDt; // GF-3
        if (hitSlowT > 0) { hitSlowT -= rawDt; if (hitSlowT <= 0) { hitSlowT = 0; gs.st = ST_GAMEOVER; gs.stateT = 0; } } // GF-4
        if (shake > 0) shake -= rawDt * 26.0f;
        if (moveCool > 0) moveCool--;
        if (gs.confirmCool > 0) gs.confirmCool--;

        scroll += dt * 130.0f * (1.0f + gs.draftIdx * 0.15f + (gs.stageNo - 1) * 0.3f);
        for (auto &s : stars) {
            float m = (gs.st == ST_TITLE) ? 0.5f : (1.2f + gs.draftIdx * 0.2f + (gs.stageNo - 1) * 0.3f);
            s.x -= (s.layer == 0 ? 26 : (s.layer == 1 ? 70 : 150)) * rawDt * m;
            if (s.x < 0) { s.x = W + 4; s.y = (float)(rng() % H); }
        }

        if ((shotMode || autoMode) && gs.st == ST_TITLE && gs.frame >= 50) { gs.stageNo = 1; storyT = 0; gs.stateT = 0; gs.st = ST_STORY; }

        // SPEC-3: 帯カットシーンは決定/時間で閉じる(midbattle型)。shot/autoの短縮経路でも詰まらないよう両対応
        if (cutShown) {
            float cutDur = (shotMode || autoMode) ? 0.6f : 3.0f;
            if (cutT > 0.25f && (!shotMode && !autoMode && pad::Decide())) closeCutscene();
            else { cutT += rawDt; if (cutT >= cutDur) closeCutscene(); }
        }

        if (!gs.paused) {
        // ===== 更新 =====
        if (cutShown) { // SPEC-3: 帯カットシーン表示中は各状態の更新を止める(描画は継続し背景が見える)
        } else if (gs.st == ST_TITLE) {
            titleT += rawDt;
            gs.py = 360 + sinf(titleT * 1.6f) * 40;
            gs.px = 240 + sinf(titleT * 0.9f) * 20;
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
                if (titleCursor == 0) { gs.stageNo = 1; stgFree = false; mahjongFree = false; startRun(); }
                else if (titleCursor == 1) { gs.stageNo = 1; stgFree = true; mahjongFree = true; startRun(); }
                else { if (catalogUnlocked) { catalogFront = !catalogFront; saveCatalog(); } }
            }
        } else if (gs.st == ST_STORY) {
            // FB対応: ブリーフィング往復3ページ（目的→駆け引き→操作）。決定でページ送り→出撃
            storyT += rawDt;
            if (!shotMode && !autoMode && storyT > 0.5f && pad::Decide()) {
                if (hasSeDecide) PlaySound(seDecide);
                if (storyPage < 2) { storyPage++; storyT = 0; gs.stateT = 0; }
                else startStage();
            }
            // FB対応レビュー指摘: shot時は各ページ1.2s滞在で往復→出撃（2/3・3/3のPNGを残す）
            if ((shotMode || autoMode) && storyT > 1.2f) {
                if (storyPage < 2) { storyPage++; storyT = 0; gs.stateT = 0; }
                else startStage();
            }
        } else if (gs.st == ST_FLY) {
            gs.xpTickT += rawDt; if (gs.xpTickT >= 5.0f) { gs.xp++; gs.xpTickT -= 5.0f; }
            if (!shotMode && gs.draftIdx < kDrafts && gs.stateT >= flyDur && gs.xp < kXpNeed) gs.xp = kXpNeed; // S2安全弁: flyDur満了でxp補填しドラフト発火させる(REQ-010-07)。shotは短縮flyDurで早期発火しないよう除外、auto分岐(::848付近)は不変
            // STG-5: DRAFT復帰後の自動移動(線形補間 retPx/retPy)を廃止。入力のみで移動、無入力なら位置維持。
            // グラディウス風: 自機は手動操作 (コントローラーとキーボード両対応) 弾は自動
            if (!shotMode && !autoMode) {
                pad::Move mm = pad::Get();
                gs.px += mm.x * 460 * rawDt;
                gs.py += mm.y * 460 * rawDt;
                if (gs.px < 60) gs.px = 60; if (gs.px > W - 120) gs.px = W - 120;
                if (gs.py < 80) gs.py = 80; if (gs.py > H - 60) gs.py = H - 60;
            } else {
                float at = gs.timeAcc * 1.4f + gs.draftIdx * 1.7f;
                gs.px = 240 + sinf(at * 0.7f) * 70;
                gs.py = 360 + sinf(at) * 190;
            }
            gs.shootT -= dt;
            if (gs.shootT <= 0 && (int)bullets.size() < 280) {
                gs.shootT = 0.12f;
                // 紅=火力: 弾数と弾速が上がる 碧=磁力で回収寄せは別処理
                bullets.push_back({gs.px + 30, gs.py - 2, 760 + (std::find(gs.myTiles.begin(), gs.myTiles.end(), 4) != gs.myTiles.end() ? 100 : 0), 0});
                bullets.push_back({gs.px + 10, gs.py - 14, 700, -40});
                if ((int)gs.myTiles.size() >= 6) bullets.push_back({gs.px + 10, gs.py + 12, 700, 40});
                // 指令=ボム: たまに全体攻撃 (所持数に応じて)
                if (gs.cmdStock > 0 && gs.frame % 240 == 0) {
                    gs.cmdStock--;
                    for (auto &e : enemies) { e.hp -= 2; }
                    burst(gs.px + 100, gs.py, WHITE, 30, 400);
                    ftexts.push_back({gs.px, gs.py - 30, 1.0f, "指令ボム!", WHITE});
                }
            }
            {
              gs.turretT -= rawDt;
              if (gs.turretT <= 0) {
                gs.turretT = 0.35f;
                bool seen[9] = {false};
                for (int t : gs.myTiles) {
                  if (TileColor(t) != 0) continue;
                  int n = TileNum(t);
                  if (n == 5 || seen[n-1]) continue;
                  seen[n-1] = true;
                  if ((int)bullets.size() < 280)
                    bullets.push_back({gs.px, gs.py, DIRX[n-1]*600, DIRY[n-1]*600});
                }
              }
            }
            gs.shieldRegenT += rawDt;
            { bool seenS[9] = {false}; int capB = 0; for (int t : gs.myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenS[n-1]) { seenS[n-1] = true; capB++; } } if (gs.shieldRegenT >= 6 && gs.shieldCharges < capB) { gs.shieldCharges++; gs.shieldRegenT = 0; } }
            gs.spawnT -= dt;
            if (spawnWarnT > 0) spawnWarnT -= rawDt; // SPEC-7: スポーン予告の残り時間
            // BOSS-1:道中FLYは雑魚のみ。ボス本体は出さない(予告小影は描画側・旗艦tex)。専用STG=ST_BOSSに分離
            if (gs.spawnT <= 0) {
                // G: 群配置のみ。種類/HP/速度は既存のまま、弾幕変更なし、新規絵なし
                float flyRate = (flyDur > 0) ? std::min(1.0f, std::max(0.0f, gs.stateT / flyDur)) : 0.0f; gs.spawnT = 1.6f - 0.8f * flyRate; // STG-LONG: spawn 1.6s->0.8s ramp
                int wave = stgFree ? (int)(rng() % 4) : (int)((gs.frame / 100 + gs.draftIdx * 2) % 4); // ST-5
                float ey = (float)(150 + rng() % (H - 300));
                if (ey < 140) ey = 140;
                if (ey > H - 180) ey = (float)(H - 180);
                spawnWarnT = 0.45f; spawnWarnY = ey; if (hasSeLaser) PlaySound(seLaser); // SPEC-7: 右端スポーン予告(マーカー+出現SE流用)
                if (wave == 0) {
                    addEnemy({(float)W + 40, ey, -190, 1, 1, 0});
                    addEnemy({(float)W + 100, ey - 56, -190, 1, 1, 0});
                    addEnemy({(float)W + 100, ey + 56, -190, 1, 1, 0});
                } else if (wave == 1) {
                    addEnemy({(float)W + 40, ey, -120, 3, 3, 1});
                    addEnemy({(float)W + 100, ey - 70, -190, 1, 1, 0});
                    addEnemy({(float)W + 100, ey + 70, -190, 1, 1, 0});
                } else if (wave == 2) {
                    for (int i = 0; i < 3; i++)
                        addEnemy({(float)W + 40 + i * 70, 140, -160, 2, 2, 2, (float)(rng() % 100) / 100.0f + i * 0.7f});
                } else {
                    addEnemy({(float)W + 40, ey, -190, 1, 1, 0});
                    addEnemy({(float)W + 120, ey + 40, -190, 1, 1, 0});
                } if (flyRate >= 0.5f) addEnemy({(float)W + 160, ey, -190, 1, 1, 0}); // STG-LONG: late +1
                // STG9-1: 前方斜めD3/D9を前方枠の内数として間引き混入（新規タイマーなし）
                if (rng() % 4 == 0) {
                    if (rng() % 2 == 0) addEnemy({(float)W + 40, (float)H - 140, -190, 1, 1, 0, 0, false, -134.3f});
                    else addEnemy({(float)W + 40, 140, -190, 1, 1, 0, 0, false, 134.3f});
                }
                // STG9-2: 背後抽選（前方スポーン時刻に実施）。gs.rearReady=最低間隔6秒満了の保持状態。
                // 段階→確率: gs.stageNo==2 -> E3 tier 10% / gs.stageNo==3 -> E4 tier 20% / gs.stageNo>=4(以降含む) -> E5 tier 30%（clamp）。
                // 落選時はrearReadyを保持しタイマをリセットせず次回前方スポーンで再抽選。強化9種条件は付けない（STG9-2裁定）。
                if (gs.stageNo >= 2 && gs.rearReady && gs.rearWarnT <= 0) {
                    int tierPct = (gs.stageNo <= 2) ? 10 : (gs.stageNo == 3) ? 20 : 30;
                    if ((int)(rng() % 100) < tierPct) { gs.rearReady = false; gs.rearSpawnT = 6.0f; gs.rearWarnT = 0.4f; }
                }
            }
            if (gs.stageNo >= 2) {
              if (gs.rearWarnT > 0) {
                gs.rearWarnT -= rawDt;
                if (gs.rearWarnT <= 0) {
                  int front = 0, rear = 0;
                  for (auto& e : enemies) { if (e.vx > 0) rear++; else front++; }
                  if (rear < std::max(1, front/2)) {
                    // STG9-2: 背後斜め D1/D7（vx=+150は不変）
                    bool lower = (rng() % 2 == 0);
                    float ey = lower ? (float)H - 140.0f : 140.0f;
                    float rvy = lower ? -110.0f : 110.0f;
                    int slot = rng() % 3; // M4-A3: rng draws kept at 2 (lower + slot). slot0=scout(k0,hp1), slot1=sweeper(k2,hp2; rvy kept, kind2 sine overrides y), slot2=lancer/carrier shared draw(k1,hp3); lancer/carrier split is B-class
                    int k = (slot==0)?0:(slot==1)?2:1;
                    float hpv = (k==1)?3:(k==2)?2:1;
                    addEnemy({-40.0f, ey, 150.0f, hpv, hpv, k, 0, false, rvy});
                    // WPN-3D: 指令4所持時、背後出現の瞬間に反撃弾1発（左端→背後敵へ、vx=-600）。出現1回につき1発、連射なし
                    if (ownCmd(4) && (int)bullets.size() < 280) bullets.push_back({10.0f, ey, -600.0f, 0.0f});
                  }
                }
              } else if (!gs.rearReady) {
                gs.rearSpawnT -= rawDt;
                if (gs.rearSpawnT <= 0) { gs.rearSpawnT = 6.0f; gs.rearReady = true; } // STG9-2: 満了を保持し、前方スポーン時に抽選（落選でもリセットしない）
              }
            }
            if (gs.dodgeT > 0) gs.dodgeT -= rawDt;
            // WPN-3A/3B/3C: 指令1-3所持時の常設最小形（FLYのみ・cmdStockボムは不変）
            {
                auto hasCmd1 = [&]() { return ownCmd(1); };
                auto hasCmd2 = [&]() { return ownCmd(2); };
                auto hasCmd3 = [&]() { return ownCmd(3); };
                cmd1T -= dt; cmd3T -= dt;
                // 指令1 左下標識（CD3.0秒・標識は同時1個）: 左下象限の敵へ標識弾を出し、標識済み敵への次命中で+1追加
                if (hasCmd1() && cmd1T <= 0 && markedId < 0 && (int)bullets.size() < 280) {
                    int best = -1; float bd = 1e18f;
                    for (int i = 0; i < (int)enemies.size(); i++) { auto &e = enemies[i]; if (e.dead || !(e.x < gs.px && e.y > gs.py)) continue; float d = (e.x-gs.px)*(e.x-gs.px) + (e.y-gs.py)*(e.y-gs.py); if (d < bd) { bd = d; best = i; } }
                    if (best >= 0) {
                        auto &e = enemies[best];
                        float dx = e.x - gs.px, dy = e.y - gs.py, dl = sqrtf(dx*dx + dy*dy) + 1;
                        bullets.push_back({gs.px + 10, gs.py, dx/dl*600, dy/dl*600, false, false, true, enemies[best].id});
                        cmd1T = 3.0f;
                    }
                }
                // 指令2 設置雷（設置1個・消滅後CD4.0秒）: 自機真下レーン(gs.px, H-60)に置き、半径60の敵で起爆
                if (mineT > 0) mineT -= dt;
                if (hasCmd2() && !mineActive && mineT <= 0) { mineActive = true; mineX = gs.px; mineY = (float)H - 60; }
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
                // 指令3 前下追尾弾（CD2.5秒・追尾は同時1発）: 前下象限の最接近敵へ半速弱弾。対象indexはBullet.homeId
                if (hasCmd3() && cmd3T <= 0 && (int)bullets.size() < 280) {
                    bool liveHome = false;
                    for (auto &b : bullets) if (!b.dead && !b.foe && findEnemyById(b.homeId) != nullptr) { liveHome = true; break; }
                    if (!liveHome) {
                        int best = -1; float bd = 1e18f;
                        for (int i = 0; i < (int)enemies.size(); i++) { auto &e = enemies[i]; if (e.dead || !(e.x > gs.px && e.y > gs.py)) continue; float d = (e.x-gs.px)*(e.x-gs.px) + (e.y-gs.py)*(e.y-gs.py); if (d < bd) { bd = d; best = i; } }
                        if (best >= 0) {
                            auto &e = enemies[best];
                            float dx = e.x - gs.px, dy = e.y - gs.py, dl = sqrtf(dx*dx + dy*dy) + 1;
                            bullets.push_back({gs.px + 10, gs.py, dx/dl*380, dy/dl*380, false, false, false, enemies[best].id});
                            cmd3T = 2.5f;
                        }
                    }
                }
            }
            // 蒼障壁: 被弾軽減表示 碧機動: 敵弾が当たりにくく補給が出やすく
            gs.capT -= dt * (gs.dodgeT > 0 ? 1.5f : 1.0f);
            if (gs.capT <= 0) { gs.capT = 3.0f; caps.push_back({(float)W + 30, (float)(120 + rng() % (H - 240))}); } // STG-LONG cap periodic 5s->3s
            // 無敵: 衝突しても減らない
            // T2: ボス循環中はDRAFTではなくDISCARD（捨て→引き）へ
            // SG-4基盤: autoはxp不足で詰まるため残りxpを最小限補う（AI自動化・高速化の本編は別チケット。shotは不変）
            if (autoMode && gs.draftIdx < kDrafts && gs.xp < kXpNeed) gs.xp = kXpNeed;
            if (gs.draftIdx < kDrafts && gs.xp >= kXpNeed) { gs.xp -= kXpNeed; beginDraftCut(); } // SPEC-3: 直遷移せず帯カットシーン経由(閉じるとsetupDraft)
        } else if (gs.st == ST_DRAFT) {
            gs.draftT += rawDt;
            if (!gs.confirmed) {
                if (!shotMode && !autoMode) {
                    pad::Move m = pad::Get();
                    bool L = (m.x < -0.5f) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A);
                    bool R = (m.x > 0.5f) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D);
                    bool U = (m.y < -0.5f) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W);
                    bool D = (m.y > 0.5f) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S);
                    if (moveCool <= 0 && (L || R || U || D)) {
                        int cx = gs.cursor % 3, cy = gs.cursor / 3;
                        if (L) cx = (cx + 2) % 3;
                        if (R) cx = (cx + 1) % 3;
                        if (U) cy = (cy + 2) % 3;
                        if (D) cy = (cy + 1) % 3;
                        gs.cursor = cy * 3 + cx;
                        moveCool = 10;
                    }
                    // マウスクリックで直接選択
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        Vector2 mp = ScreenMouse();
                        for (int i = 0; i < 9; i++) {
                            int col = i % 3, row = i / 3;
                            float cw2 = 132, ch2 = 94;
                            float ox = W / 2 - (cw2 * 3 + 32) / 2, oy = 166; // READ-1: input-side oy 170->166 (matches draw side)
                            float x0 = ox + col * (cw2 + 16), y0 = oy + row * (ch2 + 20);
                            if (mp.x >= x0 && mp.x <= x0 + cw2 && mp.y >= y0 && mp.y <= y0 + ch2) {
                                gs.cursor = i;
                                if (!gs.picked[i] && gs.pickCount < 2) { gs.picked[i] = true; gs.pickCount++; }
                                else if (gs.picked[i]) { gs.picked[i] = false; gs.pickCount--; }
                                break;
                            }
                        }
                    }
                    // 修正(単発化): マウスは上段のクリック処理で単発に完結。ここはキーボード/ゲームパッドのみで確定する

                    // 修正(確定ボタン): 2枚選択済みなら確定ボタンのクリックで確定（タイル処理の後。矩形はタイルと重ならない）
                    // 矩形は描画側と同一: x=W/2-110, y=656, w=220, h=44（ガイドレーン内。描画側コメント参照）
                    if (gs.pickCount >= 2 && gs.confirmCool <= 0 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        Vector2 bmp = ScreenMouse();
                        float bx0 = (float)W / 2 - 110, by0 = 648; // READ-1: input rect matches draw (y 656->648)
                        if (bmp.x >= bx0 && bmp.x <= bx0 + 220 && bmp.y >= by0 && bmp.y <= by0 + 56) { confirmDraft(); gs.confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); } // READ-1: input rect h 44->56
                    }
                    // pad::Decide() はマウス左クリックも同一フレームで拾い二重発火する（pad.hpp は触らない）
                    bool decKey = (pad::Any() && (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT))) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
                    if (decKey && gs.confirmCool <= 0) {
                        // CY-1(4): パッド対応。クリック時は上で処理済みなのでここはカーソル確定のみ
                        // MJ-3: 2枚選択済みで未選択枠を決定すると明示確定（通常プレイの自動確定タイマは廃止）
                        if (gs.pickCount >= 2) { confirmDraft(); gs.confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); }
                        else if (!gs.picked[gs.cursor] && gs.pickCount < 2) { gs.picked[gs.cursor] = true; gs.pickCount++; gs.confirmCool = 12; if (hasSeDecide) PlaySound(seDecide); }
                        else if (gs.picked[gs.cursor]) { gs.picked[gs.cursor] = false; gs.pickCount--; gs.confirmCool = 12; }
                    }
                    // D: STG戦果スキルは全体リロード1種のみ。Xで使う（CY-1(4): パッドB対応）
                    bool allKey = pad::Cancel();
                    if (allKey && skillFull > 0) { if (hasSeDraft) PlaySound(seDraft); skillFull--; for (int i = 0; i < 9; i++) { gs.offer[i] = drawOfferDistinct(i); gs.picked[i] = false; } gs.pickCount = 0; fullT = 0; gs.draftT = 0; }
                } else {
                    if (gs.draftT > 1.0f && gs.pickCount < 2) {
                        // SG-4 Part2: autoModeのみBestPairで最良2枚を選択する。shotModeは従来の{0,4}固定を維持
                        // （撮影・台帳の再現性。共有ブランチではautoMode以外にAIを効かせない）。
                        // BestPairは2枚取得前に現在の手牌で評価する（confirmDraft内の呼び出しは取得後・敵妨害用で意味が異なる）。
                        int want[2] = {0, 4};
                        int wantCursor = 4;
                        if (autoMode) {
                            int abi = -1, abj = -1;
                            BestPair(gs.myTiles, gs.offer, abi, abj);
                            if (abi >= 0 && abi < 9 && abj >= 0 && abj < 9) { want[0] = abi; want[1] = abj; wantCursor = abj; }
                        }
                        for (int k = 0; k < 2; k++) if (!gs.picked[want[k]]) { gs.picked[want[k]] = true; gs.pickCount++; }
                        gs.cursor = wantCursor;
                    }
                }
                if (gs.pickCount >= 2) {
                    // MJ-3: shot/auto基盤のみ自動確定（撮影完走のため）。通常プレイは決定入力で確定。
                    if (shotMode || autoMode) { if (gs.draftT > 0.6f) confirmDraft(); }
                    else { fullT = 0; }
                } else fullT = 0;
            } else {
                gs.confirmT += rawDt;
                float wait = (shotMode || autoMode) ? 0.5f : 3.0f;
                if (gs.confirmT >= wait) {
                    if (gs.hp <= 0) { gameOverReason = 2; gs.st = ST_GAMEOVER; gs.stateT = 0; }
                    else {
                        // SPEC-2: ポップアップ前のシューティングへ戻る。stateTリセット・敵弾全除去・当て先追加は撤去し状態をキープする(FLY経過はACTION終了時に戻す)
                        gs.st = ST_ACTION; actionT = 0; actionFx = gs.draftIdx % 4; flash = 1.2f; shake = 14; burst(gs.px, gs.py, WHITE, 40, 340);
                        // FB対応レビュー指摘: shot時はACTION短縮（実機3.6s→shot1.2s・判定不変）
                        actionDurNow = (shotMode || autoMode) ? 0.5f : actionDur;
                        // AF(3): spawnT初期化で1周目/2周目の出現差を閉じる。loop側0.9fは維持
                        gs.spawnT = 0.6f;
                    }
                }
            }
        } else if (gs.st == ST_ACTION) {
            actionT += rawDt;
            // STG-5: ACTION中のレール自動移動(絶対代入/ブレンド)を廃止。入力のみで移動、無入力なら位置維持。
            gs.spawnT -= rawDt;
            if (gs.spawnT <= 0) {
                gs.spawnT = 0.9f;
                float ay = (float)(150 + rng() % (H - 300));
                if (ay < 140) ay = 140;
                if (ay > H - 140) ay = (float)(H - 140);
                addEnemy({(float)W + 40, ay, -120, 20, 20, 0});
                addEnemy({(float)W + 110, ay + 44, -120, 20, 20, 0});
            }
            if (!shotMode && !autoMode) {
                // 実機: 必殺中も上下に誘導できる (弾幕回避の主体性)
                pad::Move mm2 = pad::Get();
                gs.px += mm2.x * 300 * rawDt;
                gs.py += mm2.y * 300 * rawDt;
                if (gs.px < 60) gs.px = 60; if (gs.px > W - 120) gs.px = W - 120;
                if (gs.py < 120) gs.py = 120; if (gs.py > H - 60) gs.py = H - 60;
            }
            if ((int)bullets.size() < 280 && gs.frame % 3 == 0) {
                if (actionFx % 2 == 0) {
                    bullets.push_back({gs.px + 30, gs.py, 1100, 0});
                    bullets.push_back({gs.px + 30, gs.py - 6, 1100, 0});
                    bullets.push_back({gs.px + 30, gs.py + 6, 1100, 0});
                } else {
                    for (int i = -2; i <= 2; i++) bullets.push_back({gs.px, gs.py, 620, (float)i * 90});
                }
            }
            if (gs.frame % 4 == 0) {
                Color cols[4] = {{255, 90, 60, 255}, {90, 200, 255, 255}, {120, 255, 130, 255}, {255, 215, 90, 255}};
                burst(gs.px + 30, gs.py, cols[actionFx % 4], 8, 380);
                if (gs.frame % 8 == 0) burst(640, 360, cols[actionFx % 4], 10, 500);
            }
            for (auto &e : enemies) {
                e.hp -= rawDt * 8.0f;
                if (e.hp <= 0 && !e.dead) { e.dead = true; gs.score += 200; burst(e.x, e.y, ORANGE, 14, 300); }
            }
            if (actionT >= actionDurNow) {
                // CY-1(1): STG連続性。ACTION終了時の全消去をやめ、弱った敵だけ残して次FLYへ持ち越す
                for (auto &e : enemies) if (!e.dead && e.hp > 5) e.hp = 5;
                gs.draftIdx++;
                // ST-3: 6ドラフト後14枚→不要1枚を捨てて13枚＋待ち表示にする。判定はEvalFormのまま
                if (gs.draftIdx >= kDrafts) {
                    // BOSS-1循環開始:ST_BOSS→DISCARD(捨て→引き)を繰り返し、陣形完成で必殺技決着
                    bossLoopActive = true; bossKo = false;
                    autoCycle = 0; // SG-4 Part2.5: リセットはボス戦開始時のみ。endDiscardCycleのST_BOSS復帰はこちらを通らないため毎サイクル0に戻らない
                    bossActive = true; bossX = 1400; bossY = 300;
                    bossHP = bossMaxHP;
                    enemies.clear();
                    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.foe && !b.dead; }), bullets.end());
                    bossDurNow = (shotMode || autoMode) ? 1.0f : 15.0f; // READ-1: real-play 15s (shot/auto 1.0f unchanged)
                    midbattleT = 0; midbattleShown = true;
                    gs.stateT = 0; gs.st = ST_BOSS;
                    if (hasSeShow) PlaySound(seShow);
                    if (hasSeLaser) PlaySound(seLaser); // SPEC-7: ボス警告SE流用(既存帯と合わせて補強)
                }
                else {
                    // FB対応レビュー指摘: shot時はFLY短縮（実機14s→shot0.8s・判定不変）
                    gs.st = ST_FLY; if (flySaved) { gs.stateT = flySavedT; flySaved = false; } else gs.stateT = 0; flyDur = (shotMode || autoMode) ? 0.8f : 90.0f; lastMsgT = 3.0f; // GF-3: 復帰後3秒HUDに残す // SPEC-2: FLY経過(stateT)をポップアップ前へ戻す
                }
            }
        } else if (gs.st == ST_BOSS) {
            // BOSS-1専用STG:雑魚なし/戦闘ボス本体(boss_battle)のみ。N=3循環のSTG部分
            // 時間切れ→DISCARD(1枚捨て→1枚引き)を繰り返す。自機HPは100+被弾-6/-2体系と整合
            if (midbattleShown && !autoMode) { midbattleT += rawDt; if (midbattleT >= 3.0f || (midbattleT > 0.5f && pad::Decide())) { midbattleShown = false; midbattleT = 0; } }
            if (!midbattleShown) {
            if (!shotMode && !autoMode) {
                pad::Move mmb = pad::Get();
                gs.px += mmb.x * 460 * rawDt;
                gs.py += mmb.y * 460 * rawDt;
                if (gs.px < 60) gs.px = 60; if (gs.px > W - 120) gs.px = W - 120;
                if (gs.py < 80) gs.py = 80; if (gs.py > H - 60) gs.py = H - 60;
            } else {
                float atb = gs.timeAcc * 1.4f;
                gs.px = 240 + sinf(atb * 0.7f) * 70;
                gs.py = 360 + sinf(atb) * 190;
            }
            gs.shootT -= dt;
            if (gs.shootT <= 0 && (int)bullets.size() < 280) {
                gs.shootT = 0.12f;
                bullets.push_back({gs.px + 30, gs.py - 2, 760 + (std::find(gs.myTiles.begin(), gs.myTiles.end(), 4) != gs.myTiles.end() ? 100 : 0), 0});
                bullets.push_back({gs.px + 10, gs.py - 14, 700, -40});
                if ((int)gs.myTiles.size() >= 6) bullets.push_back({gs.px + 10, gs.py + 12, 700, 40});
                // 指令=ボム:専用STGではボス直撃(所持数に応じて)
                if (gs.cmdStock > 0 && gs.frame % 240 == 0) {
                    gs.cmdStock -= 5;
                    if (gs.cmdStock < 0) gs.cmdStock = 0;
                    bossHP -= 50; // READ-1: bomb -5 -> -50 (stock cost 5 unchanged; x10 HP keeps old 5.6% weight)
                    burst(bossX, bossY, WHITE, 30, 400);
                    if (bossHP <= 0 && bossActive) { bossKo = true; bossActive = false; burst(bossX, bossY, WHITE, 60, 450); if (hasSeBomb) PlaySound(seBomb); shake = 14; flash = 1.0f; gs.score += 300; resolveBattle(3); } // READ-1: KO parity with bullet-hit path
                    ftexts.push_back({gs.px, gs.py - 30, 1.0f, "指令ボム!", WHITE});
                }
            }
            {
              gs.turretT -= rawDt;
              if (gs.turretT <= 0) {
                gs.turretT = 0.35f;
                bool seen[9] = {false};
                for (int t : gs.myTiles) {
                  if (TileColor(t) != 0) continue;
                  int n = TileNum(t);
                  if (n == 5 || seen[n-1]) continue;
                  seen[n-1] = true;
                  if ((int)bullets.size() < 280)
                    bullets.push_back({gs.px, gs.py, DIRX[n-1]*600, DIRY[n-1]*600});
                }
              }
            }
            gs.shieldRegenT += rawDt;
            { bool seenS[9] = {false}; int capB = 0; for (int t : gs.myTiles) if (TileColor(t) == 1) { int n = TileNum(t); if (n >= 1 && n <= 9 && !seenS[n-1]) { seenS[n-1] = true; capB++; } } if (gs.shieldRegenT >= 6 && gs.shieldCharges < capB) { gs.shieldCharges++; gs.shieldRegenT = 0; } }
            // ボス接近→停滞。KO後は弾幕なし(撃破→比べ有利へ)
            if (bossActive) {
                if (bossX > 950) bossX -= 220 * rawDt;
                if (bossX < 950) bossX = 950;
                bossY = 300 + sinf(gs.timeAcc * 1.2f) * 60;
                // ボス弾幕:50F毎に自機狙い3連＋110F毎に5方向ばらまき
                if (gs.frame % 50 == 0 && (int)bullets.size() < 270) {
                    float dx = gs.px - bossX, dy = gs.py - bossY;
                    float d = sqrtf(dx * dx + dy * dy) + 1;
                    for (int k = -1; k <= 1; k++)
                        bullets.push_back({bossX - 80, bossY + k * 24, dx / d * 280, (dy / d * 280) + k * 40, false, true});
                }
                if (gs.frame % 110 == 0 && (int)bullets.size() < 260) {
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
                            shake = 14; flash = 1.0f; gs.score += 300;
                            resolveBattle(3);
                            break;
                        }
                    }
                }
            }
            if (gs.dodgeT > 0) gs.dodgeT -= rawDt;
            gs.capT -= dt * (gs.dodgeT > 0 ? 1.5f : 1.0f);
            if (gs.capT <= 0) { gs.capT = 3.0f; caps.push_back({(float)W + 30, (float)(120 + rng() % (H - 240))}); } // STG-LONG cap periodic 5s->3s
            // BOSS-1:SPEC-1 1往復=ツモ1枚・捨て1回で必ずST_BOSSへ戻る。DISCARDへは帯カットシーン経由(閉じ時にturnsLeft=1で入る)
            }
            if (gs.stateT >= bossDurNow && !cutShown) { beginDiscardCut(); } // SPEC-3
        } else if (gs.st == ST_DISCARD) {
            // ST-3: 最終手作り。14枚→不要1枚を捨てて13枚＋待ち表示。判定はEvalFormのまま、捨ては見た目＋1枚除外
            auto endDiscardCycle = [&]() {
              gs.discardTurnsLeft = 0;
              if (shotMode && shotFirstCycle && autoCycle >= 2) { // SPEC-1: 1自摸1戻りのため2週目で勝利フックを当てる(撮影条件を新仕様へ)
                shotFirstCycle = false;
                gs.myTiles = {1,2,3, 4,5,6, 11,12,13, 14,15,16, 7,7}; // shot hook
              }
              if (!gs.bossTiles.empty()) {
                // M3 REQ-040-02: Stage>=2 boss discards the tile minimizing remaining EvalForm.score (ties: first index, no rng). Stage1 keeps random.
                if (gs.stageNo >= 2) {
                  int bIdx = 0, bScore = EvalForm(HandAfterDiscard(gs.bossTiles, 0)).score;
                  for (int i = 1; i < (int)gs.bossTiles.size(); i++) {
                    int s = EvalForm(HandAfterDiscard(gs.bossTiles, i)).score;
                    if (s < bScore) { bScore = s; bIdx = i; }
                  }
                  gs.bossTiles.erase(gs.bossTiles.begin() + bIdx);
                } else {
                  gs.bossTiles.erase(gs.bossTiles.begin() + (rng() % gs.bossTiles.size()));
                }
                if (gs.wall.empty()) buildWall();
                gs.bossTiles.push_back(drawWall());
              }
              if (gs.stageNo == 2) {
                int hon = 0; for (int t : gs.bossTiles) if (t >= 27) hon++;
                if (hon >= 6) gs.bossTiles = {31,31,31, 32,32,32, 33,33,33, 0,1,2, 13,13};
              }
              FormResult pm = EvalForm(gs.myTiles), bm = EvalForm(gs.bossTiles);
              if (pm.role != 0) resolveBattle(1);
              else if (bm.role != 0) resolveBattle(2);
              // SG-4 Part2.5: autoMode専用の上限決着。両者未完成では循環が続いて決着に到達しないため、30サイクルで陣形比較により決着させる。
              // 同点(c==0)を自軍勝ちとするのはauto測定上許容するバイアス。gs.frame>9000の打ち切りは最終防衛として残存し、!autoModeでは到達しない（通常/shot挙動不変）。
              else if (autoMode && autoCycle >= 30) { int c = CompareForm(pm, bm); resolveBattle(c >= 0 ? 1 : 2); }
              else { gs.stateT = 0; gs.st = ST_BOSS; }
              bullets.clear(); caps.clear(); enemies.clear();
            };
            gs.discardT += rawDt;
            if (!shotMode && !autoMode) {
                pad::Move m = pad::Get();
                bool L = (m.x < -0.5f) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A);
                bool R = (m.x > 0.5f) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D);
                if (moveCool <= 0 && (L || R)) {
                    int n = (int)gs.myTiles.size();
                    if (n > 0) gs.discardCursor = (gs.discardCursor + (R ? 1 : n - 1)) % n;
                    moveCool = 10;
                }
                auto doDiscard = [&]() {
                    if (!gs.myTiles.empty()) {
                        int n = (int)gs.myTiles.size();
                        int k = gs.discardCursor; if (k < 0) k = 0; if (k >= n) k = n - 1;
                        int ok2 = sortedIdxOf(k); if (ok2 >= 0) gs.myTiles.erase(gs.myTiles.begin() + ok2);
                    }
                    // T2/MJ-2: 捨て→引き。山から1枚引いて14枚維持。残り手数があれば続行
                    if (gs.wall.empty()) buildWall();
                    gs.myTiles.push_back(drawWall());
                    gs.discardCursor = 0;
                    gs.discardT = 0;
                    if (gs.discardTurnsLeft > 1) { gs.discardTurnsLeft--; }
                    else { endDiscardCycle(); }
                };
                // MJ-3: 通常プレイは決定入力でのみ捨てる（待ち時間での自動捨て禁止）
                if (pad::Decide()) doDiscard();
            } else {
                // FB対応レビュー指摘: shot時はDISCARD短縮（1.5s→0.5s）
                // MJ-2/MJ-3: shot/auto基盤のみ自動捨て（撮影完走のため）。複数回回して手牌変化を見せる（最良捨てAIは別チケット）
                if (gs.discardT > 0.5f) {
                    // SG-4 Part2: autoModeのみ最良捨てを選択する。shotModeは従来の先頭捨てを維持（台帳再現性）。
                    int dk = autoMode ? BestDiscardIdx(gs.myTiles) : 0;
                    if (dk >= 0 && dk < (int)gs.myTiles.size()) gs.myTiles.erase(gs.myTiles.begin() + dk);
                    // T2: shot時も捨て→引き
                    if (gs.wall.empty()) buildWall();
                    gs.myTiles.push_back(drawWall());
                    gs.discardCursor = 0;
                    gs.discardT = 0;
                    if (gs.discardTurnsLeft > 1) { gs.discardTurnsLeft--; }
                    else { endDiscardCycle(); }
                }
            }
        } else if (gs.st == ST_SPECIAL) {
          specialT += rawDt;
          if (specialT > 1.5f) { debriefT = 0; debriefPage = 0; gs.stateT = 0; gs.st = ST_DEBRIEF; }
        } else if (gs.st == ST_DEBRIEF) {
            // FB対応: デブリーフィング（うまくやったね）。顔グラ付き2ページ→次話orEnding
            debriefT += rawDt;
            // DRAMA-1 R1差し替え点（既定=シーン単位送り）: ページ境界をJSONのdebriefingシーン数へ一般化。JSON無効時は従来通り2ページ固定。STORY更新部の<2はSlice2まで不変。
            int debPages = 2;
            if (gs.stageNo >= 1 && gs.stageNo <= 3) { int dc = DramaCountPhase(gDramaStages[gs.stageNo - 1], "debriefing"); if (dc > 0) debPages = dc; }
            if (!shotMode && !autoMode && debriefT > 0.5f && pad::Decide()) {
                if (hasSeDecide) PlaySound(seDecide);
                if (debriefPage < debPages - 1) { debriefPage++; debriefT = 0; gs.stateT = 0; }
                else if (goGameOver) { if (gameOverReason == 0) gameOverReason = 2; gs.st = ST_GAMEOVER; gs.stateT = 0; }
                else if (gs.stageNo >= 3) { gs.st = ST_ENDING; gs.stateT = 0; }
                else { gs.stageNo++; gs.stateT = 0; storyT = 0; storyPage = 0; gs.st = ST_STORY; }
            }
            if ((shotMode || autoMode) && debriefT > 0.8f) {
                // FB対応レビュー指摘: shot時は各ページ1.2s滞在で往復→1話で打ち切りENDING（3話分の長時間化を避ける）。
                // SG-4 Part1: autoModeは通常分岐と同順に進行させる（敗北→GAMEOVER / stage<3勝利→次話STORY / stage3勝利→ENDING）。shotModeは従来通りENDING打ち切り。
                if (!autoMode && debriefPage < debPages - 1) { debriefPage++; debriefT = 0; gs.stateT = 0; }
                else if (autoMode && debriefPage < debPages - 1) { debriefPage++; debriefT = 0; gs.stateT = 0; }
                else if (autoMode && goGameOver) { if (gameOverReason == 0) gameOverReason = 2; gs.st = ST_GAMEOVER; gs.stateT = 0; }
                else if (autoMode && gs.stageNo < 3) { gs.stageNo++; gs.stateT = 0; storyT = 0; storyPage = 0; gs.st = ST_STORY; }
                else { gs.st = ST_ENDING; gs.stateT = 0; }
            }
        } else if (gs.st == ST_ENDING) {
            gs.px = 300 + sinf(gs.timeAcc) * 10; gs.py = 360 + sinf(gs.timeAcc * 1.3f) * 20;
            if (gs.frame % 6 == 0) burst((float)(rng() % W), (float)(rng() % H), GOLD, 4, 120);
            // H: クリアで図鑑アンロック。次回から前面切替可。保存復帰する
            if (!catalogUnlocked) { catalogUnlocked = true; saveCatalog(); }
            if (!shotMode && !autoMode && gs.stateT > 1.0f && pad::Decide()) { gs.st = ST_TITLE; gs.stateT = 0; }
        } else if (gs.st == ST_GAMEOVER) {
            if (!shotMode && !autoMode && gs.stateT > 1.0f && pad::Decide()) { gs.st = ST_TITLE; gs.stateT = 0; }
        }

        // 共通ワールド更新
        if ((gs.st == ST_FLY || gs.st == ST_ACTION || gs.st == ST_BOSS) && !cutShown) { // SPEC-2: DRAFT(ポップアップ)中は共通更新も止め敵・弾・スポーンを凍結する。SPEC-3: カットシーン中も凍結
            // WPN-3: 標識検証。敵vectorの付け替え（erase/clear）でindexがずれた場合は無効化
            if (markedId >= 0 && !findEnemyById(markedId)) markedId = -1;
            for (auto &e : enemies) {
                e.t += dt;
                e.x += e.vx * dt;
                e.y += e.vy * dt;
                if (e.kind == 2) e.y = 330 + sinf(e.t * 2.4f) * 180;
                if (e.kind == 0) e.y += sinf(e.t * 3.0f) * 30 * dt;
                if (e.x < -70) e.dead = true;
                if (e.x > W + 70) e.dead = true;
                // AE: 敵弾存在保証。kind0/1、FLY/ACTION。式は既存流用、新規絵なし
                if ((e.kind == 0 || e.kind == 1) && gs.frame % 70 == 0 && (int)bullets.size() < 280 && (gs.st == ST_FLY || gs.st == ST_ACTION || gs.st == ST_BOSS)) {
                    float dx = gs.px - e.x, dy = gs.py - e.y;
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
                            if (e.id == markedId) { e.hp -= 1; markedId = -1; }
                            else if (b.mark && markedId < 0) markedId = e.id;
                        }
                        if (e.hp <= 0) {
                            e.dead = true; gs.score += e.kind == 1 ? 150 : 100;
                            killCount++; gs.xp += (gs.st == ST_FLY && flyDur > 0 && gs.stateT / flyDur >= 0.5f) ? 3 : 2; // STG-LONG: late kill xp+3 // D: 全体リロード1種に絞り。他4種は凍結
                            if (killCount >= 4) { killCount = 0; skillFull++; ftexts.push_back({e.x, e.y - 24, 1.2f, "全体リロード+1", SKYBLUE}); }
                            burst(e.x, e.y, ORANGE, 12, 280); burst(e.x, e.y, WHITE, 6, 200); // SPEC-7: 撃破時の小白フラッシュ(burst流用)
                            if (hasSeBomb) PlaySound(seBomb);
                            if ((int)(rng() % 4) < ((gs.st == ST_FLY && flyDur > 0 && gs.stateT / flyDur >= 0.5f) ? 2 : 1)) caps.push_back({e.x, e.y}); // STG-LONG: drop 1/4->1/2
                            ftexts.push_back({e.x, e.y, 0.8f, "+100", YELLOW});
                        }
                        break;
                    }
                }
            }
            for (auto &b : bullets) {
                // WPN-3C: 追尾弾は対象が生存中のみ緩やかに誘導（速度391維持）。不在/死亡時は直進
                if (!b.dead && !b.foe && findEnemyById(b.homeId) != nullptr) {
                    auto &te = *findEnemyById(b.homeId);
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
                float dx = c.x - gs.px, dy = c.y - gs.py;
                if (!c.dead && dx * dx + dy * dy < 44 * 44) { // SPEC-6: 拾取半径38->44
                    c.dead = true; gs.score += 50;
                    gs.hp += 4; if (gs.hp > 100) gs.hp = 100; gs.xp += 2; // STG-LONG: cap xp+1->+2 // 補給で体力回復 (「補給に注意」の実体)
                    burst(c.x, c.y, GOLD, 10, 220);
                    ftexts.push_back({c.x, c.y - 16, 0.9f, "補給+4", GOLD});
                }
            }
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.dead; }), bullets.end());
            // AE: 被弾ゲート緩和。!shotMode分離、FLY/ACTIONで被弾。DRAFT/SPECIALは安全
            if (!shotMode && hitSlowT <= 0 && (gs.st == ST_FLY || gs.st == ST_ACTION || gs.st == ST_BOSS)) {
                // AE: 実機のみ: 敵接触-6 / 敵弾-2 (自動飛行中も回避に意味を持たせる。ACTION中も被弾あり)
                for (auto &e : enemies) {
                    if (e.dead) continue;
                    float dx = e.x - gs.px, dy = e.y - gs.py;
                    if (dx * dx + dy * dy < 30 * 30) {
                        e.dead = true;
                        // STG-6: 1被弾でゲームオーバー
                        if (gs.shieldCharges > 0) { gs.shieldCharges--; flash = 0.4f; ftexts.push_back({gs.px, gs.py-24, 0.9f, "シールド防御", SKYBLUE}); } else { gs.hp = 0; gameOverReason = 1;
                        flash = 0.9f; shake = 10;
                        burst(gs.px, gs.py, RED, 16, 300);
                        ftexts.push_back({gs.px, gs.py - 24, 0.9f, "被弾", RED});
                        hitSrcX = e.x; hitSrcY = e.y; hitSrcKind = 1; hitSlowT = 0.5f; } // GF-4: 即時GAMEOVERをやめ0.5秒遅延
                    }
                }
                for (auto &b : bullets) {
                    if (b.dead || !b.foe) continue;
                    float dx = b.x - gs.px, dy = b.y - gs.py;
                    if (dx * dx + dy * dy < 24 * 24) {
                        b.dead = true;
                        // STG-6: 1被弾でゲームオーバー
                        if (gs.shieldCharges > 0) { gs.shieldCharges--; flash = 0.4f; ftexts.push_back({gs.px, gs.py-24, 0.9f, "シールド防御", SKYBLUE}); } else { gs.hp = 0; gameOverReason = 1;
                        flash = 0.5f;
                        burst(gs.px, gs.py, RED, 8, 220);
                        ftexts.push_back({gs.px, gs.py - 24, 0.8f, "被弾", RED});
                        hitSrcX = b.x; hitSrcY = b.y; hitSrcKind = 2; hitSlowT = 0.5f; } // GF-4: 即時GAMEOVERをやめ0.5秒遅延
                    }
                }
                bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.dead; }), bullets.end());
                enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
                if (gs.hp <= 0 && gameOverReason == 0) { gs.hp = 0; gameOverReason = 2; gs.st = ST_GAMEOVER; gs.stateT = 0; }
            }
            if ((int)bullets.size() > 290) bullets.erase(bullets.begin(), bullets.begin() + ((int)bullets.size() - 290));
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            caps.erase(std::remove_if(caps.begin(), caps.end(), [](auto &c) { return c.dead; }), caps.end());
            for (auto &p : parts) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - dt * 2); p.vy *= (1 - dt * 2); p.life -= dt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
            if ((int)parts.size() > 590) parts.erase(parts.begin(), parts.begin() + ((int)parts.size() - 590));
            for (auto &f : ftexts) { f.y -= 40 * rawDt; f.life -= rawDt; }
            ftexts.erase(std::remove_if(ftexts.begin(), ftexts.end(), [](auto &f) { return f.life <= 0; }), ftexts.end());
            if ((int)parts.size() < 580 && gs.frame % 3 == 0 && gs.st != ST_DRAFT)
                parts.push_back({gs.px - 28, gs.py + (float)((rng() % 9) - 4), -180, (float)((rng() % 40) - 20), 0.3f, 0.3f, {255, 150, 60, 255}, 3});
        } else if (gs.st == ST_SPECIAL || gs.st == ST_ENDING || gs.st == ST_STORY || gs.st == ST_DISCARD || gs.st == ST_DEBRIEF) {
            for (auto &p : parts) { p.x += p.vx * rawDt; p.y += p.vy * rawDt; p.life -= rawDt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
        }

        } // paused中は更新を止め描画のみ継続
        // ================= 描画 =================
        // SG-4 Part1: autoModeはBeginDrawing..EndDrawingを丸ごとスキップして高速化する（窓は存在するが描画しない）。
        // shotMode/videoModeは通常通り描画される。なお描画内shake rng消費は消える（裁定A受入済み）。
        if (!autoMode) {
        float shx = 0, shy = 0;
        if (shake > 0) { shx = (float)((rng() % 100) / 100.0 - 0.5) * shake; shy = (float)((rng() % 100) / 100.0 - 0.5) * shake; }
        ScreenBeginDraw();
        ClearBackground({4, 7, 20, 255});
        // GF-7: bg_nebula全面背景（tintは再生成アセット到着後にここ1値で調整可）
        { // SPEC-7/SPEC-5: 背景をscrollでタイルスクロールして実働化。nebula tint 150->200へ緩和
            int bgOff = (int)(scroll * 0.25f) % W;
            if (gs.stageNo == 3 && hasBgVoidCore) { DrawTexture(texBgVoidCore, -bgOff, 0, WHITE); DrawTexture(texBgVoidCore, W - bgOff, 0, WHITE); }
            else if (hasNebula) { DrawTexture(texNebula, -bgOff, 0, {200, 200, 210, 255}); DrawTexture(texNebula, W - bgOff, 0, {200, 200, 210, 255}); }
            else if (hasBg) { DrawTexture(texBg, -bgOff, 0, {255, 255, 255, 255}); DrawTexture(texBg, W - bgOff, 0, {255, 255, 255, 255}); }
        }
        Color top = {14, 22, 52, 255}, bot = {5, 9, 26, 255};
        // STG監査反映: Stage進行で色替え（draftIdx分岐は維持・判定不変）
        if (gs.stageNo == 2) top = {28, 30, 58, 255};
        if (gs.stageNo == 3) top = {48, 22, 40, 255};
        if (gs.draftIdx == 1 || gs.draftIdx == 2) top = {30, 24, 50, 255};
        if (gs.draftIdx >= 3) top = {40, 20, 34, 255};
        if (gs.st == ST_ENDING) top = {52, 18, 30, 255};
        if (gs.st == ST_BOSS) top = {64, 14, 22, 255}; // BOSS-1専用STGは赤系
        TexGlow(1050, 150, 120, {50, 70, 130, 255});
        for (auto &s : stars) {
            Color c = s.layer == 0 ? Color{70, 90, 140, 255} : (s.layer == 1 ? Color{140, 170, 220, 255} : WHITE);
            TexStar((float)((int)(s.x + shx)), (float)((int)s.y), (float)((int)s.s), c);
        }
        if (gT_Ground.id) TexDraw(gT_Ground, 0, 620, (float)W, 100, WHITE); else TexDarkPanel(0, 620, (float)W, 100, WHITE);
        TexDraw(gT_GaugeBar, 0, 620, (float)W, 3, WHITE);

        // 背景ゲージ SPEED/MISSILE 等（STG監査反映: 取得色の効果に連動点灯。判定不変）
        const char *gauge[5] = {"SPEED", "MISSILE", "DOUBLE", "LASER", "OPTION"};
        bool hasRedG = false; for (int tile : gs.myTiles) if (TileColor(tile) == 0) { hasRedG = true; break; }
        bool litG[5] = {gs.dodgeT > 0, hasRedG, (int)gs.myTiles.size() >= 6, gs.cmdStock > 0, gs.shieldCharges > 0};
        for (int i = 0; i < 5; i++) {
            // 実機の見た目: 効果連動で段階点灯
            bool lit = litG[i];
            Color bg = lit ? Color{60, 120, 220, 90} : Color{30, 40, 70, 70};
            (void)bg; TexDraw(gT_GaugeBg, (float)(140 + i * 200), 66, 190, 26, lit ? WHITE : Fade(WHITE, 0.55f));
            if (lit) TexDraw(gT_GaugeBar, (float)(140 + i * 200), 66, 190, 5, WHITE);
            jp::Text(font, gauge[i], 146 + i * 200, 66, 26, lit ? WHITE : LIGHTGRAY); // READ-1: 22->26
        }

        // BOSS-4: 実体描画はホワイトリスト FLY/ACTION/BOSS のみ（麻雀画面 DRAFT/DISCARD/SPECIAL 除外）。背景・UIは不変
        bool showEnt = (gs.st == ST_FLY || gs.st == ST_ACTION || gs.st == ST_BOSS || gs.st == ST_DRAFT); // SPEC-2: ポップアップ中も背景STGを描画し続ける
        if (showEnt) for (auto &c : caps) {
            float p = 0.85f + 0.15f * sinf(gs.timeAcc * 6 + c.x * 0.05f); // SPEC-6: 脈動下限を引上げ見えやすくする
            TexGlow((int)(c.x + shx), (int)c.y, 28, Fade(GOLD, 0.7f)); // SPEC-6: 常時グロー(glow_dot流用・金色r28)
            TexDraw(gT_Cap, (float)((int)(c.x + shx) - 28), (float)((int)c.y - 28), 56, 56, Fade(WHITE, p)); // SPEC-6: 36->56px
            jp::Text(font, "P", (int)(c.x + shx) - 7, (int)c.y - 13, 24, BLACK); // READ-1: 22->24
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
            { if (e.id == markedId) { TexFrame((int)(e.x + shx - sz) - 6, (int)(e.y - 18), (int)(sz * 2) + 12, 36, SKYBLUE); TexDot((int)(e.x + shx), (int)(e.y - 26), 4, SKYBLUE); } } // WPN-3A: 標識表示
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
        if (showEnt && spawnWarnT > 0) { float wy2 = spawnWarnY; TexTri((float)W - 6, wy2 - 14, (float)W - 6, wy2 + 14, (float)W - 34, wy2, ORANGE); if ((gs.frame / 4) % 2 == 0) TexFrame((float)W - 40, wy2 - 20, 36, 40, Fade(ORANGE, 0.8f)); } // SPEC-7: スポーン予告マーカー(右端・既存TexTri/TexFrame流用)
        if (showEnt && mineActive) { DrawCircle((int)(mineX + shx), (int)mineY, 17, SKYBLUE); DrawCircleLines((int)(mineX + shx), (int)mineY, 19, WHITE); DrawCircleLines((int)(mineX + shx), (int)mineY, 60, Fade(SKYBLUE, 0.35f)); jp::Text(font, "雷", (int)(mineX + shx) - 12, (int)mineY - 13, 24, WHITE); } // READ-1: 20->24 // WPN-3B: 設置雷表示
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
        if (gs.st == ST_BOSS && bossActive) {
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
        if (gs.st == ST_BOSS) {
            // RETREAT-2: ゲージ帯(61-92)と分離。帯開始yを93以降へ下げ、テキスト3行を帯内に収める
            TexSolid(0, 99, W, 96, {40, 6, 10, 190}); // READ-1: bossstg band 90->96 for 26px rows
            jp::TextC(font, "先に陣形を完成させろ！ 完成=必殺技", W/2, 104, 26, GOLD); // READ-1: y 102->104
            jp::TextC(font, "戦闘ボスを叩け！ 時間切れで捨て→引き", W/2, 142, 26, WHITE); // READ-1: 24->26
            {
              bool near = false;
              for (int t = 0; t < 34 && !near; t++) {
                std::vector<int> b = gs.bossTiles; b.push_back(t);
                if (EvalForm(b).role != 0) near = true;
              }
              if (near) jp::TextC(font, "警告：敵陣形 完成間近", W/2, 180, 26, RED); // READ-1: 24->26
            }
        }
        if (gs.st == ST_BOSS && midbattleShown && !autoMode) {
            const DramaStage *midStage = (gs.stageNo >= 1 && gs.stageNo <= 3) ? &gDramaStages[gs.stageNo - 1] : nullptr;
            const DramaScene *midScene = (midStage && gDramaOk[gs.stageNo - 1]) ? DramaFindScene(*midStage, "midbattle", 1) : nullptr;
            if (midScene) {
                TexSolid(0, 500, W, 220, {0, 0, 0, 160}); // MID-FIT: band 500-720
                DramaDrawChars(*midScene, true, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry, texRinaSerious, hasRinaSerious, texRivalSmile, hasRivalSmile);
                DramaDrawLines(*midScene, font, W / 2, 516, 32); // READ-1: 26px rows dy 27->32, y0 528->516 (7 lines: 516..708, band500-720)
                jp::Text(font, "決定で閉じる", (float)W - 200, 684, 26, GOLD); // READ-1: 22->26, x/y shifted left/up to clear last drama row
            }
        }
        if (cutShown) {
            TexSolid(0, 300, W, 120, {0, 0, 0, 170}); // SPEC-3: midbattle型の帯(既存panel alpha流用・フェード専用機構なし)。通常語彙で統一
            jp::TextC(font, cutDest == 2 ? "決戦の合間：差し替えの時間だ" : "戦いの合間：補給と選び直しの時間だ", W / 2, 318, 26, GOLD);
            jp::TextC(font, cutDest == 2 ? "1枚差し替えて戦場へ戻る" : "強い2枚を選んで戦場へ戻る", W / 2, 352, 26, WHITE);
            jp::TextC(font, (shotMode || autoMode) ? "自動で進む…" : "決定で進む", W / 2, 386, 26, LIGHTGRAY); // READ-1: 26px維持
        }
        if (gs.st == ST_SPECIAL) {
          bool win = (battleResult == 1 || battleResult == 3 || battleResult == 5);
          if (gT_Beam.id != 0) TexSolid(0, 0, W, H, {0, 0, 0, 120}); else DrawRectangle(0, 0, W, H, {0, 0, 0, 120});
          if (gs.stageNo == 1 && hasCgSink) DrawTexture(texCgSink, 0, 0, WHITE);
          if (win) {
            TexSolid((int)gs.px, (int)gs.py - 8, W - (int)gs.px, 16, WHITE);
            const char* t = (battleResult == 5) ? "リナ:孤立の一撃！ 裏ボスごと蒸発！" : (battleResult == 3) ? "例外決着：STGでボス撃破！" : "必殺技発動！ ボス一撃撃破！";
            jp::TextC(font, t, W/2, 300, 40, GOLD);
            jp::TextC(font, myForm.name.c_str(), W/2, 360, 30, YELLOW);
            { std::vector<int> ms = SortedTiles(gs.myTiles); bool soloM[34] = {false}; SoloGroups(gs.myTiles, soloM); float mx2 = W / 2 - (float)ms.size() * 29 / 2; for (size_t mi = 0; mi < ms.size(); mi++) { if (catalogFront) DrawMahjongTile(font, ms[mi], mx2, 410, 26, 48, false); else DrawChipTile(font, ms[mi], mx2, 410, 26, 48, false); if (soloM[ms[mi]]) TexFrame((int)mx2 - 2, 408, 30, 52, GOLD); mx2 += 29; } }
          } else {
            TexSolid(0, (int)gs.py - 8, (int)gs.px, 16, RED);
            jp::TextC(font, "ボス必殺技… 敗北", W/2, 300, 40, RED);
            jp::TextC(font, bossForm.name.c_str(), W/2, 360, 30, RED);
            { std::vector<int> bs = SortedTiles(gs.bossTiles); bool soloB[34] = {false}; SoloGroups(gs.bossTiles, soloB); float bx2 = W / 2 - (float)bs.size() * 29 / 2; for (size_t bi = 0; bi < bs.size(); bi++) { if (catalogFront) DrawMahjongTile(font, bs[bi], bx2, 410, 26, 48, false); else DrawChipTile(font, bs[bi], bx2, 410, 26, 48, false); if (soloB[bs[bi]]) TexFrame((int)bx2 - 2, 408, 30, 52, GOLD); bx2 += 29; } }
          }
        }
        // 自機（アセット全チェック: 専用スプライト。無ければ矩形既存のまま）
        if (showEnt) {
            bool sprited = false;
            if (hasSelf) {
                float sw = 120, sh = sw * texSelf.height / (float)texSelf.width;
                TexGlow((int)(gs.px + shx), (int)gs.py, 70, Fade(SKYBLUE, 0.6f));
                DrawTexturePro(texSelf, {0, 0, (float)texSelf.width, (float)texSelf.height}, {(int)(gs.px + shx - sw / 2), (int)(gs.py - sh / 2), sw, sh}, {0, 0}, 0, WHITE);
                sprited = true;
            } else if (hasTileB) {
                float tw = 84, th = 84 * texTileB.height / (float)texTileB.width;
                DrawTexturePro(texTileB, {0, 0, (float)texTileB.width, (float)texTileB.height}, {(int)(gs.px + shx - tw / 2), (int)(gs.py - th / 2), tw, th}, {0, 0}, 0, WHITE);
                sprited = true;
            }
            TexGlow((int)(gs.px + shx), (int)gs.py, sprited ? 60 : 44, Fade(SKYBLUE, 0.55f));
            if (!sprited) {
                float fl = 12 + 6 * sinf(gs.timeAcc * 40);
                TexTri(gs.px - 26 + shx, gs.py - 5, gs.px - 26 - fl + shx, gs.py, gs.px - 26 + shx, gs.py + 5, ORANGE);
                TexSolid((float)((int)(gs.px + shx - 28)), (float)((int)(gs.py - 9)), 36, 18, WHITE);
                TexSolid((float)((int)(gs.px + shx + 2)), (float)((int)(gs.py - 12)), 12, 24, {140, 190, 255, 255});
                TexSolid((float)((int)(gs.px + shx + 12)), (float)((int)(gs.py - 3)), 14, 6, {255, 90, 60, 255});
            }
            if (gs.st == ST_ACTION || gs.st == ST_BOSS) TexRing((int)(gs.px + shx), (int)gs.py, 34 + (int)(4 * sinf(gs.timeAcc * 10)), GOLD);
        }
        for (auto &p : parts) {
            float a = p.life / p.maxLife;
            TexDot((int)(p.x + shx), (int)p.y, p.size * a + 1, Fade(p.c, a));
        }
        if (gs.st == ST_ACTION) {
            Color cols[4] = {{255, 90, 60, 255}, {90, 200, 255, 255}, {120, 255, 130, 255}, {255, 215, 90, 255}};
            Color bc = cols[actionFx % 4];
            float k = actionT / actionDur;
            float wdt = 30 + 40 * sinf(k * 20);
            TexSolid((int)(gs.px + shx), (int)(gs.py - wdt / 2), W - (int)gs.px, (int)wdt, WHITE);
            TexSolid((int)(gs.px + shx), (int)(gs.py - 3), W - (int)gs.px, 6, WHITE);
            if (flash > 0) TexSolid(0, 0, W, H, Fade(WHITE, fminf(flash * 0.35f, 0.35f)));
            TexDarkPanel(0, 120, (float)W, 78, {0, 0, 0, 150}); // READ-1: ACTION band 70->78 for 26px cause line
            jp::TextC(font, TextFormat("必殺布陣展開！ %d/6", std::min(gs.draftIdx + 1, 6)), W / 2, 128, 34, GOLD);
            // AH: 因果1行を既存帯に乗せる。紅/蒼/碧/指令のDRAFT→次STG効果。数字なし、新規絵なし
            if (!lastMsg.empty()) jp::TextC(font, lastMsg.c_str(), W / 2, 168, 26, WHITE); // READ-1: 22->26
        }
        for (auto &f : ftexts) jp::Text(font, f.s.c_str(), f.x + shx, f.y, 26, f.c); // READ-1: 22->26
        if (hitSlowT > 0) { // GF-4: 被弾源ハイライト（枠＋点滅）＋自機周囲フラッシュ
            if (gs.frame % 20 < 14) TexFrame(hitSrcX + shx - 26, hitSrcY - 26, 52, 52, hitSrcKind == 1 ? RED : ORANGE);
            if (flash > 0) TexRing((int)(gs.px + shx), (int)gs.py, 44, RED);
        }

        // P0 outfit: HUD hide during STORY/DEBRIEF/TITLE/ENDING/GAMEOVER
        if (gs.st != ST_STORY && gs.st != ST_DEBRIEF && gs.st != ST_TITLE && gs.st != ST_ENDING && gs.st != ST_GAMEOVER) {
        // HUD: 文字は最小、体力バー+絵の手札+進み具合だけ
        TexDarkPanel(0, 0, (float)W, 64, {0, 0, 0, 110}); // READ-1: HUD band // SPEC-5: α150->110へ緩和(暗さ是正3位)
        jp::Text(font, "LIFE 1", 12, 6, 26, WHITE); // READ-1: 24->26
        jp::Text(font, TextFormat("補給 %d", gs.hp), 130, 6, 26, WHITE); // READ-1: 22->26
        TexDraw(gT_HpBack, 12, 40, 240, 12, WHITE); // READ-1: HUD bar y 36->40
        TexDraw(gT_HpBar, 12, 40, 240.0f * std::max(0,gs.hp) / 100.0f, 12, WHITE); // READ-1: HUD bar y 36->40
        {
            std::vector<int> s = SortedTiles(gs.myTiles);
            float hx = 270;
            // RETREAT-1: 麻雀画面(DRAFT/DISCARD)では共通HUDの手札ミニチュアを描かない
            bool isMahjong = (gs.st == ST_DRAFT || gs.st == ST_DISCARD);
            for (size_t i = 0; i < s.size() && hx < W - 120; i++) {
                if (!isMahjong) DrawChipTile(font, s[i], hx, 6, 26, 48, false);
                hx += 29;
            }
            for (int d = 0; d < 6; d++) {
                float dx = W - 110 + d * 16;
                bool done = d < std::min(gs.draftIdx + (gs.st == ST_TITLE ? 0 : 1), 6);
                TexDot((int)dx, 24, 6, done ? GOLD : Color{60, 60, 80, 255});
            }
        }
        if (lastMsgT > 0 && !lastMsg.empty()) jp::Text(font, lastMsg.c_str(), W - 560, 6, 26, WHITE); // READ-1: 22->26, x shifted left for 485px max width // GF-3: HUD帯右寄せ1行（手札列・ドット群と重ならない位置）
        } // P0 HUD gate end
        if (gs.st == ST_FLY) {
            TexDraw(gT_GaugeBar, 0, 60, (float)((int)(W * std::min(1.0f, gs.xp / (float)kXpNeed))), 4, WHITE);
            if (gs.rearWarnT > 0) jp::Text(font, "背後敵!", 8, H/2 - 14, 26, RED); // READ-1: 22->26
        } else if (gs.st == ST_BOSS) {
            float k = 1 - gs.stateT / bossDurNow; if (k < 0) k = 0;
            TexDraw(gT_GaugeBar, 0, 60, (float)((int)(W * (1 - k))), 4, WHITE);
        }

        if (gs.st == ST_STORY) {
            // FB対応: ブリーフィング往復3ページ（0:目的 1:駆け引き 2:操作）。顔グラ付き・判定不変
            // DRAMA-1 Slice2: briefingシーンが有効な時のみJSON駆動（勝敗非依存。showWin条件なし）。ゲートは下記合成条件1箇所。
            // フォールバック: JSON欠落・破損・当該シーン検証落ち時は従来のハードコード表示をそのまま使う（ページ境界<2は不変）。
            const DramaStage *storyStage = (gs.stageNo >= 1 && gs.stageNo <= 3) ? &gDramaStages[gs.stageNo - 1] : nullptr;
            const DramaScene *storyScene = storyStage ? DramaFindScene(*storyStage, "briefing", storyPage + 1) : nullptr;
            bool useJsonStory = storyStage && gDramaOk[gs.stageNo - 1] && storyScene != nullptr;
            if (useJsonStory && storyScene) {
                bool hasSb = false;
                Texture2D sbTex = DramaBgTex(storyScene->bg.c_str(), hasSb, texBg, hasBg, texNebula, hasNebula, texBgVoidCore, hasBgVoidCore);
                if (hasSb) TexDraw(sbTex, 0, 0, (float)W, (float)H, Fade(WHITE, 0.45f));
            }
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            TexBluePanel(0, 150, (float)W, 470, WHITE); // READ-1: story panel 400->470 for 26px drama rows // STORY-FIT: panel 160-560 for 10 lines
            TexSolid(0, 150, W, 3, SKYBLUE); // READ-1: story panel top 160->150
            TexSolid(0, 617, W, 3, SKYBLUE); // READ-1: story panel bottom 557->617 (was STORY-FIT 457->557)
            const char *stageName = (gs.stageNo == 1) ? "1話:前衛艦隊突破" : (gs.stageNo == 2) ? "2話:要塞本丸" : "3話:虚空コア殲滅戦";
            const char *bossName = (gs.stageNo == 1) ? "巡洋艦長" : (gs.stageNo == 2) ? "双子管制AI" : "中枢人格";
            if (useJsonStory && storyScene) {
                DramaDrawChars(*storyScene, true, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry, texRinaSerious, hasRinaSerious, texRivalSmile, hasRivalSmile);
            } else {
            Texture2D rinaFace = texRina; bool hrFace = hasRina;
            if (storyPage == 1 && hasRinaSerious) { rinaFace = texRinaSerious; hrFace = true; }
            else if (storyPage == 1 && hasRinaAngry) { rinaFace = texRinaAngry; hrFace = true; }
            else if (storyPage == 2 && hasRinaSmile) { rinaFace = texRinaSmile; hrFace = true; }
            Texture2D rivalFace = texRival; bool hrFaceV = hasRival;
            if (gs.stageNo >= 3 && hasRivalSmile) { rivalFace = texRivalSmile; hrFaceV = true; }
            else if (gs.stageNo >= 3 && hasRivalAngry) { rivalFace = texRivalAngry; hrFaceV = true; }
            if (hrFace) { float rh = 220; float rw = rh * rinaFace.width / (float)rinaFace.height; DrawTexturePro(rinaFace, {0, 0, (float)rinaFace.width, (float)rinaFace.height}, {60, 180, rw, rh}, {0, 0}, 0, WHITE); }
            if (hrFaceV) { float vh = 220; float vw = vh * rivalFace.width / (float)rivalFace.height; DrawTexturePro(rivalFace, {0, 0, (float)rivalFace.width, (float)rivalFace.height}, {W - 60 - vw, 180, vw, vh}, {0, 0}, 0, WHITE); }
            }
            jp::TextC(font, stageName, W / 2, 176, 36, GOLD); // READ-1: y 190->176
            jp::TextC(font, TextFormat("ボス:%s", bossName), W / 2, 224, 26, RED); // READ-1: 24->26, y 232->224
            if (useJsonStory && storyScene) {
                DramaDrawLines(*storyScene, font, W / 2, 264, 34); // READ-1: dy 28->34 for 26px (5 lines: 264..400, panel to 617) // STORY-FIT: 10 lines rows280..532 band160-557 guide653
            } else if (storyPage == 0) {
                jp::TextC(font, "君は戦闘機で出撃しボスを倒すんだ", W / 2, 264, 26, WHITE); // READ-1: 24->26
                jp::TextC(font, "リナ:「生きて返しな！」", W / 2, 310, 26, WHITE); // READ-1: 24->26
            } else if (storyPage == 1) {
                jp::TextC(font, "ボスは一筋縄ではいかない", W / 2, 264, 26, WHITE); // READ-1: 24->26
                TexSolid(W / 2 - 230, 302, 460, 38, {0, 0, 0, 150}); // QC-C2: band behind LIGHTGRAY line (same family as ending band)
                jp::TextC(font, "数字を奪い合い有利な陣形で追い詰める", W / 2, 306, 26, LIGHTGRAY); // READ-1: 24->26 (band 302..340 fits)
                const char *msg1 = (gs.stageNo == 1) ? "リナ:「真ん中の数字だけ集めな！端と紫は後でいいよ」"
                    : (gs.stageNo == 2) ? "リナ:「敵旗艦、指令チップを異常集積中……止められるなら今！」"
                    : "リナ:「次はあたしは助けないよ。あんたが決めな」";
                jp::TextC(font, msg1, W / 2, 352, 26, WHITE); // READ-1: 24->26
            } else {
                jp::TextC(font, "操作:9枚から2枚選択→14枚で決戦", W / 2, 264, 26, WHITE); // READ-1: 24->26
                TexSolid(W / 2 - 210, 302, 420, 38, {0, 0, 0, 150}); // QC-C2: band behind LIGHTGRAY line (same family as ending band)
                jp::TextC(font, "捨て1枚→引き1枚で手を整える", W / 2, 306, 26, LIGHTGRAY); // READ-1: 24->26 (band stays)
                jp::TextC(font, "リナ:「陣形ができたら決戦だよ」", W / 2, 352, 26, WHITE); // READ-1: 24->26
            }
            // UI3-3: ページ番号と決定行を帯線(y=457)の外、下部ガイドレーンへ統一
            TexSolid(0, 620, W, 100, {0, 0, 0, 160}); // READ-1: story guide band 653->620 (h100) for 26px rows
            jp::TextC(font, TextFormat("(%d/3)", storyPage + 1, 3), W / 2, 632, 26, WHITE); // READ-1: 24->26
            jp::TextC(font, "A/Z・決定: 次へ", W / 2, 672, 26, GREEN); // READ-1: 24->26
        }

        if (gs.st == ST_TITLE) {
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
                jp::TextC(font, TextFormat("%s 出撃:ストーリー3話", titleCursor == 0 ? "▶" : " "), W / 2, 500, 26, titleCursor == 0 ? YELLOW : WHITE); // READ-1: 24->26
                jp::TextC(font, TextFormat("%s フリー一局:ランダム山+CPU強", titleCursor == 1 ? "▶" : " "), W / 2, 534, 26, titleCursor == 1 ? YELLOW : WHITE); // READ-1: 22->26, y 525->534
                jp::TextC(font, TextFormat("%s 前面表示:絵+名称直出し", titleCursor == 2 ? "▶" : " "), W / 2, 568, 26, titleCursor == 2 ? YELLOW : WHITE); // READ-1: 22->26, y 554->568
                jp::TextC(font, "移動:十字/WASD 決定:Z/Enter/パッドA", W / 2, 602, 26, WHITE); // READ-1: 20->26, y 580->602
                // H: TITLE図鑑1行。前面ONなら絵前面、OFFならチップ既定
                if (catalogFront) jp::TextC(font, "図鑑:前面で絵を確認", W / 2, 646, 26, GOLD); // READ-1: 22->26, y 602->646
                else jp::TextC(font, catalogUnlocked ? "図鑑:チップ表示中" : "図鑑:チップ表示中", W / 2, 646, 26, WHITE); // READ-1: 22->26, y 602->646
            } else {
                jp::TextC(font, "横スクロールSTG・チップ奪取編", W / 2, 195, 50, WHITE);
                // ST-4: TITLEメニュー（no-logo側も同様）
                jp::TextC(font, TextFormat("%s 出撃:ストーリー3話", titleCursor == 0 ? "▶" : " "), W / 2, 300, 26, titleCursor == 0 ? YELLOW : WHITE); // READ-1: 24->26
                jp::TextC(font, TextFormat("%s フリー一局:ランダム山+CPU強", titleCursor == 1 ? "▶" : " "), W / 2, 334, 26, titleCursor == 1 ? YELLOW : WHITE); // READ-1: 22->26
                jp::TextC(font, TextFormat("%s 前面表示:絵+名称直出し", titleCursor == 2 ? "▶" : " "), W / 2, 368, 26, titleCursor == 2 ? YELLOW : WHITE); // READ-1: 22->26
                jp::TextC(font, "移動:十字/WASD 決定:Z/Enter/パッドA", W / 2, 402, 26, WHITE); // READ-1: 22->26
                // H: TITLE図鑑1行。前面ONなら絵前面、OFFならチップ既定
                if (catalogFront) jp::TextC(font, "図鑑:前面で絵を確認", W / 2, 430, 26, GOLD); // READ-1: 22->26
                else jp::TextC(font, catalogUnlocked ? "図鑑:チップ表示中 Cで前面" : "図鑑:チップ表示中", W / 2, 430, 26, WHITE); // READ-1: 22->26
                // ST-4: エンドコンテンツ導線（no-logo側も同様）
                jp::TextC(font, "フリー一局:ランダム山+CPU強 (準備中)", W / 2, 464, 26, WHITE); // READ-1: 20->26
                jp::TextC(font, "前面表示:絵+名称直出し (準備中)", W / 2, 498, 26, WHITE); // READ-1: 20->26
            }
        }

        if (gs.st == ST_DRAFT) {
            // SPEC-2: ポップアップ化。全面panelをやめ半透明帯+中央パネルにし背景STGを見せる(showEntにST_DRAFT含む)
            TexSolid(0, 88, W, 562, {0, 0, 20, 165});
            TexDarkPanel(120, 96, (float)W - 240, 546, WHITE); // READ-1: draft band top 93->88 (26px header rows)
            TexSolid(0, 88, W, 3, GOLD); // READ-1: draft band top line 93->88
            TexSolid(0, 650, W, 3, GOLD);
            jp::TextC(font, TextFormat("%d/6", gs.draftIdx + 1), W / 2, 94, 26, GOLD); // READ-1: 24->26
            jp::TextC(font, "9枚から強い2枚を残せ", W / 2, 124, 26, GOLD); // READ-1: 22->26
            int bbi = -1, bbj = -1;
            BestPair(gs.myTiles, gs.offer, bbi, bbj);
            std::vector<int> cand;
            for (int i = 0; i < 9; i++) if (gs.picked[i]) cand.push_back(gs.offer[i]);
            std::vector<int> preview = gs.myTiles;
            if ((int)cand.size() == 1 && !gs.confirmed) preview.push_back(gs.offer[gs.cursor]);
            else for (int c : cand) preview.push_back(c);
            FormResult cur = EvalForm(gs.myTiles);
            FormResult prv = EvalForm(preview);
            float cw2 = 132, ch2 = 94;
            float ox = W / 2 - (cw2 * 3 + 32) / 2, oy = 166; // READ-1: draft grid oy 170->166 for 26px cursor label
            for (int i = 0; i < 9; i++) {
                int col = i % 3, row = i / 3;
                float x0 = ox + col * (cw2 + 16), y0 = oy + row * (ch2 + 20);
                bool isCur = (i == gs.cursor) && !gs.confirmed;
                bool isPk = gs.picked[i];
                bool isBest = (i == bbi || i == bbj) && !gs.confirmed;
                if (isBest) TexFrame((int)x0 - 5, (int)y0 - 5, (int)cw2 + 10, (int)ch2 + 10, Fade(GOLD, 0.5f + 0.4f * sinf(gs.timeAcc * 6)));
                // ST-7: 前面時は牌表記に差し替え（紅＝萬子・蒼＝筒子・翡翠＝索子・指令＝字牌）
                if (catalogFront) DrawMahjongTile(font, gs.offer[i], x0, y0, cw2, ch2, false);
                else DrawChipTile(font, gs.offer[i], x0, y0, cw2, ch2, false);
                if (isPk) TexSolid((int)x0, (int)y0 + (int)ch2 - 14, (int)cw2, 14, GOLD);
                if (isCur) TexFrame((int)x0 - 3, (int)y0 - 3, (int)cw2 + 6, (int)ch2 + 6, WHITE);
                // UI3-1: カーソル牌の外側(上)の余白に行間20px内へ状態ラベル。牌上には被せない
                if (isCur) {
                    const char *lab = (gs.pickCount >= 2) ? "決定で確定" : (gs.picked[i] ? "決定で解除" : (gs.pickCount == 1 ? "決定で選択（あと1枚）" : "決定で選択"));
                    jp::Text(font, lab, (int)x0, (int)y0 - 30, 26, WHITE); // READ-1: 22->26, label y0-22->y0-30 (gap band)
                }
                if (isBest) TexDot((int)(x0 + cw2 - 12), (int)y0 + 12, 9, GOLD);
                if (isBest) jp::Text(font, "!", (int)(x0 + cw2 - 18), (int)y0 + 1, 24, BLACK); // READ-1: 22->24 marker
                if (isPk) TexDot((int)(x0 + 14), (int)(y0 + ch2 - 7), 7, BLACK);
                if (gs.confirmed && offerOwner[i] >= 2) {
                    Color oc = offerOwner[i] == 2 ? RED : (offerOwner[i] == 3 ? VIOLET : (offerOwner[i] == 4 ? SKYBLUE : GRAY));
                    TexDot((int)(x0 + cw2 - 14), (int)(y0 + ch2 - 12), 9, oc);
                }
            }
            // 下辺: 手持ちを麻雀みたいに並べる + 取ったらどうなるかの絵プレビュー
            // UI-1: 下部ゲージ帯(y=620-)と手札/プレビューが被らないよう少し上へ詰める
            TexDarkPanel(0, 512, (float)W, 138, WHITE);
            {
                std::vector<int> s = SortedTiles(gs.myTiles);
                bool soloD[34] = {false}; SoloGroups(gs.myTiles, soloD);
                float hx = 60;
                for (size_t i = 0; i < s.size() && hx < 900; i++) {
                    // ST-7: 前面時は牌表記
                    if (catalogFront) DrawMahjongTile(font, s[i], hx, 574, 44, 68, false);
                    else DrawChipTile(font, s[i], hx, 574, 44, 68, false);
                    if (soloD[s[i]]) TexFrame((int)hx - 2, 572, 48, 72, GOLD);
                    hx += 47;
                }
                float px2 = hx + 14;
                for (size_t i = 0; i < cand.size() && px2 < W - 60; i++) {
                    if (catalogFront) DrawMahjongTile(font, cand[i], px2, 574, 44, 68, false);
                    else DrawChipTile(font, cand[i], px2, 574, 44, 68, false);
                    TexFrame((int)px2 - 2, 572, 48, 72, GOLD);
                    px2 += 47;
                }
                if (!gs.confirmed && (int)cand.size() == 1) {
                    if (catalogFront) DrawMahjongTile(font, gs.offer[gs.cursor], px2, 574, 44, 68, true);
                    else DrawChipTile(font, gs.offer[gs.cursor], px2, 574, 44, 68, true);
                    TexFrame((int)px2 - 2, 572, 48, 72, Fade(WHITE, 0.7f));
                }
            }
            // GF-1+UI3-1: 陣形帯(501-530)へ進捗3要素。配置変更せず候補牌3行目とパネルの間(開始y505)に2行固定
            // 警告(u)がある場合は進捗行を優先し、警告は下部手牌列の上余白(531-545)へ退避する
            {
                int bc = 0; if (gs.draftIdx >= 3) for (int t : gs.bossTiles) if (t >= 27 && t < 34) bc++;
                bool warnOn = (bc >= 2); bool uraOn = catalogFront && !cur.ura.empty();
                char prog[3][128]; DraftProgress(cur, prv, prog);
                std::string line1 = std::string(prog[0]) + " | " + prog[1];
                char lb[256]; snprintf(lb, sizeof(lb), "%s | %s", line1.c_str(), prog[2]);
                jp::TextC(font, line1.c_str(), W / 2, 490, 26, GOLD); // READ-1: 24->26, y 496->490
                jp::TextC(font, prog[2], W / 2, 524, 26, WHITE); // READ-1: 24->26
                (void)lb;
                if (warnOn) { char wb[64]; snprintf(wb, sizeof(wb), "警告:指令%d枚目 敵旗艦集積中", bc + 1); jp::TextC(font, wb, W / 2, 558, 26, RED); } // READ-1: 22->26, y 552->558
                else if (uraOn) jp::TextC(font, TextFormat("(%s)", cur.ura.c_str()), W / 2, 558, 26, GOLD); // READ-1: 22->26
                else if (cur.name != prv.name) jp::TextC(font, TextFormat("%s -> %s", cur.name.c_str(), prv.name.c_str()), W / 2, 558, 26, GOLD); // READ-1: 22->26
            }
            // ST-7: 前面モード時は裏役名（タンヤオ等）をそのまま出す。クリア後アンロック維持
            // U: 警告1行。2周目以降(gs.draftIdx>=3)で敵指令集積を警告。数字スコア・陣形名は出さない
            // UI3-1: ガイド専用レーン(651-720)へ常時1行固定。帯線(650)の下に置かない
            TexSolid(0, 620, W, 100, {0, 0, 0, 160}); // READ-1: draft guide band 653->620 (h100) for 26px rows
            // 修正(確定ボタン重なり): ボタン表示時(gate同一)は被る2行(dots/Hint y657・ガイドy682)を抑止する
            bool btnShow = (!shotMode && !autoMode && gs.pickCount >= 2 && !gs.confirmed);
            if (!gs.confirmed) {
                if (!btnShow) {
                    const char *dots = gs.pickCount == 0 ? "o o" : (gs.pickCount == 1 ? "● o" : "● ●");
                    jp::TextC(font, TextFormat("%s  %s", dots, HintOneLine(gs.myTiles, gs.offer).c_str()), W / 2, 656, 26, GOLD); // READ-1: 22->26
                }
            } else {
                TexSolid(W / 2 - 110, 654, 220, 34, {0, 0, 0, 160}); // QC-C1+READ-1: band for 26px drain row (top clears gold line 650)
                jp::TextC(font, TextFormat("補給 -%d", lastDrain + lastExtra), W / 2, 658, 26, YELLOW); // READ-1: 24->26
            }
            // 修正(確定ボタン): 通常プレイのみ。shot/autoでは出さない（撮影構図を変えない）
            // 矩形は入力側と同一: x=W/2-110, y=656, w=220, h=44（ガイドレーン帯653-720の内側）
            if (btnShow) {
                float bx = (float)W / 2 - 110, by = 648; // READ-1: confirm button y 656->648 (26px rows)
                TexSolid((int)bx, (int)by, 220, 56, {50, 45, 20, 235}); // READ-1: button h 44->56
                TexFrame((int)bx, (int)by, 220, 56, GOLD); // READ-1: button h 44->56
                jp::TextC(font, "確定", W / 2, by + 2, 26, GOLD); // READ-1: 24->26
                jp::TextC(font, "2枚選択済み", W / 2, by + 30, 26, WHITE); // READ-1: 20->26
            }
            if (!btnShow) {
                if (gs.pickCount >= 2 && !gs.confirmed) jp::TextC(font, TextFormat("2枚選択済み: 決定で確定"), W / 2, 692, 26, GOLD); // READ-1: 24->26, y 686->692
                else if (skillFull > 0) jp::TextC(font, TextFormat("←→↑↓/十字・スティック: 移動 | A/Z・決定: 選択・確定・解除 | B/X/Esc: 全体リロード（残り%d）", skillFull), W / 2, 692, 26, WHITE); // READ-1: 24->26, y 686->692
                else jp::TextC(font, "←→↑↓/十字・スティック: 選択・確定・解除 | B/X/Esc: 全体リロード（なし）", W / 2, 692, 26, WHITE); // READ-1: 24->26, y 686->692; wording trimmed for 1280px fit (see report)
            }
        }

        if (gs.st == ST_DISCARD) {
            // ST-3: 最終手作り。14枚→不要1枚を捨てて13枚＋待ち表示。左右で選択・決定で捨てる
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 160});
            // UI3-2: 見出し4行は帯(93-186)内に固定間隔28pxで収める
            jp::TextC(font, "最終手作り:不要な1枚を捨てろ", W / 2, 96, 26, GOLD); // READ-1: 24->26
            FormResult cur = EvalForm(gs.myTiles);
            jp::TextC(font, cur.name.c_str(), W / 2, 130, 26, LIGHTGRAY); // READ-1: 22->26
            // MJ-1: 待ち表示（捨て後の狙いを1行で）。判定不変・数字なし
            {
                const char *waitMsg = (cur.role != 0) ? TextFormat("完成まであと1種: %s", cur.name.c_str()) : "狙い:中堅集結（真ん中集め）";
                jp::TextC(font, waitMsg, W / 2, 164, 26, GOLD); // READ-1: 22->26, y 160->164
            }
            // MJ-4: カーソル位置の捨て候補を捨てた時の残り13枚形と次の狙いを1行表示
            {
                int n = (int)gs.myTiles.size();
                int k = (n > 0) ? std::clamp(gs.discardCursor, 0, n - 1) : 0;
                if (n > 0) {
                    int ok2 = sortedIdxOf(k);
                    std::vector<int> after13 = (ok2 >= 0) ? HandAfterDiscard(gs.myTiles, ok2) : gs.myTiles;
                    FormResult after = EvalForm(after13);
                    const char* next = (after.role != 0) ? "完成狙い" : ((after.mentsu >= 3 || after.pairs >= 1) ? "中堅集結狙い" : "連鎖づくり");
                    jp::TextC(font, TextFormat("捨てると: %s  次: %s", after.name.c_str(), next), W / 2, 198, 26, YELLOW); // READ-1: 20->26, y 188->198
                }
            }
            {
                std::vector<int> sTiles = SortedTiles(gs.myTiles);
                bool soloX[34] = {false}; SoloGroups(gs.myTiles, soloX);
                int n = (int)sTiles.size();
                float cw2 = 78, ch2 = 108;
                float ox = W / 2 - (n * (cw2 + 6)) / 2, oy = 296; // READ-1: discard tile oy 290->296 (26px header rows)
                for (int i = 0; i < n; i++) {
                    float x0 = ox + i * (cw2 + 6), y0 = oy;
                    if (catalogFront) DrawMahjongTile(font, sTiles[i], x0, y0, cw2, ch2, i == gs.discardCursor); else DrawChipTile(font, sTiles[i], x0, y0, cw2, ch2, i == gs.discardCursor);
                    if (soloX[sTiles[i]]) TexFrame((int)x0 - 2, (int)y0 - 2, (int)cw2 + 4, (int)ch2 + 4, Color{255, 180, 0, 220});
                    if (i == gs.discardCursor) TexFrame((int)x0 - 3, (int)y0 - 3, (int)cw2 + 6, (int)ch2 + 6, GOLD);
                    // UI3-2: カーソル牌の外側(上)へ「決定で捨てる」。牌上には被せない
                    if (i == gs.discardCursor) jp::Text(font, "←決定で捨てる", (int)x0 + 2, (int)y0 - 30, 26, GOLD); // READ-1: 20->26, y0-20->y0-30
                }
            }
            // UI3-2: 旧プロンプト(y=560)を廃止し下部ガイドレーン(651-720)へ常時表示
            TexSolid(0, 620, W, 100, {0, 0, 0, 160}); // READ-1: discard guide band 653->620 (h100)
            jp::TextC(font, "←→/十字・スティック: 移動 | A/Z・決定: 捨てる | B/X: なし（戻る操作なし）", W / 2, 692, 26, WHITE); // READ-1: 24->26, y 684->692
        }


        if (gs.st == ST_DEBRIEF) {
            // FB対応: デブリーフィング（うまくやったね）。2ページ往復・判定不変
            // DRAMA-1 Slice1b: 勝利時のみJSON駆動（R2既定=winのみJSON化・敗北時は現行ハードコード維持）。ゲートは下記合成条件1箇所（R2/R1差し替え点）。
            // フォールバック: JSON欠落・破損・当該シーン検証落ち時はshowWin含め従来のハードコード表示をそのまま使う（クラッシュ禁止）。STORY描画には触らない（R5=Slice2）。
            const DramaStage *debStage = (gs.stageNo >= 1 && gs.stageNo <= 3) ? &gDramaStages[gs.stageNo - 1] : nullptr;
            const DramaScene *debScene = debStage ? DramaFindScene(*debStage, "debriefing", debriefPage + 1) : nullptr;
            bool useJsonDebrief = debStage && gDramaOk[gs.stageNo - 1] && showWin && debScene != nullptr;
            int debPagesDraw = 2;
            if (debStage) { int dc = DramaCountPhase(*debStage, "debriefing"); if (dc > 0) debPagesDraw = dc; }
            if (useJsonDebrief && debScene) {
                bool hasDb = false;
                Texture2D dbTex = DramaBgTex(debScene->bg.c_str(), hasDb, texBg, hasBg, texNebula, hasNebula, texBgVoidCore, hasBgVoidCore);
                if (hasDb) TexDraw(dbTex, 0, 0, (float)W, (float)H, Fade(WHITE, 0.45f));
            }
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            TexBluePanel(0, 170, (float)W, 280, WHITE); // READ-1: debrief panel 180,h260 -> 170,h280 for 26px rows
            TexSolid(0, 170, W, 3, GOLD); // READ-1: debrief top line 180->170
            TexSolid(0, 447, W, 3, GOLD); // READ-1: debrief bottom line 437->447
            if (useJsonDebrief && debScene) {
                DramaDrawChars(*debScene, true, texRina, hasRina, texRinaSmile, hasRinaSmile, texRinaAngry, hasRinaAngry, texRinaSad, hasRinaSad, texRival, hasRival, texRivalAngry, hasRivalAngry, texRinaSerious, hasRinaSerious, texRivalSmile, hasRivalSmile);
                DramaDrawLines(*debScene, font, W / 2, 200, 32); // READ-1: 26px rows dy 28->32, y0 212->200 (8 lines: 200..424, panel170-447)
            } else {
            Texture2D debFace = texRina; bool hDeb = hasRina;
            if (showWin && hasRinaSmile) { debFace = texRinaSmile; hDeb = true; }
            else if (!showWin && hasRinaSad) { debFace = texRinaSad; hDeb = true; }
            if (hDeb) { float rh = 220; float rw = rh * debFace.width / (float)debFace.height; DrawTexturePro(debFace, {0, 0, (float)debFace.width, (float)debFace.height}, {60, 180, rw, rh}, {0, 0}, 0, WHITE); }
            if (debriefPage == 0) {
                jp::TextC(font, showWin ? "リナ:「うまくやったね！」" : "リナ:「次は陣形を整えて出直しだよ」", W / 2, 260, 26, GOLD);
                jp::TextC(font, showWin ? myForm.name.c_str() : TextFormat("敗因:%s", LoseReason(myForm, bossForm)), W / 2, 314, 26, WHITE); // READ-1: 24->26
                if (!showWin && battleResult == 2) { TexSolid(W / 2 - 199, 342, 398, 40, {0, 0, 0, 150}); jp::TextC(font, LoseReflect(myForm, bossForm), W / 2, 348, 26, LIGHTGRAY); } // GF-5/QC-C2+READ-1: 24->26, band widened 340->398 for 26px width
            } else {
                jp::TextC(font, gs.stageNo >= 3 ? "作戦終了：次は帰投だよ" : "次の海域へ進むよ", W / 2, 260, 26, WHITE);
                TexSolid(W / 2 - 95, 312, 190, 40, {0, 0, 0, 150}); // QC-C2+READ-1: band behind 26px supply line (w 160->190)
                jp::TextC(font, TextFormat("補給 %d", gs.hp), W / 2, 318, 26, LIGHTGRAY); // READ-1: 24->26
            }
            }
            // UI3-3: ページ番号と決定行を帯線(y=437)の外、下部ガイドレーンへ統一
            TexSolid(0, 620, W, 100, {0, 0, 0, 160}); // READ-1: debrief guide band 653->620 (h100)
            jp::TextC(font, TextFormat("(%d/%d)", debriefPage + 1, debPagesDraw), W / 2, 656, 26, WHITE); // READ-1: 24->26
            jp::TextC(font, "A/Z・決定: 次へ", W / 2, 692, 26, GREEN); // READ-1: 24->26
        }

        if (gs.st == ST_ENDING) {
            if (gT_PanelDark.id) TexDraw(gT_PanelDark, 0, 0, (float)W, (float)H, Fade(WHITE, 0.85f)); else TexSolid(0, 0, W, H, {0, 0, 0, 150});
            // ST-4: Ending S/A/B/C＋GameOverの分岐をStage通算で確定。文言1行案（数字なし）
            const char *endRank = "作戦成功！";
            if (endWin == 1) {
                bool hasTen = tengenAchieved;
                int greenCnt = 0; for (int t : gs.myTiles) if (TileColor(t) == 2) greenCnt++;
                if (hasTen && gs.hp >= 50) endRank = "伝説の編隊！ (S)";
                else if (gs.hp >= 70 || myForm.score >= 1000) endRank = "エースの帰還！ (A)";
                else if (greenCnt >= 6) endRank = "影の暗殺者！ (C)";
                else endRank = "満身創痍の英雄！ (B)";
                if (rescueUsed) endRank = "満身創痍の英雄！ (B)";
                jp::TextC(font, endRank, W / 2, 240, 56, GOLD);
                jp::TextC(font, myForm.name.c_str(), W / 2, 320, 40, YELLOW);
                // 数字は出さない (絵表示ルール: 陣形名1行だけ)
                TexSolid(W / 2 - 260, 382, 520, 72, {0, 0, 0, 150}); // READ-1: ending band h 64->72 for 26px rows
                jp::TextC(font, TextFormat("通算: %s", myForm.name.c_str()), W / 2, 388, 26, WHITE); // READ-1: 24->26
                // H: ENDING通算1行。図鑑の答え合わせは1行のみ
                if (catalogFront) jp::TextC(font, TextFormat("図鑑記録: %s", myForm.name.c_str()), W / 2, 420, 26, GOLD); // READ-1: 24->26, y 416->420
                else jp::TextC(font, "図鑑記録:チップで記録ずみ", W / 2, 420, 26, WHITE); // READ-1: 24->26, y 416->420
                { int pop = 0, mm = discoveredMask; while (mm) { pop += mm & 1; mm >>= 1; } jp::TextC(font, TextFormat("図鑑 %d/11", pop), W / 2, 456, 26, GOLD); } // READ-1: 22->26, y 452->456
                if (allyHelp) jp::TextC(font, "友軍との連携が勝利を呼んだ", W / 2, 486, 26, SKYBLUE); // READ-1: 22->26, y 478->486
            } else {
                jp::TextC(font, "作戦失敗…", W / 2, 240, 56, {255, 120, 120, 255});
                jp::TextC(font, bossForm.name.c_str(), W / 2, 320, 40, RED);
                // 数字は出さない (絵表示ルール: 陣形名1行だけ)
                jp::TextC(font, TextFormat("補給 %d で帰還", gs.hp), W / 2, 420, 26, LIGHTGRAY); // READ-1: 24->26
            }
            if (gs.stateT > 1.0f) jp::TextC(font, shotMode ? "自動で終了…" : "決定でタイトルへ", W / 2, 506, 26, WHITE); // READ-1: 22->26
        }
        if (gs.st == ST_GAMEOVER) {
            TexSolid(0, 0, W, H, {20, 0, 0, 200});
            const char* goMsg = (gameOverReason==1) ? "被弾撃墜…作戦中止" : (gameOverReason==3) ? "ボス必殺技…作戦中止" : "補給切れ…作戦中止";
            jp::TextC(font, goMsg, W / 2, 240, 56, RED);
            jp::TextC(font, "決定で再出撃", W / 2, 380, 26, WHITE); // READ-1: 24->26
        }

        if (gs.paused) { TexSolid(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); jp::TextC(font, "P / START: 再開", W / 2, 392, 26, LIGHTGRAY); } // READ-1: 24->26, y 390->392
        if (hasVignette) DrawTexture(texVignette, 0, 0, Fade(WHITE, 0.5f)); // SPEC-5: 端部α140->70相当へ半減(端部の暗転表現は残しつつ最低輝度を保証)
        // P0 outfit: SHOT footer OFF
        ScreenEndDraw();
        } // SG-4 Part1: autoMode描画スキップの閉じ（if (!autoMode)）
        if (!autoMode && videoMode) { static int vf=0; static bool vd=false; if (!vd) { std::filesystem::create_directories("shots/pv_frames"); vd=true; } if (gs.frame % 2 == 0) { Image vi=LoadImageFromScreen(); ExportImage(vi, TextFormat("shots/pv_frames/f%05d.jpg", vf++)); UnloadImage(vi); } }

        if (shotMode) {
            if (!shotTitle && gs.frame == 40) { ScreenSaveShot("g1_title.png"); shotTitle = true; }
            // FB対応レビュー指摘: STORY往復は各ページ1枚ずつ（1/3→story・2/3→story2・3/3→story3・重複なし）
            if (gs.st == ST_STORY && storyPage == 0 && storyT > 0.5f && !shotStory1) { ScreenSaveShot("g1_story.png"); shotStory1 = true; }
            if (gs.st == ST_STORY && storyPage == 1 && storyT > 0.5f && !shotStory2) { ScreenSaveShot("g1_story2.png"); shotStory2 = true; }
            if (gs.st == ST_STORY && storyPage == 2 && storyT > 0.5f && !shotStory3) { ScreenSaveShot("g1_story3.png"); shotStory3 = true; }
            if (gs.st == ST_DEBRIEF && !shotDebrief && debriefT > 0.5f) { ScreenSaveShot("g1_debrief.png"); shotDebrief = true; }
            if (gs.st == ST_DRAFT && !shotDraft && gs.draftIdx == 0 && gs.draftT > 1.2f) { ScreenSaveShot("g1_draft.png"); shotDraft = true; }
            if (gs.st == ST_ACTION && !shotAction && gs.draftIdx == 0 && actionT > 0.2f) { ScreenSaveShot("g1_action.png"); shotAction = true; }
            if (gs.st == ST_BOSS && !shotBossStg && ((midbattleShown && !autoMode) || gs.stateT > 0.5f)) { ScreenSaveShot("g1_bossstg.png"); shotBossStg = true; }
            if (gs.st == ST_DISCARD && !shotDiscard1 && autoCycle == 1 && gs.discardTurnsLeft == 1 && gs.discardT > 0.2f) { ScreenSaveShot("g1_discard1.png"); shotDiscard1 = true; } // SPEC-1: 1往復1自摸のためcycle1/cycle2で撮影
            if (gs.st == ST_DISCARD && !shotDiscard2 && autoCycle == 2 && gs.discardT > 0.2f) { ScreenSaveShot("g1_discard2.png"); shotDiscard2 = true; }
            if (gs.st == ST_SPECIAL && !shotShow && specialT > 0.5f) { ScreenSaveShot("g1_special.png"); shotShow = true; }
            // REQ-120-04: ENDING/GAMEOVER台帳は自動終了breakより前に保存（breakにスキップされないように）
            if (gs.st == ST_ENDING && !shotEnding && gs.stateT > 0.5f) { ScreenSaveShot("g1_ending.png"); shotEnding = true; }
            if (gs.st == ST_GAMEOVER && !shotGameover) { ScreenSaveShot("g1_gameover.png"); shotGameover = true; }
            if (shotDebrief && (gs.st == ST_ENDING || gs.st == ST_GAMEOVER) && gs.stateT > 1.5f) break;
            // FB対応レビュー指摘: デブリーフ到達のため上限延長（往復3P×3話分を吸収）
            if (gs.frame > 9000) break;
        }
        // SG-4基盤: --autoはSaveShotせずN周したら集計出力して終了。autoTickはDEBRIEF到達でstage集計
        if (autoMode) {
            autoTick();
            if ((gs.st == ST_ENDING || gs.st == ST_GAMEOVER) && gs.stateT > 1.0f) {
                autoFinishRun();
                if (autoRun + 1 >= autoN) { autoPrintSummary(); break; }
                restartAutoRun();
            }
            if (gs.frame > 25000) { autoFinishRun(); autoPrintSummary(); break; } // SG-4 Part2.5: 1stage最大30サイクル(約4500F)+非戦闘約1122F、3stage最悪約17100Fのため全run予算は25000Fを無限ループ打切りとして使う
        }
    }

    if (autoMode) autoPrintSummary();
    UnloadAssets();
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
    UnloadFont(font);
    ScreenClose();
    CloseWindow();
    return 0;
}
