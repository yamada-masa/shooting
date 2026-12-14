// ゲーム3: 3Dレール×OVERDRIVE試作 (スターフォックス風 + カットイン選択)
// 共通骨格: TITLE→AUTO_FLY→CUTIN_SLOW(timeScale 0.05)→ACTION_PLAY(2-3s無敵)→5 phases→3 endings
// 1280x720, 日本語 + コントローラー, DrawCube/Sphere/Cylinder + fog + 加算のみ, 弾<300 粒<600
#include "raylib.h"
#include "raymath.h"
#include "jp.hpp"
#include "pad.hpp"
#include "screen.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <ctime>
#include <cstring>
#include <string>
#include <vector>

static const int W = 1280, H = 720;

struct Shot { Vector3 p, v; bool dead = false; };
struct Enemy { Vector3 p; float hp; int kind; float t; bool dead = false; };
struct EB { Vector3 p, v; bool dead = false; };
struct Rock { Vector3 p; float s, spin; bool dead = false; };
struct Part { Vector3 p, v; float life, max; Color c; float size; };
struct Shock { Vector3 p; float r, maxR, life, maxLife; Color c; };

struct CardDef { int id; const char* name; const char* desc; const char* tag; float dur; };
static const CardDef CARDS[12] = {
    {1, "緊急バレルロール", "回転回避で安全に抜ける", "効果:安全回避", 2.2f},
    {2, "グレイズ・ダイブ", "弾スレスレで突っ込む", "CHARGE+1", 2.6f},
    {3, "リフレクト・シールド", "光壁でレーザーを反射", "SYNC獲得", 2.4f},
    {4, "デブリ・ブラスト", "煙幕爆発で身を隠す", "STEALTH獲得", 2.2f},
    {5, "アフターバーナー突撃", "ゼロ距離まで突っ込む", "OVERHEAT+DAMAGED", 3.0f},
    {6, "チャフ&フレア", "囮を撒いて敵を減らす", "敵密度低下", 2.0f},
    {7, "エネルギー・サイフォン", "敵弾を吸収して充電", "CHARGE+1", 2.4f},
    {8, "ファントム・ステップ", "残像ワープ斬り", "STEALTH時特大", 2.6f},
    {9, "リミッター解除", "自傷バフで効果2倍", "効果2倍+DAMAGED", 2.2f},
    {10, "パイルバンカー", "杭打ち零距離爆発", "OVERHEAT時超威力", 2.8f},
    {11, "タクティカル・スキャン", "次回手札4枚に増加", "次回4枚引き", 2.0f},
    {12, "オーバードライブ砲", "極太必殺ビーム", "CHARGE消費/必殺", 3.0f},
};
static const CardDef& CardById(int id) { return CARDS[id - 1]; }

static const char* PHASE_NAME[6] = {"", "前衛艦隊突破", "隕石デブリ地帯", "ライバル機戦", "要塞防衛網突破", "コア殲滅戦"};
static const char* PHASE_CRISIS[6] = {"", "弾幕カーテン", "障害物とレーザー", "高速斬撃とミサイル", "画面を埋める弾幕", "最終攻撃"};
static const char* PHASE_OP[6] = {"", "前衛艦隊突破、いけるよ", "デブリ多いよ、気をつけて", "友軍機? いやライバルだ", "要塞網だ、派手に行こう", "コアだよ、終わらせよう"};
static const char* PHASE_RIVAL[6] = {"", "甘いな、よけてみな", "岩にぶつかるなよ", "いい腕だ。でも止まらないよ", "ここを抜けるか、面白い", "決着だ、かかってこい"};

static Color FogBlend(Color c, float z, Color fog) {
    float t = (6.0f - z) / 44.0f;
    if (t < 0) t = 0; if (t > 1) t = 1;
    t = t * t * 0.9f;
    Color o;
    o.r = (unsigned char)(c.r + (fog.r - c.r) * t);
    o.g = (unsigned char)(c.g + (fog.g - c.g) * t);
    o.b = (unsigned char)(c.b + (fog.b - c.b) * t);
    o.a = c.a;
    return o;
}

static void DrawShip(Vector3 p, float roll, Color fogC) {
    Color body = FogBlend({200, 205, 215, 255}, p.z, fogC);
    Color dark = FogBlend({90, 96, 110, 255}, p.z, fogC);
    Color wingC = FogBlend({70, 110, 180, 255}, p.z, fogC);
    Color tipC = FogBlend({220, 60, 60, 255}, p.z, fogC);
    DrawCube(p, 0.9f, 0.5f, 3.0f, body);
    DrawCubeV({p.x, p.y + 0.05f, p.z - 0.2f}, {0.7f, 0.35f, 2.2f}, dark);
    DrawCylinderEx({p.x, p.y, p.z - 1.5f}, {p.x, p.y, p.z - 2.6f}, 0.42f, 0.08f, 8, FogBlend({230, 235, 245, 255}, p.z, fogC));
    DrawSphere({p.x, p.y + 0.38f, p.z - 0.2f}, 0.32f, FogBlend(SKYBLUE, p.z, fogC));
    DrawSphereWires({p.x, p.y + 0.38f, p.z - 0.2f}, 0.32f, 8, 6, FogBlend(DARKBLUE, p.z, fogC));
    // ロール回転表現: 主翼を傾けて描く
    float c = cosf(roll), s = sinf(roll);
    Vector3 lw = {p.x - 1.35f * c, p.y - 1.35f * s * 0.4f - 0.05f, p.z + 0.6f};
    Vector3 rw = {p.x + 1.35f * c, p.y + 1.35f * s * 0.4f - 0.05f, p.z + 0.6f};
    DrawCube(lw, 1.9f, 0.14f, 1.2f, wingC);
    DrawCube(rw, 1.9f, 0.14f, 1.2f, wingC);
    DrawCube({lw.x - 0.9f, lw.y, lw.z}, 0.25f, 0.18f, 0.9f, tipC);
    DrawCube({rw.x + 0.9f, rw.y, rw.z}, 0.25f, 0.18f, 0.9f, tipC);
    DrawCube({p.x, p.y + 0.5f, p.z + 1.1f}, 0.14f, 0.9f, 0.9f, tipC);
    DrawCylinderEx({p.x - 0.55f, p.y, p.z + 1.2f}, {p.x - 0.55f, p.y, p.z + 1.9f}, 0.28f, 0.32f, 10, dark);
    DrawCylinderEx({p.x + 0.55f, p.y, p.z + 1.2f}, {p.x + 0.55f, p.y, p.z + 1.9f}, 0.28f, 0.32f, 10, dark);
}

static void DrawEnemyFighter(Enemy &e, Color fogC) {
    Color body = FogBlend(MAROON, e.p.z, fogC);
    Color dk = FogBlend({120, 20, 30, 255}, e.p.z, fogC);
    float wob = sinf(e.t * 3.0f) * 0.15f;
    DrawCylinderEx({e.p.x, e.p.y, e.p.z + 0.9f}, {e.p.x, e.p.y, e.p.z - 1.1f}, 0.55f, 0.1f, 8, body);
    DrawCube({e.p.x, e.p.y, e.p.z}, 1.6f + wob, 0.25f, 1.0f, dk);
    DrawSphere({e.p.x, e.p.y + 0.1f, e.p.z + 0.7f}, 0.35f, FogBlend(YELLOW, e.p.z, fogC));
    DrawSphere({e.p.x, e.p.y + 0.1f, e.p.z + 0.75f}, 0.15f, FogBlend(RED, e.p.z, fogC));
}
static void DrawEnemyGunship(Enemy &e, Color fogC) {
    Color body = FogBlend({220, 130, 40, 255}, e.p.z, fogC);
    Color dk = FogBlend({140, 70, 20, 255}, e.p.z, fogC);
    DrawCube(e.p, 1.7f, 0.9f, 1.7f, body);
    DrawCube({e.p.x, e.p.y + 0.6f, e.p.z}, 1.0f, 0.5f, 1.0f, dk);
    DrawSphere({e.p.x, e.p.y + 0.6f, e.p.z - 0.2f}, 0.3f, FogBlend(RED, e.p.z, fogC));
    DrawCylinderEx({e.p.x, e.p.y - 0.2f, e.p.z + 0.8f}, {e.p.x, e.p.y - 0.2f, e.p.z + 1.8f}, 0.18f, 0.18f, 8, dk);
    float a = e.t * 2.0f;
    DrawSphere({e.p.x + cosf(a) * 1.2f, e.p.y + sinf(a) * 1.2f, e.p.z}, 0.22f, FogBlend(YELLOW, e.p.z, fogC));
    DrawSphere({e.p.x - cosf(a) * 1.2f, e.p.y - sinf(a) * 1.2f, e.p.z}, 0.22f, FogBlend(YELLOW, e.p.z, fogC));
}
static void DrawRock(Rock &r, Color fogC) {
    Color c = FogBlend({110, 100, 95, 255}, r.p.z, fogC);
    DrawSphere(r.p, r.s, c);
    DrawSphereWires(r.p, r.s, 8, 6, FogBlend({70, 62, 58, 255}, r.p.z, fogC));
    DrawSphere({r.p.x + r.s * 0.4f, r.p.y + r.s * 0.3f, r.p.z + r.s * 0.4f}, r.s * 0.3f, FogBlend({85, 78, 72, 255}, r.p.z, fogC));
}

enum State { ST_TITLE, ST_AUTO, ST_CUTIN, ST_ACTION, ST_END };

int main(int argc, char **argv) {
    bool shotMode = false;
    uint32_t seedVal = 12345;
    bool seedGiven = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--shot") == 0) shotMode = true;
        if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) { seedVal = (uint32_t)strtoul(argv[++i], nullptr, 10); seedGiven = true; }
    }
    srand(seedGiven ? (unsigned int)seedVal : (unsigned int)time(nullptr));
    ScreenInit("game_qte: 3Dレール×OVERDRIVE");
    SetTargetFPS(60);
    Font font = jp::Load(96);
    if (!DirectoryExists("shots")) MakeDirectory("shots");

    Image chk = GenImageChecked(256, 256, 32, 32, {24, 40, 70, 255}, {14, 22, 44, 255});
    Texture2D groundTex = LoadTextureFromImage(chk); UnloadImage(chk);
    SetTextureWrap(groundTex, TEXTURE_WRAP_REPEAT);
    Mesh gm = GenMeshPlane(260, 260, 1, 1);
    Model ground = LoadModelFromMesh(gm);
    ground.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = groundTex;

    std::vector<Vector3> stars;
    for (int i = 0; i < 160; i++)
        stars.push_back({(float)(rand() % 240 - 120), (float)(6 + rand() % 60), (float)(-20 - rand() % 120)});

    Camera3D cam{};
    cam.position = {0, 3.2f, 10}; cam.target = {0, 1, -10}; cam.up = {0, 1, 0};
    cam.fovy = 60; cam.projection = CAMERA_PERSPECTIVE;

    State state = ST_TITLE;
    int phase = 1;
    float flyT = 0, cutinT = 0, actionT = 0, actionDur = 2.5f, radioT = 0, flashT = 0, endT = 0;
    int actionId = 1;
    float timeScale = 1.0f;
    bool paused = false, fx = true;
    float shake = 0, roll = 0, dist = 0, worldT = 0;
    float px = 0, py = 1.2f;
    std::vector<int> hand;
    int sel = 0;
    std::vector<std::string> tags;
    int charge = 0, ending = 2;
    bool densityDown = false, scanNext = false, limitBreak = false;
    float muzzle = 0;

    std::vector<Shot> shots;
    std::vector<Enemy> enemies;
    std::vector<EB> ebs;
    std::vector<Rock> rocks;
    std::vector<Part> parts;
    std::vector<Shock> shocks;
    auto burst = [&](Vector3 p, int n, Color c, float spd, float lf, float sz) {
        for (int i = 0; i < n && parts.size() < 590; i++)
            parts.push_back({p, {(float)(rand() % 200 - 100) / 14.0f * spd, (float)(rand() % 200 - 100) / 14.0f * spd, (float)(rand() % 200 - 100) / 14.0f * spd}, lf, lf, c, sz});
    };
    auto explode = [&](Vector3 p, Color c) {
        burst(p, 26, c, 1.0f, 0.7f, 0.35f);
        burst(p, 12, WHITE, 0.7f, 0.4f, 0.3f);
        if (shocks.size() < 24) shocks.push_back({p, 0.5f, 4.5f, 0.5f, 0.5f, c});
    };
    auto hasTag = [&](const std::string& t) {
        for (auto &x : tags) if (x == t) return true;
        return false;
    };
    auto addTag = [&](const std::string& t) {
        if (t.empty()) return;
        for (auto &x : tags) if (x == t) return;
        if ((int)tags.size() < 2) tags.push_back(t);
        else { tags[0] = tags[1]; tags[1] = t; }
    };
    auto drawHand = [&]() {
        std::vector<int> pool = {1,2,3,4,5,6,7,8,9,10,11};
        if (hasTag("DAMAGED")) {
            pool.erase(std::remove(pool.begin(), pool.end(), 1), pool.end());
            pool.erase(std::remove(pool.begin(), pool.end(), 6), pool.end());
        }
        hand.clear();
        if (phase >= 5 && charge >= 3) hand.push_back(12);
        if (hasTag("STEALTH") && std::find(hand.begin(), hand.end(), 8) == hand.end()) hand.push_back(8);
        while ((int)hand.size() < (scanNext ? 4 : 3) && !pool.empty()) {
            int k = rand() % (int)pool.size();
            hand.push_back(pool[k]);
            pool.erase(pool.begin() + k);
        }
        if (hand.empty()) hand = {1,2,3};
        if ((int)hand.size() > 4) hand.resize(4);
        sel = 0;
    };
    auto startPhase = [&](int ph) {
        phase = ph; flyT = 0; radioT = 4.0f;
        enemies.clear(); ebs.clear(); rocks.clear(); shots.clear();
        if (ph == 2) { for (int i = 0; i < 4; i++) rocks.push_back({{(float)(rand()%120/10.0f-6.0f), (float)(rand()%40/10.0f), (float)(-18-rand()%18)}, 0.8f + rand()%14/10.0f, 0}); }
    };
    auto grantCard = [&](int id) {
        scanNext = false;
        switch (id) {
            case 1: break;
            case 2: charge++; break;
            case 3: addTag("SYNC"); break;
            case 4: addTag("STEALTH"); break;
            case 5: addTag("OVERHEAT"); addTag("DAMAGED"); break;
            case 6: densityDown = true; break;
            case 7: charge++; break;
            case 8: addTag("STEALTH"); break;
            case 9: limitBreak = true; addTag("DAMAGED"); break;
            case 10: addTag("OVERHEAT"); break;
            case 11: scanNext = true; break;
            case 12: charge = 0; addTag("SYNC"); break;
        }
    };
    auto judgeEnding = [&]() {
        if (hasTag("SYNC") || charge >= 2) ending = 0; // A
        else if (hasTag("STEALTH")) ending = 2; // C
        else ending = 1; // B
    };

    float spawnT = 0;
    int frame = 0;
    bool sTitle = false, sCutin = false, sAction = false, sEnding = false;
    Color fogC = {5, 7, 15, 255};
    std::string radio = "";

    // --shot用デモ: カットインとアクションを派手に
    auto setupShotCutin = [&]() {
        state = ST_CUTIN; cutinT = 0; timeScale = 0.05f; flashT = 0.2f;
        hand = {5, 12, 2}; sel = 1;
        enemies.clear(); rocks.clear(); ebs.clear();
        enemies.push_back({{-3, 2, -14}, 2, 0, 0.5f});
        enemies.push_back({{3, 2.5f, -18}, 4, 1, 1.0f});
        rocks.push_back({{-5, 0.5f, -16}, 1.4f, 0});
        for (int i = 0; i < 40 && ebs.size() < 280; i++)
            ebs.push_back({{(float)(rand()%120/10.0f-6.0f), (float)(1+rand()%30/10.0f), (float)(-8-rand()%16)}, {0, 0, 6}});
        burst({px - 0.55f, py, 7.5f}, 10, ORANGE, 0.4f, 0.5f, 0.3f);
    };

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        float dt = rawDt;
        if (shotMode) dt = 1.0f / 60.0f; // 撮影時の再現性: 固定dt (実時間依存のrand消費・遷移を止める)
        if (IsKeyPressed(KEY_F1)) fx = !fx;
        if (!shotMode) {
            if (pad::Pause()) paused = !paused;
            if ((state == ST_TITLE || state == ST_END) && pad::Decide()) {
                if (state == ST_TITLE) { phase = 1; tags.clear(); charge = 0; densityDown = false; scanNext = false; limitBreak = false; state = ST_AUTO; startPhase(1); }
                else { state = ST_TITLE; }
            }
        }
        if (paused) dt = 0;

        // ---- 状態更新 ----
        if (state == ST_TITLE) {
            worldT += dt;
            px = sinf(worldT * 0.4f) * 2.0f; py = 1.2f + sinf(worldT * 0.6f) * 0.5f;
            roll = cosf(worldT * 0.4f) * 0.3f;
            dist += 10 * dt;
        } else if (state == ST_AUTO) {
            timeScale = 1.0f;
            float sdt = dt * timeScale;
            worldT += sdt; flyT += sdt; dist += 22 * sdt;
            radioT = std::max(0.0f, radioT - sdt);
            radio = (radioT > 2.0f) ? std::string("管制:「") + PHASE_OP[phase] + "」" : std::string("ライバル:「") + PHASE_RIVAL[phase] + "」";
            // 自動レール飛行: sinで揺らすだけ
            float spd = (actionId == 5) ? 2.0f : 1.0f;
            px = sinf(worldT * 0.5f * spd) * 2.2f;
            py = 1.3f + sinf(worldT * 0.7f) * 0.9f;
            roll = cosf(worldT * 0.5f) * 0.45f;
            // 敵の自動出現と自動撃破 (操作不要の観賞用)
            spawnT -= sdt;
            float interval = densityDown ? 0.9f : (phase == 4 ? 0.35f : 0.55f);
            if (spawnT <= 0) {
                spawnT = interval;
                int k = rand() % 3;
                float ex = (float)(rand() % 1200 / 100.0f - 6.0f);
                if (phase == 2 && k == 2) rocks.push_back({{ex, (float)(rand() % 50 / 10.0f), -34}, 0.8f + rand() % 16 / 10.0f, 0});
                else if (k == 0) enemies.push_back({{ex, 1 + rand() % 30 / 10.0f, -30}, 2, 0, 0});
                else enemies.push_back({{ex, 2, -34}, 4, 1, 0});
                // 自動迎撃ビーム演出
                if (shots.size() < 12) { shots.push_back({{px, py, 4}, {0, 0, -70}}); muzzle = 0.08f; }
            }
            // 岩は相手機動でなく自動で流れる
            for (auto &e : enemies) {
                e.t += sdt; e.p.z += (10 + phase * 1.5f) * sdt;
                if (e.kind == 0) e.p.x += sinf(e.t * 2) * 3 * sdt;
                // 自動撃破: 一定距離で爆発
                if (!e.dead && e.p.z > -9) {
                    e.dead = true; explode(e.p, e.kind == 0 ? ORANGE : YELLOW);
                    burst(e.p, 6, SKYBLUE, 0.8f, 0.4f, 0.25f);
                }
                // 敵弾は自機を外して飛ぶ (自動回避)
                if ((int)(e.t * 1.2f) != (int)((e.t - sdt) * 1.2f) && ebs.size() < 280 && phase != 3) {
                    Vector3 to = {px + 3.0f, py + 2.0f, 6};
                    Vector3 d = Vector3Subtract(to, e.p);
                    float l = Vector3Length(d) + 0.001f;
                    ebs.push_back({e.p, Vector3Scale(d, 14 / l)});
                }
                if (phase == 3 && (int)(e.t * 2.0f) != (int)((e.t - sdt) * 2.0f) && ebs.size() < 280) {
                    Vector3 to = {px + 2.5f, py - 2.0f, 6};
                    Vector3 d = Vector3Subtract(to, e.p);
                    float l = Vector3Length(d) + 0.001f;
                    ebs.push_back({e.p, Vector3Scale(d, 18 / l)});
                }
            }
            for (auto &r : rocks) { r.p.z += 12 * sdt; r.spin += sdt; if (r.p.z > 8) r.dead = true; }
            for (auto &s : shots) {
                s.p = Vector3Add(s.p, Vector3Scale(s.v, sdt));
                if (s.p.z < -40) s.dead = true;
                for (auto &e : enemies) {
                    if (s.dead || e.dead) continue;
                    if (Vector3Distance(s.p, e.p) < 2.0f) { s.dead = true; e.hp -= 1; if (e.hp <= 0) { e.dead = true; explode(e.p, ORANGE); } break; }
                }
            }
            for (auto &b : ebs) {
                b.p = Vector3Add(b.p, Vector3Scale(b.v, sdt));
                if (b.p.z > 9 || b.p.z < -42) b.dead = true;
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            rocks.erase(std::remove_if(rocks.begin(), rocks.end(), [](auto &r) { return r.dead; }), rocks.end());
            // エンジン trail
            if (parts.size() < 550) {
                parts.push_back({{px - 0.55f, py, 7.9f}, {(float)(rand()%20-10)/40.0f, (float)(rand()%20-10)/40.0f, 5.0f}, 0.35f, 0.35f, {255, 140, 40, 255}, 0.22f});
                parts.push_back({{px + 0.55f, py, 7.9f}, {(float)(rand()%20-10)/40.0f, (float)(rand()%20-10)/40.0f, 5.0f}, 0.35f, 0.35f, {80, 180, 255, 255}, 0.22f});
            }
            float need = shotMode ? 2.0f : 8.0f;
            if (flyT >= need) {
                if (shotMode) srand((unsigned int)seedVal); // 撮影再現性: 手札抽選直前にseedを再初期化
                state = ST_CUTIN; cutinT = 0; timeScale = 0.05f; flashT = 0.2f;
                drawHand();
                // 危機演出: 弾幕を目の前に展開
                for (int i = 0; i < 60 && ebs.size() < 280; i++)
                    ebs.push_back({{(float)(rand()%140/10.0f-7.0f), (float)(rand()%50/10.0f-1.0f), (float)(-6-rand()%14)}, {0, 0, 5}});
                if (phase == 2) for (int i = 0; i < 3; i++) rocks.push_back({{(float)(rand()%100/10.0f-5.0f), py, (float)(-10-i*4)}, 1.2f, 0});
                if (phase == 5) enemies.push_back({{0, 2.5f, -22}, 20, 1, 0});
            }
        } else if (state == ST_CUTIN) {
            timeScale = 0.05f;
            float sdt = dt * timeScale;
            cutinT += dt; // カーソルは実時間
            worldT += sdt; dist += 2 * sdt;
            flashT = std::max(0.0f, flashT - dt);
            for (auto &e : enemies) { e.t += sdt; }
            for (auto &b : ebs) b.p = Vector3Add(b.p, Vector3Scale(b.v, sdt));
            for (auto &r : rocks) { r.spin += sdt; }
            if (!shotMode) {
                pad::Move m = pad::Get();
                // 左右カーソル: キー押下または冷却付きスティックで移動
                static int cool = 0;
                if (cool > 0) cool--;
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A) || (cool == 0 && m.x < -0.5f)) { sel = (sel + (int)hand.size() - 1) % (int)hand.size(); if (!IsKeyPressed(KEY_LEFT) && !IsKeyPressed(KEY_A)) cool = 12; }
                else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D) || (cool == 0 && m.x > 0.5f)) { sel = (sel + 1) % (int)hand.size(); if (!IsKeyPressed(KEY_RIGHT) && !IsKeyPressed(KEY_D)) cool = 12; }
                // マウス/タッチ選択
                Vector2 mp = ScreenMouse();
                int n = (int)hand.size();
                for (int i = 0; i < n; i++) {
                    float cw = 270, chh = 150;
                    float cx = W / 2 + (i - (n - 1) / 2.0f) * (cw + 20) - cw / 2;
                    Rectangle rc = {cx, H - 240, cw, chh};
                    if (CheckCollisionPointRec(mp, rc)) {
                        sel = i;
                        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) { actionId = hand[sel]; actionDur = CardById(actionId).dur; actionT = 0; state = ST_ACTION; grantCard(actionId); flashT = 0.15f; shake = 0.7f; }
                    }
                }
                if (pad::Decide()) {
                    actionId = hand[sel]; actionDur = CardById(actionId).dur; actionT = 0;
                    state = ST_ACTION; grantCard(actionId); flashT = 0.15f; shake = 0.7f;
                    // 危機突破: 敵弾をほぼ消去して無敵を見せる
                    for (size_t bi = 0; bi < ebs.size(); bi++) if ((rand() % 100) < 85) ebs[bi].dead = true;
                    ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
                }
            }
        } else if (state == ST_ACTION) {
            timeScale = 1.0f;
            actionT += dt; worldT += dt; dist += 26 * dt;
            flashT = std::max(0.0f, flashT - dt);
            shake = std::max(0.0f, shake - dt * 1.2f);
            // 無敵スクリプト再生: カード別に自機を動かす
            float k = actionT / actionDur;
            if (actionId == 1) roll = actionT * 9.0f; // バレル2回転
            else if (actionId == 5) { px += (0 - px) * dt * 2.0f; roll *= 0.9f; if ((int)(actionT * 20) % 3 == 0 && parts.size() < 550) burst({px, py, 2}, 3, ORANGE, 1.2f, 0.4f, 0.3f); }
            else if (actionId == 8) { px = sinf(actionT * 12.0f) * 3.0f; }
            else { roll *= 0.92f; }
            // 前方の敵は派手に消える
            for (auto &e : enemies) {
                e.t += dt;
                if (!e.dead && e.p.z > -24) {
                    bool kill = false;
                    if (actionId == 12) kill = true;
                    else if (actionId == 5 && k > 0.5f) kill = true;
                    else if (actionId == 10 && k > 0.6f) kill = true;
                    else if (k > 0.3f && (rand() % 100) < (actionId == 9 || actionId == 8 ? 8 : 4)) kill = true;
                    if (kill) { e.dead = true; explode(e.p, actionId == 12 ? SKYBLUE : ORANGE); }
                }
                e.p.z += 6 * dt;
            }
            // 敵弾を吸収/消去するカード
            for (auto &b : ebs) {
                b.p = Vector3Add(b.p, Vector3Scale(b.v, dt));
                if (actionId == 7) { Vector3 sp = {px, py, 4}; Vector3 d = Vector3Subtract(sp, b.p); float l = Vector3Length(d); if (l < 6.0f) { b.p = Vector3Add(b.p, Vector3Scale(d, dt * 3.0f)); if (l < 0.8f) { b.dead = true; burst(sp, 3, GREEN, 0.5f, 0.3f, 0.25f); } } }
                else if (!b.dead && k > 0.2f && (rand() % 100) < 6) { b.dead = true; burst(b.p, 4, SKYBLUE, 0.6f, 0.3f, 0.22f); }
                if (b.p.z > 9) b.dead = true;
            }
            // カード別パーティクル
            if (parts.size() < 550) {
                Vector3 sp = {px, py - 0.2f, 1.5f};
                if (actionId == 2) burst(sp, 2, SKYBLUE, 0.8f, 0.4f, 0.25f);
                if (actionId == 4) burst({sp.x, sp.y, sp.z - 1}, 3, GRAY, 1.0f, 0.6f, 0.4f);
                if (actionId == 6) burst(sp, 4, YELLOW, 1.5f, 0.5f, 0.25f);
                if (actionId == 7) burst(sp, 2, GREEN, 0.5f, 0.4f, 0.28f);
                if (actionId == 9) burst(sp, 2, RED, 0.8f, 0.4f, 0.3f);
                if (actionId == 11) { if (shocks.size() < 24 && (int)(actionT * 10) % 8 == 0) shocks.push_back({sp, 0.5f, 9.0f, 0.6f, 0.6f, SKYBLUE}); }
            }
            if (actionId == 6 || actionId == 12) shake = std::max(shake, 0.35f);
            if (actionId == 5 || actionId == 10) shake = std::max(shake, 0.5f);
            muzzle = std::max(0.0f, muzzle - dt);
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            if (actionT >= actionDur) {
                ebs.clear();
                if (phase >= 5) { state = ST_END; endT = 0; judgeEnding(); }
                else { state = ST_AUTO; startPhase(phase + 1); }
            }
        } else if (state == ST_END) {
            endT += dt; worldT += dt * 0.3f;
            shake = std::max(0.0f, shake - dt);
        }

        // 共通パーティクル進行
        {
            float pdt = (state == ST_CUTIN) ? dt * timeScale : dt;
            if (pdt < 0.0001f && state == ST_CUTIN) pdt = 0;
            for (int i = (int)parts.size() - 1; i >= 0; i--) {
                parts[i].p = Vector3Add(parts[i].p, Vector3Scale(parts[i].v, (state == ST_CUTIN ? dt * timeScale : dt)));
                parts[i].life -= (state == ST_CUTIN ? dt * timeScale : dt);
                if (parts[i].life <= 0) parts.erase(parts.begin() + i);
            }
            for (int i = (int)shocks.size() - 1; i >= 0; i--) {
                shocks[i].life -= dt;
                float kk = 1.0f - shocks[i].life / shocks[i].maxLife;
                shocks[i].r = 0.5f + kk * shocks[i].maxR;
                if (shocks[i].life <= 0) shocks.erase(shocks.begin() + i);
            }
            muzzle = std::max(0.0f, muzzle - dt);
            shake = (state != ST_ACTION) ? std::max(0.0f, shake - dt * 1.8f) : shake;
            (void)pdt;
        }

        // ---- カメラ ----
        Vector3 sp = {px, py - 0.2f, 1.5f};
        float shx = (fx && shake > 0) ? ((rand() % 100 / 100.0f - 0.5f) * shake) : 0;
        float shy = (fx && shake > 0) ? ((rand() % 100 / 100.0f - 0.5f) * shake) : 0;
        if (state == ST_CUTIN) {
            // 斜め前方に回り込む寄りカメラ (近すぎ防止: 前方-4に引く)
            float a = cutinT * 0.5f;
            float swing = sinf(a * 0.6f) * 1.2f;
            cam.position = {px + 4.8f + swing + shx, py + 2.0f + shy, -4.0f};
            cam.target = {px, py, 1.2f};
            cam.fovy = 50;
        } else if (state == ST_ACTION) {
            float k = actionT / actionDur;
            if (actionId == 5 || actionId == 10) { cam.position = {px + 2.2f + shx, 2.8f + shy, 8.5f - k * 2.0f}; cam.target = {px * 0.8f, py, -12}; cam.fovy = 64; }
            else if (actionId == 12) { cam.position = {px + 3.4f + shx, 3.6f + shy, 8.5f}; cam.target = {px, py - 0.2f, -12}; cam.fovy = 56; }
            else if (actionId == 1) { cam.position = {px + 2.5f + shx, 3.0f + shy, 8.5f}; cam.target = {px * 0.7f, py, -10}; cam.fovy = 60; }
            else { cam.position = {px + 2.6f + shx, 3.4f + (py - 1) * 0.2f + shy, 9.0f}; cam.target = {px * 0.7f, py, -10}; cam.fovy = 58; }
        } else {
            cam.position = {px * 0.5f + shx, 3.2f + (py - 1) * 0.3f + shy, 10};
            cam.target = {px * 0.7f, py, -10};
            cam.fovy = 60;
        }

        // ---- 描画 ----
        ScreenBeginDraw();
        ClearBackground(fogC);
        BeginMode3D(cam);
        DrawModel(ground, {0, -2.2f, -30}, 1.0f, WHITE);
        for (int i = 0; i < 22; i++) {
            float gz = 10 - fmodf((float)i * 8.0f - dist * 1.0f, 176.0f);
            if (gz < -42) gz += 176.0f;
            if (gz > 10) gz -= 176.0f;
            Color lc = (i % 2 == 0) ? Color{40, 90, 160, 255} : Color{30, 60, 120, 255};
            lc = FogBlend(lc, gz, fogC);
            DrawLine3D({-30, -2.1f, gz}, {30, -2.1f, gz}, lc);
        }
        for (int gx = -24; gx <= 24; gx += 6)
            DrawLine3D({(float)gx, -2.1f, 10}, {(float)gx, -2.1f, -42}, FogBlend({30, 50, 100, 255}, -20, fogC));
        for (auto &s : stars) DrawSphere(s, 0.25f, WHITE);
        DrawCylinderEx({-28, -2, -70}, {-28, 14, -70}, 12, 2, 6, FogBlend({30, 34, 60, 255}, -40, fogC));
        DrawCylinderEx({26, -2, -80}, {26, 18, -80}, 14, 2, 6, FogBlend({30, 34, 60, 255}, -40, fogC));
        // 速度線 (AUTOのみ)
        if (state == ST_AUTO && fx) {
            for (int i = 0; i < 14; i++) {
                float lx = (float)(rand() % 40 - 20);
                float ly = (float)(rand() % 12 - 2);
                float lz = (float)(-4 - rand() % 26);
                DrawLine3D({lx, ly, lz}, {lx, ly, lz + 4.0f}, {120, 180, 255, 120});
            }
        }

        DrawShip(sp, (state == ST_ACTION && actionId == 1) ? roll : roll * 0.5f, fogC);
        // 残像 (ファントム・ステップ)
        if (state == ST_ACTION && actionId == 8) {
            for (int i = 1; i <= 3; i++) {
                float back = (float)i * 0.12f;
                float kk = 1.0f - (float)i / 4.0f;
                Color gc = {140, 200, 255, (unsigned char)(120 * kk)};
                DrawCube({sp.x - sinf(actionT * 12.0f - back * 8) * 1.5f, sp.y, sp.z + back * 6}, 0.9f, 0.5f, 3.0f, gc);
            }
        }
        BeginBlendMode(BLEND_ADDITIVE);
        if (muzzle > 0) {
            DrawSphere({sp.x - 0.8f, sp.y, sp.z - 1.2f}, 0.5f, {255, 220, 120, 200});
            DrawSphere({sp.x + 0.8f, sp.y, sp.z - 1.2f}, 0.5f, {255, 220, 120, 200});
        }
        float pulse = 1.0f + sinf((shotMode ? (double)frame / 60.0 : GetTime()) * 30) * 0.25f; // 撮影時はframe基準で固定
        DrawSphere({sp.x - 0.55f, sp.y, sp.z + 2.0f}, 0.35f * pulse, {255, 150, 50, 200});
        DrawSphere({sp.x + 0.55f, sp.y, sp.z + 2.0f}, 0.35f * pulse, {120, 200, 255, 200});
        EndBlendMode();

        for (auto &e : enemies) {
            if (e.kind == 0) DrawEnemyFighter(e, fogC);
            else {
                if (phase == 5 && e.hp > 10) { // コア: 大型化
                    DrawCube(e.p, 3.2f, 2.0f, 3.2f, FogBlend({200, 60, 80, 255}, e.p.z, fogC));
                    DrawSphere({e.p.x, e.p.y + 1.2f, e.p.z}, 0.8f, FogBlend(RED, e.p.z, fogC));
                    DrawCube({e.p.x, e.p.y - 1.2f, e.p.z}, 4.0f, 0.4f, 4.0f, FogBlend({120, 30, 40, 255}, e.p.z, fogC));
                } else DrawEnemyGunship(e, fogC);
            }
        }
        for (auto &r : rocks) DrawRock(r, fogC);

        for (auto &s : shots) {
            DrawCylinderEx({s.p.x, s.p.y, s.p.z + 1.2f}, {s.p.x, s.p.y, s.p.z - 1.2f}, 0.12f, 0.12f, 6, WHITE);
            BeginBlendMode(BLEND_ADDITIVE);
            DrawCylinderEx({s.p.x, s.p.y, s.p.z + 1.4f}, {s.p.x, s.p.y, s.p.z - 1.4f}, 0.28f, 0.28f, 6, {120, 220, 255, 160});
            EndBlendMode();
        }
        for (auto &b : ebs) {
            DrawSphere(b.p, 0.22f, WHITE);
            BeginBlendMode(BLEND_ADDITIVE);
            DrawSphere(b.p, 0.42f, {255, 80, 80, 180});
            EndBlendMode();
        }
        // ACTION固有の3D演出
        if (state == ST_ACTION) {
            float k = actionT / actionDur;
            if (actionId == 3) { // 反射壁
                DrawCube({sp.x, sp.y, sp.z - 4.0f}, 6.0f, 4.0f, 0.3f, {120, 220, 255, 160});
                BeginBlendMode(BLEND_ADDITIVE);
                DrawCube({sp.x, sp.y, sp.z - 4.0f}, 6.4f, 4.4f, 0.15f, {150, 230, 255, 120});
                EndBlendMode();
            }
            if (actionId == 7) { // 吸収輪
                DrawSphereWires(sp, 1.0f + k * 2.5f, 12, 8, GREEN);
                BeginBlendMode(BLEND_ADDITIVE);
                DrawSphere(sp, 0.5f + k, {80, 255, 140, 160});
                EndBlendMode();
            }
            if (actionId == 9) { // 赤熱化
                BeginBlendMode(BLEND_ADDITIVE);
                DrawSphere(sp, 1.6f, {255, 60, 40, 120});
                EndBlendMode();
            }
            if (actionId == 12) { // 極太ビーム
                DrawCylinderEx({sp.x, sp.y, sp.z - 2}, {sp.x, sp.y, -40}, 0.5f, 0.5f, 10, WHITE);
                BeginBlendMode(BLEND_ADDITIVE);
                DrawCylinderEx({sp.x, sp.y, sp.z - 2}, {sp.x, sp.y, -40}, 1.2f + sinf(actionT * 30) * 0.2f, 1.2f, 10, {120, 220, 255, 170});
                DrawCylinderEx({sp.x, sp.y, sp.z - 2}, {sp.x, sp.y, -40}, 2.2f, 2.2f, 10, {80, 160, 255, 80});
                EndBlendMode();
            }
            if (actionId == 5 || actionId == 10) { // 突撃ビーム
                DrawCylinderEx({sp.x, sp.y, sp.z - 2}, {sp.x, sp.y, sp.z - 14}, 0.25f, 0.25f, 8, WHITE);
                BeginBlendMode(BLEND_ADDITIVE);
                DrawCylinderEx({sp.x, sp.y, sp.z - 2}, {sp.x, sp.y, sp.z - 14}, 0.6f, 0.6f, 8, {255, 180, 80, 150});
                EndBlendMode();
            }
            if (actionId == 2) { // グレイズ残光
                BeginBlendMode(BLEND_ADDITIVE);
                for (int i = 0; i < 6; i++) DrawSphere({sp.x + sinf(actionT * 10 + i) * 1.2f, sp.y + cosf(actionT * 10 + i) * 1.2f, sp.z - 1 - i * 0.5f}, 0.2f, {140, 220, 255, 150});
                EndBlendMode();
            }
        }
        BeginBlendMode(BLEND_ADDITIVE);
        for (auto &p : parts) {
            float k = p.life / p.max;
            Color c = p.c; c.a = (unsigned char)(220 * k);
            DrawSphere(p.p, p.size * (0.5f + k), c);
        }
        for (auto &sh : shocks) {
            float k = sh.life / sh.maxLife;
            Color c = sh.c; c.a = (unsigned char)(180 * k);
            DrawSphereWires(sh.p, sh.r, 12, 8, c);
        }
        EndBlendMode();
        // 照準
        DrawSphere({px, py, -6}, 0.22f, GREEN);
        DrawCube({px - 1, py, -6}, 0.6f, 0.08f, 0.08f, GREEN);
        DrawCube({px + 1, py, -6}, 0.6f, 0.08f, 0.08f, GREEN);
        DrawCube({px, py - 1, -6}, 0.08f, 0.6f, 0.08f, GREEN);
        DrawCube({px, py + 1, -6}, 0.08f, 0.6f, 0.08f, GREEN);
        EndMode3D();

        if (fx) {
            DrawRectangleGradientV(0, 150, W, 180, {5, 7, 15, 0}, {120, 160, 220, 70});
            DrawRectangleGradientV(0, H - 120, W, 120, {0, 0, 0, 0}, {0, 0, 0, 90});
            DrawRectangleGradientH(0, 0, 140, H, {0, 0, 0, 110}, {0, 0, 0, 0});
            DrawRectangleGradientH(W - 140, 0, 140, H, {0, 0, 0, 0}, {0, 0, 0, 110});
        }
        if (flashT > 0) DrawRectangle(0, 0, W, H, {255, 255, 255, (unsigned char)(180 * (flashT / 0.2f))});

        // HUD
        DrawRectangle(0, 0, W, 56, {8, 14, 28, 230});
        std::string tagS = "タグ:";
        for (auto &t : tags) tagS += t + " ";
        if (tags.empty()) tagS += "なし";
        jp::Text(font, TextFormat("3Dレール×OD Phase%d/5 %s 距離%.0f CHARGE%d 入力:%s", phase, PHASE_NAME[phase], dist, charge, pad::Name()), 12, 8, 20, WHITE);
        const char* stName = state == ST_TITLE ? "タイトル" : state == ST_AUTO ? "自動飛行中" : state == ST_CUTIN ? "スロー選択中" : state == ST_ACTION ? CardById(actionId).name : "結末";
        jp::Text(font, TextFormat("%s 危機:%s [%s]", tagS.c_str(), PHASE_CRISIS[phase], stName), 12, 32, 16, YELLOW);
        if (state == ST_AUTO && radioT > 0) {
            DrawRectangle(0, H - 90, W, 34, {0, 0, 0, 160});
            jp::Text(font, radio.c_str(), 16, H - 84, 18, SKYBLUE);
        }
        jp::Text(font, "選択:左右/AD 決定:Z/Enter/Space 停止:P 演出:F1", 830, H - 26, 15, GRAY);

        if (state == ST_TITLE) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 160});
            jp::TextC(font, "3Dレール×OVERDRIVE", W / 2, 220, 54, WHITE);
            jp::TextC(font, "自動で飛ぶ立体STG、危機だけカードで切り抜けろ", W / 2, 300, 22, YELLOW);
            jp::TextC(font, "全5フェーズ、結末3分岐、敗北なし", W / 2, 335, 20, LIGHTGRAY);
            jp::TextC(font, "決定ボタンで開始", W / 2, 390, 24, GREEN);
        }
        if (state == ST_CUTIN) {
            // 2Dカットイン帯 + 集中線
            DrawRectangle(0, 0, W, H, {120, 0, 0, 60});
            for (int i = 0; i < 16; i++) {
                float a = (float)i / 16 * 3.14159f * 2 + cutinT * 0.8f;
                DrawLine(W / 2, H / 2 - 60, (int)(W / 2 + cosf(a) * 700), (int)(H / 2 - 60 + sinf(a) * 700), {255, 255, 255, 40});
            }
            DrawRectangle(0, 80, W, 90, {10, 10, 20, 220});
            DrawRectangle(0, 80, 14, 90, RED);
            DrawRectangle(W - 14, 80, 14, 90, RED);
            // オペレーター簡易顔
            DrawCircle(90, 125, 30, {30, 40, 70, 255});
            DrawCircleLines(90, 125, 30, YELLOW);
            DrawCircle(82, 120, 4, WHITE); DrawCircle(98, 120, 4, WHITE);
            DrawLine(80, 138, 100, 138, WHITE);
            jp::Text(font, "管制:「危機だよ、カードを選んで」", 140, 92, 22, WHITE);
            jp::Text(font, TextFormat("Phase%d %s 危機:%s 時間ゆっくり", phase, PHASE_NAME[phase], PHASE_CRISIS[phase]), 140, 122, 18, YELLOW);
            // 手札
            int n = (int)hand.size();
            for (int i = 0; i < n; i++) {
                float cw = 270, chh = 150;
                float cx = W / 2 + (i - (n - 1) / 2.0f) * (cw + 20) - cw / 2;
                float cy = H - 240;
                Color bg = (i == sel) ? Color{60, 60, 20, 240} : Color{12, 16, 30, 240};
                DrawRectangle((int)cx, (int)cy, (int)cw, (int)chh, bg);
                DrawRectangleLinesEx({cx, cy, cw, chh}, 3, i == sel ? YELLOW : GRAY);
                const CardDef& cd = CardById(hand[i]);
                jp::Text(font, TextFormat("[%d] %s", cd.id, cd.name), cx + 12, cy + 10, 20, i == sel ? YELLOW : WHITE);
                jp::Text(font, cd.desc, cx + 12, cy + 42, 17, LIGHTGRAY);
                jp::Text(font, cd.tag, cx + 12, cy + 70, 17, SKYBLUE);
                jp::Text(font, TextFormat("%.1fs 無敵", cd.dur), cx + 12, cy + 98, 16, GREEN);
                if (i == sel) jp::Text(font, "▼選択中", cx + 12, cy + 120, 16, YELLOW);
            }
            jp::TextC(font, "左右で選択、決定で発動 (クリックでも選べる)", W / 2, H - 70, 18, WHITE);
        }
        if (state == ST_ACTION) {
            const CardDef& cd = CardById(actionId);
            DrawRectangle(0, 70, W, 54, {0, 0, 0, 170});
            jp::TextC(font, TextFormat("発動中: %s (無敵)", cd.name), W / 2, 78, 26, YELLOW);
            float k = actionT / actionDur;
            DrawRectangle(W / 2 - 250, 112, 500, 8, DARKGRAY);
            DrawRectangle(W / 2 - 250, 112, (int)(500 * k), 8, GREEN);
        }
        if (state == ST_END) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 175});
            const char* et = ending == 0 ? "Ending A エースの帰還" : ending == 2 ? "Ending C 影の暗殺者" : "Ending B 満身創痍の英雄";
            const char* ed = ending == 0 ? "完全勝利、艦隊と共に帰ろう" : ending == 2 ? "静かにコアを破壊、誰も気づかない" : "傷だらけの特攻、それでも勝ちだ";
            Color ec = ending == 0 ? GOLD : ending == 2 ? SKYBLUE : ORANGE;
            jp::TextC(font, et, W / 2, 250, 52, ec);
            jp::TextC(font, ed, W / 2, 330, 24, WHITE);
            std::string have = "タグ:";
            for (auto &t : tags) have += t + " ";
            if (tags.empty()) have += "なし";
            jp::TextC(font, TextFormat("%s CHARGE%d Phase5突破", have.c_str(), charge), W / 2, 370, 20, YELLOW);
            if (endT > 0.8f) jp::TextC(font, "決定でタイトルへ", W / 2, 420, 22, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        ScreenEndDraw();

        if (shotMode) {
            if (frame == 8 && !sTitle) {
                ScreenSaveShot("g3_title.png");
                sTitle = true;
            }
            if (frame == 12) { phase = 1; tags.clear(); charge = 2; tags.push_back("SYNC"); state = ST_AUTO; startPhase(1); flyT = 7.0f; }
            if (frame == 40 && state == ST_AUTO) { setupShotCutin(); }
            if (frame == 60 && !sCutin) {
                ScreenSaveShot("g3_cutin.png");
                sCutin = true;
            }
            if (frame == 66 && state == ST_CUTIN) {
                actionId = 12; actionDur = CardById(12).dur; actionT = 0;
                state = ST_ACTION; grantCard(12); flashT = 0.15f; shake = 0.8f;
                ebs.clear();
                enemies.push_back({{0, 2.0f, -20}, 4, 1, 0});
                enemies.push_back({{-4, 2.0f, -24}, 2, 0, 0});
            }
            if (frame == 84 && !sAction) {
                ScreenSaveShot("g3_action.png");
                sAction = true;
            }
            if (frame == 110) { phase = 5; state = ST_END; endT = 0; ending = 0; ebs.clear(); enemies.clear(); }
            if (frame == 130 && !sEnding) {
                ScreenSaveShot("g3_ending.png");
                sEnding = true;
            }
            if (frame > 140) break;
        }
        frame++;
    }
    UnloadTexture(groundTex);
    UnloadModel(ground);
    UnloadFont(font);
    ScreenClose();
    CloseWindow();
    return 0;
}
