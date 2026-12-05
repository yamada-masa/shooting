// g1: 横スクロール x OVERDRIVE試作 (グラディウス風)
// TITLE→AUTO_FLY(自動戦闘)→CUTIN_SLOW(3択)→ACTION_PLAY(必殺)→次フェーズ x5 → 3 endings
// jp:: + pad:: 使用, 1280x720, --shot で4枚保存, bullets<300 particles<600
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

static const int W = 1280, H = 720;

struct Bullet { float x, y, vx, vy; bool dead = false; bool foe = false; float r = 5; };
struct Enemy { float x, y, vx, hp, maxHp; int kind; float t = 0; bool dead = false; };
struct Particle { float x, y, vx, vy, life, maxLife; Color c; float size = 4; };
struct Star { float x, y, s; int layer; };
struct Cap { float x, y; bool dead = false; float t = 0; };
struct FloatText { float x, y, life; std::string s; Color c; };

struct Card { const char *name; const char *desc; const char *tag; Color color; int fx; };

static const Card kCards[12] = {
    {"ヴィック突撃陣", "前進突撃で敵を薙ぎ払う", "突撃", {255, 90, 60, 255}, 0},
    {"ローリングレーザー", "太いレーザーが画面を貫く", "火力", {90, 200, 255, 255}, 1},
    {"ツインミサイル斉射", "上下にミサイルが拡散する", "火力", {255, 200, 60, 255}, 2},
    {"オプション展開陣", "分身が回転しながら援護射撃", "機動", {190, 130, 255, 255}, 3},
    {"スピードフォーメーション", "高速ダッシュで切り抜ける", "機動", {120, 255, 200, 255}, 4},
    {"ダブルショット連隊", "5WAY弾の弾幕フォーメーション", "連射", {255, 220, 120, 255}, 5},
    {"バリアウォール", "鉄壁バリアで体当たり無敵", "防御", {120, 255, 130, 255}, 6},
    {"リップル拡散波", "同心円状の衝撃波が広がる", "拡散", {130, 180, 255, 255}, 7},
    {"ホーミングミサイル群", "追尾ミサイル16発の一斉射", "追尾", {255, 150, 220, 255}, 8},
    {"サンダーレーザー縦断", "縦断雷撃が敵艦隊を焼く", "電撃", {200, 240, 255, 255}, 9},
    {"グラビティホール", "重力渦が敵を引き寄せ粉砕", "重力", {170, 120, 255, 255}, 10},
    {"フルバーストOVERDRIVE", "全武装全開の伝説の一撃", "英雄", {255, 215, 90, 255}, 11},
};

static const char *kPhaseName[5] = {"出撃宙域", "小惑星帯", "敵艦隊空域", "要塞外壁", "中枢コア"};
static const char *kGauge[5] = {"SPEED", "MISSILE", "DOUBLE", "LASER", "OPTION"};

enum State { ST_TITLE, ST_FLY, ST_CUTIN, ST_ACTION, ST_ENDING };

static int TagCount(const std::vector<std::string> &tags, const char *t) {
    int n = 0;
    for (auto &s : tags) if (s == t) n++;
    return n;
}
static int DistinctTags(const std::vector<std::string> &tags) {
    std::vector<std::string> d = tags;
    std::sort(d.begin(), d.end());
    d.erase(std::unique(d.begin(), d.end()), d.end());
    return (int)d.size();
}

static void SaveShot(const char *name) {
    Image img = LoadImageFromScreen();
    std::filesystem::create_directories("shots");
    ExportImage(img, TextFormat("shots/%s", name));
    // 実行cwd違い対策: 予備パスにも保存を試みる
    std::filesystem::create_directories("raylib_proto/shots");
    ExportImage(img, TextFormat("raylib_proto/shots/%s", name));
    UnloadImage(img);
}

int main(int argc, char **argv) {
    bool shotMode = false;
    for (int i = 1; i < argc; i++) if (strcmp(argv[i], "--shot") == 0) shotMode = true;

    InitWindow(W, H, "game_side: 横スクロール OVERDRIVE試作");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    srand(777);
    std::vector<Star> stars;
    for (int i = 0; i < 150; i++) stars.push_back({(float)(rand() % W), (float)(rand() % H), (float)(1 + rand() % 3), rand() % 3});

    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    std::vector<Particle> parts;
    std::vector<Cap> caps;
    std::vector<FloatText> ftexts;
    std::vector<std::string> tags;
    std::vector<int> tagFx;

    State st = ST_TITLE;
    int phase = 0;
    float stateT = 0;      // 各state滞在時間
    float flyDur = 9.0f;
    float timeAcc = 0;
    float scroll = 0;
    float px = 240, py = 360;
    float shootT = 0, spawnT = 0, capT = 4;
    int score = 0;
    int offer[3] = {0, 1, 2};
    int sel = 1;
    float cutinT = 0;
    float actionT = 0, actionDur = 2.6f;
    int actionFx = 0;
    float flash = 0;
    float shake = 0;
    float endingT = 0;
    int endingKind = 1; // 0=A 1=B 2=C
    float titleT = 0;
    int frame = 0;
    bool shotTitle = false, shotCutin = false, shotAction = false, shotEnding = false;
    int cutinFrame = 0;
    std::string lastMsg = "";

    auto startRun = [&]() {
        phase = 0; tags.clear(); tagFx.clear();
        bullets.clear(); enemies.clear(); parts.clear(); caps.clear(); ftexts.clear();
        score = 0; px = 240; py = 360; scroll = 0;
        shootT = 0; spawnT = 0; capT = 4; flash = 0; shake = 0;
        stateT = 0; flyDur = shotMode ? 3.0f : 9.0f;
        st = ST_FLY;
    };

    auto drawOffer = [&](int phaseNow) {
        // タグ規則: 同一タグ2個まで, 未所持タグ優先, 英雄は最終2フェーズのみ
        struct Cand { int idx; int score; };
        std::vector<Cand> cs;
        for (int i = 0; i < 12; i++) {
            if (strcmp(kCards[i].tag, "英雄") == 0 && phaseNow < 3) continue;
            int c = TagCount(tags, kCards[i].tag);
            if (c >= 2) continue;
            int s = (c == 0 ? 10 : 0) + (rand() % 5);
            if (phaseNow == 4 && strcmp(kCards[i].tag, "英雄") == 0) s += 20;
            cs.push_back({i, s});
        }
        if ((int)cs.size() < 3) {
            cs.clear();
            for (int i = 0; i < 12; i++) cs.push_back({i, rand() % 5});
        }
        std::sort(cs.begin(), cs.end(), [](auto &a, auto &b) { return a.score > b.score; });
        offer[0] = cs[0].idx; offer[1] = cs[1].idx; offer[2] = cs[2].idx;
        sel = 1;
        cutinFrame = 0;
    };

    auto decideEnding = [&]() {
        int atk = TagCount(tags, "突撃") + TagCount(tags, "火力") + TagCount(tags, "電撃") + TagCount(tags, "連射");
        int def = TagCount(tags, "防御") + TagCount(tags, "機動");
        int dist = DistinctTags(tags);
        bool hasHero = TagCount(tags, "英雄") > 0;
        if (hasHero || (atk >= 3 && dist >= 3)) endingKind = 0;       // A 伝説
        else if (def >= 2 || TagCount(tags, "防御") >= 1) endingKind = 2; // C 守護
        else endingKind = 1;                                          // B 生還
    };

    auto spawnBurst = [&](float x, float y, Color c, int n, float spd) {
        for (int i = 0; i < n && (int)parts.size() < 590; i++) {
            float a = (float)(rand() % 628) / 100.0f;
            float sp = spd * (0.4f + (rand() % 100) / 100.0f);
            parts.push_back({x, y, cosf(a) * sp, sinf(a) * sp, 0.5f + (rand() % 30) / 100.0f, 0.7f, c, 3 + rand() % 4});
        }
    };

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        frame++;
        float timeScale = (st == ST_CUTIN) ? 0.05f : 1.0f;
        float dt = rawDt * timeScale;
        timeAcc += rawDt;
        stateT += rawDt;
        if (flash > 0) flash -= rawDt * 1.6f;
        if (shake > 0) shake -= rawDt * 26.0f;

        // ---- 背景スクロール(常時) ----
        scroll += dt * 130.0f;
        float spdL[3] = {26, 70, 150};
        for (auto &s : stars) {
            s.x -= spdL[s.layer] * rawDt * (st == ST_TITLE ? 0.5f : 1.2f);
            if (s.x < 0) { s.x = W + 4; s.y = (float)(rand() % H); }
        }

        // ---- shot自動進行 ----
        if (shotMode && st == ST_TITLE && frame >= 70) startRun();

        // ---- 状態別更新 ----
        if (st == ST_TITLE) {
            titleT += rawDt;
            py = 360 + sinf(titleT * 1.6f) * 40;
            px = 240 + sinf(titleT * 0.9f) * 20;
            if (!shotMode && pad::Decide()) startRun();
            if (shotMode && !shotTitle && frame == 60) { SaveShot("g1_title.png"); shotTitle = true; }
        } else if (st == ST_FLY) {
            // 自機は完全自動 (入力不要): 正弦飛行 + 自動射撃
            float autoT = timeAcc * 1.4f + phase * 1.7f;
            px = 240 + sinf(autoT * 0.7f) * 70;
            py = 360 + sinf(autoT) * 190;
            shootT -= dt;
            if (shootT <= 0 && (int)bullets.size() < 280) {
                shootT = 0.12f;
                bullets.push_back({px + 30, py - 2, 760, 0});
                bullets.push_back({px + 10, py - 14, 700, -40});
                // タグで弾が豪華になる
                if (TagCount(tags, "連射") > 0) {
                    bullets.push_back({px + 10, py + 12, 700, 40});
                    bullets.push_back({px, py - 24, 660, -90});
                    bullets.push_back({px, py + 24, 660, 90});
                }
                if (TagCount(tags, "電撃") > 0) bullets.push_back({px + 30, py, 900, 0});
            }
            // 敵スポーン
            spawnT -= dt;
            float interval = std::max(0.35f, 1.0f - phase * 0.12f);
            if (spawnT <= 0) {
                spawnT = interval;
                int k = rand() % 3;
                float ey = 110 + rand() % (H - 230);
                if (phase >= 3 && rand() % 4 == 0) enemies.push_back({(float)W + 50, 360, -90, 14, 14, 3});
                else if (k == 0) enemies.push_back({(float)W + 40, ey, -190 - phase * 15, 1, 1, 0});
                else if (k == 1) enemies.push_back({(float)W + 40, ey, -120, 3, 3, 1});
                else enemies.push_back({(float)W + 40, 140, -160, 2, 2, 2, (float)(rand() % 100) / 100.0f});
            }
            capT -= dt;
            if (capT <= 0) { capT = 5.0f; caps.push_back({(float)W + 30, (float)(120 + rand() % (H - 240))}); }
            // 終了 → カットイン
            if (stateT >= flyDur) {
                drawOffer(phase);
                st = ST_CUTIN; stateT = 0; cutinT = 0;
            }
        } else if (st == ST_CUTIN) {
            cutinT += rawDt; cutinFrame++;
            // 選択 (通常時のみ入力, shotは自動)
            if (!shotMode) {
                pad::Move m = pad::Get();
                static int cool = 0;
                cool--;
                if ((m.x < -0.5f || IsKeyPressed(KEY_LEFT)) && cool <= 0) { sel = (sel + 2) % 3; cool = 12; }
                if ((m.x > 0.5f || IsKeyPressed(KEY_RIGHT)) && cool <= 0) { sel = (sel + 1) % 3; cool = 12; }
                if (IsKeyPressed(KEY_A)) sel = (sel + 2) % 3;
                if (IsKeyPressed(KEY_D)) sel = (sel + 1) % 3;
                if (pad::Decide()) {
                    actionFx = kCards[offer[sel]].fx;
                    tags.push_back(kCards[offer[sel]].tag); tagFx.push_back(actionFx);
                    st = ST_ACTION; stateT = 0; actionT = 0; flash = 1.2f; shake = 14;
                    spawnBurst(px, py, WHITE, 40, 320);
                    lastMsg = kCards[offer[sel]].name;
                }
            } else {
                if (cutinT > 1.2f) {
                    // shot: 中央 or 英雄優先
                    int pick = 1;
                    for (int i = 0; i < 3; i++) if (strcmp(kCards[offer[i]].tag, "英雄") == 0) pick = i;
                    // 3種エンディング到達用に分散: phaseで変える
                    if (phase == 1) pick = 0;
                    if (phase == 3) pick = 2;
                    sel = pick;
                    actionFx = kCards[offer[sel]].fx;
                    tags.push_back(kCards[offer[sel]].tag); tagFx.push_back(actionFx);
                    st = ST_ACTION; stateT = 0; actionT = 0; flash = 1.2f; shake = 14;
                    spawnBurst(px, py, WHITE, 40, 320);
                    lastMsg = kCards[offer[sel]].name;
                }
            }
        } else if (st == ST_ACTION) {
            actionT += rawDt;
            // 自機はスクリプト機動 (無敵): fxで軌道を変える
            float k = actionT / actionDur;
            px = 300 + sinf(k * 6.28f) * 120 + k * 160;
            py = 360 + sinf(k * 12.56f + actionFx) * (60 + actionFx * 12);
            // 必殺で敵一掃 + 弾幕演出
            if ((int)bullets.size() < 280 && frame % 3 == 0) {
                if (actionFx == 1 || actionFx == 9) {
                    bullets.push_back({px + 30, py, 1100, 0});
                    bullets.push_back({px + 30, py - 6, 1100, 0});
                    bullets.push_back({px + 30, py + 6, 1100, 0});
                } else if (actionFx == 2 || actionFx == 8) {
                    for (int i = -2; i <= 2; i++) bullets.push_back({px, py, 620, (float)i * 90});
                } else if (actionFx == 5) {
                    for (int i = -2; i <= 2; i++) bullets.push_back({px + 20, py, 800, (float)i * 70});
                } else {
                    for (int i = 0; i < 3; i++) {
                        float a = (float)(rand() % 628) / 100.0f;
                        bullets.push_back({px + 20, py, cosf(a) * 700 + 400, sinf(a) * 700});
                    }
                }
            }
            if (frame % 4 == 0) {
                Color c = kCards[0].color;
                for (int i = 0; i < 12; i++) if (kCards[i].fx == actionFx) c = kCards[i].color;
                spawnBurst(px + 30, py, c, 8, 380);
                if (actionFx == 7 || actionFx == 10) spawnBurst(640, 360, c, 10, 500);
            }
            // 敵は必殺で溶ける
            for (auto &e : enemies) {
                e.hp -= rawDt * 8.0f;
                if (e.hp <= 0 && !e.dead) {
                    e.dead = true; score += 200;
                    spawnBurst(e.x, e.y, ORANGE, 14, 300);
                }
            }
            if (actionT >= actionDur) {
                enemies.clear();
                phase++;
                if (phase >= 5) { decideEnding(); st = ST_ENDING; stateT = 0; endingT = 0; }
                else { st = ST_FLY; stateT = 0; flyDur = shotMode ? 3.0f : 9.0f; }
            }
        } else if (st == ST_ENDING) {
            endingT += rawDt;
            px = 300 + sinf(timeAcc) * 10; py = 360 + sinf(timeAcc * 1.3f) * 20;
            if (frame % 6 == 0) spawnBurst((float)(rand() % W), (float)(rand() % H), GOLD, 4, 120);
            if (!shotMode && endingT > 1.0f && pad::Decide()) { st = ST_TITLE; stateT = 0; }
        }

        // ---- 共通ワールド更新 (敵/弾/カプセル/粒子) ----
        if (st == ST_FLY || st == ST_ACTION || st == ST_CUTIN) {
            for (auto &e : enemies) {
                e.t += dt;
                e.x += e.vx * dt;
                if (e.kind == 2) e.y = 330 + sinf(e.t * 2.4f + e.t) * 180;
                if (e.kind == 0) e.y += sinf(e.t * 3.0f) * 30 * dt;
                if (e.kind == 3) { e.y += sinf(e.t * 1.2f) * 20 * dt; if (frame % 50 == 0 && (int)bullets.size() < 280) bullets.push_back({e.x - 20, e.y, -260, 0, false, true}); }
                if (e.x < -70) e.dead = true;
                // 敵弾 (自機狙い, ACTION中は無敵なので無害化)
                if (e.kind == 1 && frame % 70 == 0 && (int)bullets.size() < 280 && st == ST_FLY) {
                    float dx = px - e.x, dy = py - e.y;
                    float d = sqrtf(dx * dx + dy * dy) + 1;
                    bullets.push_back({e.x - 20, e.y, dx / d * 240, dy / d * 240, false, true});
                }
                // 自弾命中
                for (auto &b : bullets) {
                    if (b.dead || b.foe || e.dead) continue;
                    float dx = b.x - e.x, dy = b.y - e.y;
                    if (dx * dx + dy * dy < 30 * 30) {
                        b.dead = true; e.hp -= 1;
                        if (e.hp <= 0) {
                            e.dead = true; score += e.kind == 1 ? 150 : 100;
                            spawnBurst(e.x, e.y, ORANGE, 12, 280);
                            if (rand() % 3 == 0) caps.push_back({e.x, e.y});
                            ftexts.push_back({e.x, e.y, 0.8f, "+100", YELLOW});
                        }
                        break;
                    }
                }
                // 体当たり (ACTION中は無敵)
                if (st == ST_FLY) {
                    float dx = e.x - px, dy = e.y - py;
                    if (!e.dead && dx * dx + dy * dy < 30 * 30) {
                        e.dead = true; score = std::max(0, score - 100);
                        spawnBurst(px, py, SKYBLUE, 16, 300);
                        shake = 8;
                    }
                }
            }
            for (auto &b : bullets) {
                b.x += b.vx * dt; b.y += b.vy * dt;
                if (b.x > W + 50 || b.x < -50 || b.y < -40 || b.y > H + 40) b.dead = true;
                if (b.foe && st == ST_FLY) {
                    float dx = b.x - px, dy = b.y - py;
                    if (dx * dx + dy * dy < 18 * 18) { b.dead = true; spawnBurst(px, py, RED, 8, 240); }
                }
            }
            for (auto &c : caps) {
                c.t += dt; c.x -= 130 * dt;
                c.y += sinf(timeAcc * 4 + c.x * 0.02f) * 24 * dt;
                if (c.x < -30) c.dead = true;
                float dx = c.x - px, dy = c.y - py;
                if (!c.dead && dx * dx + dy * dy < 38 * 38) {
                    c.dead = true; score += 50;
                    spawnBurst(c.x, c.y, GOLD, 10, 220);
                    ftexts.push_back({c.x, c.y - 16, 0.9f, "POWER +50", GOLD});
                }
            }
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto &b) { return b.dead; }), bullets.end());
            if ((int)bullets.size() > 290) bullets.erase(bullets.begin(), bullets.begin() + ((int)bullets.size() - 290));
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            caps.erase(std::remove_if(caps.begin(), caps.end(), [](auto &c) { return c.dead; }), caps.end());
            for (auto &p : parts) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - dt * 2); p.vy *= (1 - dt * 2); p.life -= dt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
            if ((int)parts.size() > 590) parts.erase(parts.begin(), parts.begin() + ((int)parts.size() - 590));
            for (auto &f : ftexts) { f.y -= 40 * rawDt; f.life -= rawDt; }
            ftexts.erase(std::remove_if(ftexts.begin(), ftexts.end(), [](auto &f) { return f.life <= 0; }), ftexts.end());
            // 排気
            if ((int)parts.size() < 580 && frame % 3 == 0 && st != ST_CUTIN)
                parts.push_back({px - 28, py + (float)((rand() % 9) - 4), -180, (float)((rand() % 40) - 20), 0.3f, 0.3f, {255, 150, 60, 255}, 3});
        }

        // ================= 描画 =================
        float shx = 0, shy = 0;
        if (shake > 0) { shx = (float)((rand() % 100) / 100.0 - 0.5) * shake; shy = (float)((rand() % 100) / 100.0 - 0.5) * shake; }
        BeginDrawing();
        ClearBackground({4, 7, 20, 255});
        // フェーズ色のグラデ背景
        Color top = {14, 22, 52, 255}, bot = {5, 9, 26, 255};
        if (phase == 1) { top = {30, 24, 50, 255}; }
        if (phase == 2) { top = {40, 20, 34, 255}; }
        if (phase == 3) { top = {18, 34, 44, 255}; }
        if (phase == 4) { top = {52, 18, 30, 255}; }
        DrawRectangleGradientV(0, 0, W, H, top, bot);
        DrawCircleGradient(1050, 150, 120, {50, 70, 130, 255}, {0, 0, 0, 0});
        DrawCircleGradient(250, 540, 240, {40, 30, 90, 90}, {0, 0, 0, 0});
        for (auto &s : stars) {
            Color c = s.layer == 0 ? Color{70, 90, 140, 255} : (s.layer == 1 ? Color{140, 170, 220, 255} : WHITE);
            DrawRectangle((int)(s.x + shx), (int)s.y, (int)s.s, (int)s.s, c);
        }
        // 地面ライン
        for (int x = -80; x < W + 80; x += 160) {
            float wx = x - fmodf(scroll * 0.4f, 160);
            DrawTriangle({wx + shx, 620}, {wx + 80 + shx, 500}, {wx + 160 + shx, 620}, {18, 28, 58, 255});
        }
        DrawRectangle(0, 620, W, 100, {10, 18, 38, 255});
        DrawRectangle(0, 620, W, 3, SKYBLUE);

        // 背景パワーメーター (グラディウス風ゲージを大きく透過表示)
        for (int i = 0; i < 5; i++) {
            bool lit = (phase + (int)tags.size() / 2) % 6 > i || (int)tags.size() > i;
            Color bg = lit ? Color{60, 120, 220, 90} : Color{30, 40, 70, 70};
            DrawRectangle(140 + i * 200, 66, 190, 26, bg);
            if (lit) DrawRectangle(140 + i * 200, 66, 190, 5, SKYBLUE);
            jp::Text(font, kGauge[i], 146 + i * 200, 70, 16, lit ? WHITE : GRAY);
        }

        // カプセル
        for (auto &c : caps) {
            float p = 0.6f + 0.4f * sinf(timeAcc * 6 + c.x * 0.05f);
            DrawCircleLines((int)(c.x + shx), (int)c.y, 16, Fade(GOLD, p));
            DrawCircle((int)(c.x + shx), (int)c.y, 10, ORANGE);
            DrawCircle((int)(c.x + shx), (int)c.y, 6, GOLD);
            jp::Text(font, "P", (int)(c.x + shx) - 6, (int)c.y - 11, 18, BLACK);
        }
        // 敵 (発光付き)
        for (auto &e : enemies) {
            Color glow = e.kind == 0 ? RED : (e.kind == 1 ? ORANGE : VIOLET);
            DrawCircleGradient((int)(e.x + shx), (int)e.y, 30, Fade(glow, 0.5f), Fade(glow, 0.0f));
            Color body = e.kind == 0 ? Color{200, 50, 50, 255} : (e.kind == 1 ? Color{220, 140, 40, 255} : Color{150, 80, 230, 255});
            if (e.kind == 3) body = Color{255, 80, 120, 255};
            float sz = e.kind == 3 ? 34 : 22;
            DrawRectangle((int)(e.x + shx - sz), (int)(e.y - 12), (int)(sz * 2), 24, body);
            DrawRectangle((int)(e.x + shx + sz - 12), (int)(e.y - 6), 12, 12, DARKGRAY);
            DrawCircle((int)(e.x + shx - sz), (int)e.y, 4, WHITE);
            if (e.maxHp > 1) {
                DrawRectangle((int)(e.x + shx) - 20, (int)e.y - 24, 40, 5, BLACK);
                DrawRectangle((int)(e.x + shx) - 20, (int)e.y - 24, (int)(40 * e.hp / e.maxHp), 5, RED);
            }
        }
        // 弾
        for (auto &b : bullets) {
            if (b.foe) DrawCircle((int)(b.x + shx), (int)b.y, 6, RED);
            else {
                DrawCircleGradient((int)(b.x + shx), (int)b.y, 14, Fade(YELLOW, 0.8f), Fade(ORANGE, 0.0f));
                DrawRectangle((int)(b.x + shx) - 2, (int)b.y - 3, 16, 6, YELLOW);
            }
        }
        // 自機 (発光)
        if (st != ST_ENDING || true) {
            DrawCircleGradient((int)(px + shx), (int)py, 44, Fade(SKYBLUE, 0.55f), Fade(SKYBLUE, 0.0f));
            float fl = 12 + 6 * sinf(timeAcc * 40);
            DrawTriangle({px - 26 + shx, py - 5}, {px - 26 - fl + shx, py}, {px - 26 + shx, py + 5}, ORANGE);
            DrawRectangle((int)(px + shx - 28), (int)(py - 9), 36, 18, WHITE);
            DrawRectangle((int)(px + shx + 2), (int)(py - 12), 12, 24, {140, 190, 255, 255});
            DrawRectangle((int)(px + shx + 12), (int)(py - 3), 14, 6, {255, 90, 60, 255});
            DrawRectangle((int)(px + shx - 8), (int)(py - 3), 20, 3, {120, 170, 230, 255});
            if (st == ST_ACTION) DrawCircleLines((int)(px + shx), (int)py, 34 + (int)(4 * sinf(timeAcc * 10)), GOLD);
            // オプション (タグ所持で表示)
            if (TagCount(tags, "機動") > 0) {
                float a = timeAcc * 4;
                for (int i = 0; i < 2; i++) {
                    float ox = px + cosf(a + i * 3.14f) * 46, oy = py + sinf(a + i * 3.14f) * 30;
                    DrawCircle((int)(ox + shx), (int)oy, 8, VIOLET);
                    DrawCircle((int)(ox + shx), (int)oy, 4, WHITE);
                }
            }
        }
        // 粒子
        for (auto &p : parts) {
            float a = p.life / p.maxLife;
            DrawCircle((int)(p.x + shx), (int)p.y, p.size * a + 1, Fade(p.c, a));
        }
        // ACTION必殺ビーム演出
        if (st == ST_ACTION) {
            Color bc = WHITE;
            for (int i = 0; i < 12; i++) if (kCards[i].fx == actionFx) bc = kCards[i].color;
            float k = actionT / actionDur;
            float wdt = 30 + 40 * sinf(k * 20);
            if (actionFx == 1 || actionFx == 9 || actionFx == 11) {
                DrawRectangleGradientH((int)(px + shx), (int)(py - wdt / 2), W - (int)px, (int)wdt, bc, Fade(bc, 0.1f));
                DrawRectangle((int)(px + shx), (int)(py - 3), W - (int)px, 6, WHITE);
            }
            if (actionFx == 7 || actionFx == 10) {
                float rr = k * 520;
                DrawCircleLines(640, 360, (int)rr, Fade(bc, 1 - k));
                DrawCircleLines(640, 360, (int)(rr * 0.7f), Fade(WHITE, 1 - k));
            }
            if (flash > 0) DrawRectangle(0, 0, W, H, Fade(WHITE, flash * 0.5f));
            // 技名テロップ
            DrawRectangle(0, 120, W, 70, {0, 0, 0, 150});
            jp::TextC(font, lastMsg.c_str(), W / 2, 132, 44, GOLD);
        }
        for (auto &f : ftexts) jp::Text(font, f.s.c_str(), f.x + shx, f.y, 18, f.c);

        // HUD
        DrawRectangle(0, 0, W, 60, {8, 14, 28, 230});
        const char *stName = st == ST_TITLE ? "TITLE" : (st == ST_FLY ? "AUTO_FLY" : (st == ST_CUTIN ? "CUTIN" : (st == ST_ACTION ? "ACTION" : "ENDING")));
        jp::Text(font, TextFormat("スコア %d  フェーズ %d/5 %s  %s  入力:%s", score, std::min(phase + 1, 5), kPhaseName[std::min(phase, 4)], stName, pad::Name()), 12, 8, 20, WHITE);
        std::string tagline = "タグ:";
        for (auto &t : tags) { tagline += " ["; tagline += t; tagline += "]"; }
        if (tags.empty()) tagline += " なし";
        jp::Text(font, tagline.c_str(), 12, 34, 16, LIGHTGRAY);
        if (st == ST_FLY) {
            float k = 1 - stateT / flyDur;
            DrawRectangle(0, 60, (int)(W * (1 - k)), 4, SKYBLUE);
            jp::Text(font, "自動戦闘中…操作不要 カットインまで待機", 900, 36, 16, GRAY);
        }

        // ---- TITLE ----
        if (st == ST_TITLE) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 150});
            DrawRectangle(0, 190, W, 230, {8, 16, 36, 210});
            DrawRectangle(0, 190, W, 3, SKYBLUE);
            DrawRectangle(0, 417, W, 3, SKYBLUE);
            jp::TextC(font, "横スクロール OVERDRIVE試作", W / 2, 205, 52, WHITE);
            jp::TextC(font, "自動で戦う自機 + カットイン3択 + 必殺で5連戦", W / 2, 275, 24, YELLOW);
            jp::TextC(font, "グラディウス風: カプセルとSPEED/MISSILE等のゲージ", W / 2, 312, 20, LIGHTGRAY);
            jp::TextC(font, "決定ボタンで出撃 (A/C/Bの3エンディング)", W / 2, 345, 22, GREEN);
            jp::TextC(font, "左右で選択・決定で発動 (操作不要の観戦STG)", W / 2, 378, 18, GRAY);
        }
        // ---- CUTIN ----
        if (st == ST_CUTIN) {
            DrawRectangle(0, 0, W, H, {0, 0, 20, 120});
            DrawRectangle(0, 90, W, 540, {6, 12, 30, 235});
            DrawRectangle(0, 90, W, 3, GOLD);
            DrawRectangle(0, 627, W, 3, GOLD);
            jp::TextC(font, TextFormat("フェーズ%d OVERDRIVEカットイン (時間が遅くなる)", phase + 1), W / 2, 102, 30, GOLD);
            jp::TextC(font, "3枚から1枚えらべ (タグ規則: 同じタグは2枚まで・英雄は後半のみ)", W / 2, 142, 20, LIGHTGRAY);
            for (int i = 0; i < 3; i++) {
                int cx = 240 + i * 280, cy = 220, cw = 240, ch = 300;
                bool isSel = (i == sel);
                DrawRectangle(cx, cy, cw, ch, {16, 24, 52, 255});
                DrawRectangleLines(cx, cy, cw, ch, isSel ? GOLD : GRAY);
                if (isSel) DrawRectangleLines(cx - 4, cy - 4, cw + 8, ch + 8, Fade(GOLD, 0.6f + 0.4f * sinf(timeAcc * 8)));
                DrawRectangle(cx, cy, cw, 54, kCards[offer[i]].color);
                jp::TextC(font, kCards[offer[i]].name, cx + cw / 2, cy + 10, 22, BLACK);
                jp::Text(font, TextFormat("タグ [%s]", kCards[offer[i]].tag), cx + 16, cy + 70, 20, YELLOW);
                jp::Text(font, kCards[offer[i]].desc, cx + 16, cy + 110, 18, WHITE);
                // 選択中プレビュー
                jp::Text(font, TextFormat("必殺FX:%d", kCards[offer[i]].fx), cx + 16, cy + 170, 16, GRAY);
                int dup = TagCount(tags, kCards[offer[i]].tag);
                if (dup > 0) jp::Text(font, TextFormat("所持%d枚", dup), cx + 16, cy + 200, 16, ORANGE);
                else jp::Text(font, "新タグ！", cx + 16, cy + 200, 18, GREEN);
                if (isSel) jp::TextC(font, "▼選択中▼", cx + cw / 2, cy + 250, 20, GOLD);
            }
            jp::TextC(font, shotMode ? "自動選択中…" : "左右/ADで選択 決定で発動", W / 2, 545, 22, WHITE);
            jp::TextC(font, "timeScale 0.05: 背景はほぼ停止", W / 2, 580, 18, GRAY);
        }
        // ---- ENDING ----
        if (st == ST_ENDING) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, (int)(150 + 60 * sinf(timeAcc))});
            const char *et = endingKind == 0 ? "エンディングA: 伝説のエース" : (endingKind == 2 ? "エンディングC: 鉄壁の守護者" : "エンディングB: 生還者");
            const char *ed = endingKind == 0 ? "火力と多彩なタグで敵中枢を粉砕した" : (endingKind == 2 ? "防御と機動で艦隊を守り抜いた" : "激戦をくぐり抜け母艦へ帰還した");
            Color ec = endingKind == 0 ? GOLD : (endingKind == 2 ? GREEN : SKYBLUE);
            jp::TextC(font, et, W / 2, 240, 52, ec);
            jp::TextC(font, ed, W / 2, 320, 24, WHITE);
            std::string tl = "獲得タグ:";
            for (auto &t : tags) { tl += " "; tl += t; }
            jp::TextC(font, tl.c_str(), W / 2, 370, 20, LIGHTGRAY);
            jp::TextC(font, TextFormat("スコア %d", score), W / 2, 410, 24, YELLOW);
            if (endingT > 1.0f) jp::TextC(font, shotMode ? "自動で終了…" : "決定でタイトルへ", W / 2, 460, 22, GRAY);
        }

        if (shotMode) jp::Text(font, TextFormat("SHOT f=%d st=%d ph=%d", frame, (int)st, phase), 10, 64, 16, Fade(WHITE, 0.7f));
        EndDrawing();

        // ---- shot保存 ----
        if (shotMode) {
            if (!shotTitle && frame == 60) { SaveShot("g1_title.png"); shotTitle = true; }
            if (st == ST_CUTIN && !shotCutin && cutinFrame == 40 && phase == 0) { SaveShot("g1_cutin.png"); shotCutin = true; }
            if (st == ST_ACTION && !shotAction && phase == 0 && actionT > 1.2f) { SaveShot("g1_action.png"); shotAction = true; }
            if (st == ST_ENDING && !shotEnding && endingT > 1.5f) { SaveShot("g1_ending.png"); shotEnding = true; }
            if (shotEnding && endingT > 2.5f) break;
            if (frame > 4000) break;
        }
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}
