// ゲーム3: 3Dレールシューティング (スターフォックス風)
// 奥へ自動前進、照準で狙い撃ち、障害物を回避。
// 横・縦とは別物。日本語 + コントローラー対応。合成モデル + 加算エフェクト + 軽量フォグ。
#include "raylib.h"
#include "raymath.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

static const int W = 1280, H = 720;
struct Shot { Vector3 p, v; bool dead = false; };
struct Enemy { Vector3 p; float hp; int kind; float t; bool dead = false; };
struct EB { Vector3 p, v; bool dead = false; };
struct Rock { Vector3 p; float s, spin; bool dead = false; };
struct Part { Vector3 p, v; float life, max; Color c; float size; };
struct Shock { Vector3 p; float r, maxR, life, maxLife; Color c; };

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

// 自機: 複合モデル (胴体+ノーズ+コクピット+主翼+尾翼+エンジン)
static void DrawShip(Vector3 p, float roll, Texture2D panel, Color fogC) {
    Color body = FogBlend({200, 205, 215, 255}, p.z, fogC);
    Color dark = FogBlend({90, 96, 110, 255}, p.z, fogC);
    Color wingC = FogBlend({70, 110, 180, 255}, p.z, fogC);
    Color tipC = FogBlend({220, 60, 60, 255}, p.z, fogC);
    // 胴体 (色付き箱。raylib 5.5 に DrawCubeTexture は無いので DrawCube)
    DrawCube(p, 0.9f, 0.5f, 3.0f, body);
    DrawCubeV({p.x, p.y + 0.05f, p.z - 0.2f}, {0.7f, 0.35f, 2.2f}, dark);
    // ノーズ (前方 -Z へテーパー)
    DrawCylinderEx({p.x, p.y, p.z - 1.5f}, {p.x, p.y, p.z - 2.6f}, 0.42f, 0.08f, 8, FogBlend({230, 235, 245, 255}, p.z, fogC));
    // コクピット
    DrawSphere({p.x, p.y + 0.38f, p.z - 0.2f}, 0.32f, FogBlend(SKYBLUE, p.z, fogC));
    DrawSphereWires({p.x, p.y + 0.38f, p.z - 0.2f}, 0.32f, 8, 6, FogBlend(DARKBLUE, p.z, fogC));
    // 主翼
    Vector3 lw = {p.x - 1.35f, p.y - 0.05f, p.z + 0.6f};
    Vector3 rw = {p.x + 1.35f, p.y - 0.05f, p.z + 0.6f};
    DrawCube(lw, 1.9f, 0.14f, 1.2f, wingC);
    DrawCube(rw, 1.9f, 0.14f, 1.2f, wingC);
    DrawCube({lw.x - 0.9f, lw.y, lw.z}, 0.25f, 0.18f, 0.9f, tipC);
    DrawCube({rw.x + 0.9f, rw.y, rw.z}, 0.25f, 0.18f, 0.9f, tipC);
    // 垂直尾翼
    DrawCube({p.x, p.y + 0.5f, p.z + 1.1f}, 0.14f, 0.9f, 0.9f, tipC);
    // エンジン筒
    DrawCylinderEx({p.x - 0.55f, p.y, p.z + 1.2f}, {p.x - 0.55f, p.y, p.z + 1.9f}, 0.28f, 0.32f, 10, dark);
    DrawCylinderEx({p.x + 0.55f, p.y, p.z + 1.2f}, {p.x + 0.55f, p.y, p.z + 1.9f}, 0.28f, 0.32f, 10, dark);
    // ロール表現: 翼端ライト
    if (roll > 0.2f) DrawSphere({rw.x + 0.9f, rw.y, rw.z}, 0.16f, YELLOW);
    if (roll < -0.2f) DrawSphere({lw.x - 0.9f, lw.y, lw.z}, 0.16f, YELLOW);
}

static void DrawEnemyFighter(Enemy &e, Color fogC) {
    Color body = FogBlend(MAROON, e.p.z, fogC);
    Color dk = FogBlend({120, 20, 30, 255}, e.p.z, fogC);
    float wob = sinf(e.t * 3.0f) * 0.15f;
    // 胴体ダーツ
    DrawCylinderEx({e.p.x, e.p.y, e.p.z + 0.9f}, {e.p.x, e.p.y, e.p.z - 1.1f}, 0.55f, 0.1f, 8, body);
    DrawCube({e.p.x, e.p.y, e.p.z}, 1.6f + wob, 0.25f, 1.0f, dk);
    // 目玉
    DrawSphere({e.p.x, e.p.y + 0.1f, e.p.z + 0.7f}, 0.35f, FogBlend(YELLOW, e.p.z, fogC));
    DrawSphere({e.p.x, e.p.y + 0.1f, e.p.z + 0.75f}, 0.15f, FogBlend(RED, e.p.z, fogC));
}

static void DrawEnemyGunship(Enemy &e, Color fogC) {
    Color body = FogBlend({220, 130, 40, 255}, e.p.z, fogC);
    Color dk = FogBlend({140, 70, 20, 255}, e.p.z, fogC);
    DrawCube(e.p, 1.7f, 0.9f, 1.7f, body);
    DrawCube({e.p.x, e.p.y + 0.6f, e.p.z}, 1.0f, 0.5f, 1.0f, dk);
    DrawSphere({e.p.x, e.p.y + 0.6f, e.p.z - 0.2f}, 0.3f, FogBlend(RED, e.p.z, fogC));
    // 砲身 (自機方向へ)
    DrawCylinderEx({e.p.x, e.p.y - 0.2f, e.p.z + 0.8f}, {e.p.x, e.p.y - 0.2f, e.p.z + 1.8f}, 0.18f, 0.18f, 8, dk);
    // 回転リング
    float a = e.t * 2.0f;
    Vector3 r1 = {e.p.x + cosf(a) * 1.2f, e.p.y + sinf(a) * 1.2f, e.p.z};
    Vector3 r2 = {e.p.x - cosf(a) * 1.2f, e.p.y - sinf(a) * 1.2f, e.p.z};
    DrawSphere(r1, 0.22f, FogBlend(YELLOW, e.p.z, fogC));
    DrawSphere(r2, 0.22f, FogBlend(YELLOW, e.p.z, fogC));
}

static void DrawRock(Rock &r, Color fogC) {
    Color c = FogBlend({110, 100, 95, 255}, r.p.z, fogC);
    DrawSphere(r.p, r.s, c);
    DrawSphereWires(r.p, r.s, 8, 6, FogBlend({70, 62, 58, 255}, r.p.z, fogC));
    // クレーターっぽい小球
    DrawSphere({r.p.x + r.s * 0.4f, r.p.y + r.s * 0.3f, r.p.z + r.s * 0.4f}, r.s * 0.3f, FogBlend({85, 78, 72, 255}, r.p.z, fogC));
}

int main(int argc, char **argv) {
    bool shotMode = (argc > 1 && std::string(argv[1]) == "--shot");
    InitWindow(W, H, "game_rail: 3Dレールシューティング");
    SetTargetFPS(60);
    Font font = jp::Load(30);
    if (!DirectoryExists("shots")) MakeDirectory("shots");

    // 手続きテクスチャ (外部アセット不要)
    Image chk = GenImageChecked(256, 256, 32, 32, {24, 40, 70, 255}, {14, 22, 44, 255});
    Texture2D groundTex = LoadTextureFromImage(chk); UnloadImage(chk);
    SetTextureWrap(groundTex, TEXTURE_WRAP_REPEAT);
    SetTextureFilter(groundTex, TEXTURE_FILTER_BILINEAR);
    Image pnl = GenImageChecked(128, 128, 16, 16, {210, 215, 225, 255}, {170, 178, 190, 255});
    Texture2D panelTex = LoadTextureFromImage(pnl); UnloadImage(pnl);

    Mesh gm = GenMeshPlane(260, 260, 1, 1);
    Model ground = LoadModelFromMesh(gm);
    ground.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = groundTex;

    // 遠景の星
    std::vector<Vector3> stars;
    for (int i = 0; i < 160; i++)
        stars.push_back({(float)(rand() % 240 - 120), (float)(6 + rand() % 60), (float)(-20 - rand() % 120)});

    Camera3D cam{};
    cam.position = {0, 3.2f, 10}; cam.target = {0, 1, -10}; cam.up = {0, 1, 0};
    cam.fovy = 60; cam.projection = CAMERA_PERSPECTIVE;

    float px = 0, py = 1;
    float dist = 0;
    int life = 3, score = 0, chain = 0, phase = 1;
    float shotT = 0, spawnT = 0, overT = 0, muzzle = 0;
    bool started = false, over = false, clear = false, paused = false;
    bool fx = true;
    float shake = 0;
    float roll = 0;
    std::vector<Shot> shots;
    std::vector<Enemy> enemies;
    std::vector<EB> ebs;
    std::vector<Rock> rocks;
    std::vector<Part> parts;
    std::vector<Shock> shocks;
    auto burst = [&](Vector3 p, int n, Color c, float spd, float lf, float sz) {
        for (int i = 0; i < n && parts.size() < 800; i++)
            parts.push_back({p, {(float)(rand() % 200 - 100) / 14.0f * spd, (float)(rand() % 200 - 100) / 14.0f * spd, (float)(rand() % 200 - 100) / 14.0f * spd}, lf, lf, c, sz});
    };
    auto explode = [&](Vector3 p, Color c) {
        burst(p, 30, c, 1.0f, 0.7f, 0.35f);
        burst(p, 14, WHITE, 0.7f, 0.4f, 0.3f);
        if (shocks.size() < 24) shocks.push_back({p, 0.5f, 4.5f, 0.5f, 0.5f, c});
    };
    std::string msg = "照準で狙って撃て！岩は避けろ";
    Color fogC = {5, 7, 15, 255};

    int frame = 0;
    bool titleSaved = false, playSaved = false;
    // --shot用デモ配置
    auto setupDemo = [&]() {
        enemies.clear(); rocks.clear(); shots.clear(); ebs.clear(); parts.clear(); shocks.clear();
        enemies.push_back({{-3, 2, -18}, 2, 0, 0.5f});
        enemies.push_back({{3, 2.5f, -24}, 4, 1, 1.0f});
        enemies.push_back({{0, 1, -30}, 2, 0, 2.0f});
        rocks.push_back({{-5, 0.5f, -20}, 1.4f, 0});
        rocks.push_back({{5, 1.0f, -28}, 1.8f, 1});
        shots.push_back({{px - 0.8f, py, 0}, {0, 0, -60}});
        shots.push_back({{px + 0.8f, py, 0}, {0, 0, -60}});
        shots.push_back({{px, py, -4}, {0, 0, -60}});
        explode({-3, 2, -16}, ORANGE);
        burst({px - 0.55f, py, 7.5f}, 6, ORANGE, 0.3f, 0.35f, 0.25f);
    };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        if (IsKeyPressed(KEY_F1)) fx = !fx;
        if (!shotMode) {
            if (!started) { if (pad::Decide()) started = true; }
            else if (!over && !clear) { if (pad::Pause()) paused = !paused; }
            if ((over || clear) && pad::Decide()) {
                px = 0; py = 1; dist = 0; life = 3; score = 0; chain = 0; phase = 1;
                shots.clear(); enemies.clear(); ebs.clear(); rocks.clear(); parts.clear(); shocks.clear();
                over = clear = false; paused = false; started = true; overT = 0;
            }
        }

        if ((started && !over && !clear && !paused) || (shotMode && frame > 14)) {
            pad::Move m = shotMode ? pad::Move{0, 0} : pad::Get();
            if (shotMode) { px = sinf(frame * 0.03f) * 2.0f; py = 1.2f + sinf(frame * 0.05f) * 0.8f; }
            else {
                px += m.x * 10 * dt;
                py -= m.y * 6 * dt;
                px = std::clamp(px, -6.0f, 6.0f);
                py = std::clamp(py, -1.0f, 4.0f);
                roll = roll * 0.85f + m.x * 0.15f;
            }
            if (!shotMode) roll = roll * 0.9f + m.x * 0.1f;
            else roll = cosf(frame * 0.03f) * 0.4f;
            dist += 22 * dt;
            if (!shotMode && dist > phase * 400) {
                phase++;
                if (phase > 3) clear = true;
                else msg = TextFormat("エリア%d 突入！", phase);
            }
            shotT -= dt;
            bool wantShot = shotMode ? (frame % 12 == 0) : pad::DecideDown();
            if (wantShot && shotT <= 0) {
                shotT = 0.13f; muzzle = 0.08f;
                shots.push_back({{px, py, 6}, {0, 0, -60}});
                shots.push_back({{px - 0.8f, py, 6}, {0, 0, -60}});
                shots.push_back({{px + 0.8f, py, 6}, {0, 0, -60}});
            }
            if (!shotMode && pad::Special()) { px += m.x * 14 * dt; }

            spawnT -= dt;
            if (!shotMode && spawnT <= 0) {
                spawnT = std::max(0.35f, 0.9f - phase * 0.15f);
                int k = rand() % 3;
                float ex = (float)(rand() % 1200 / 100.0f - 6.0f);
                if (k == 0) enemies.push_back({{ex, 1 + rand() % 30 / 10.0f, -30}, 2, 0, 0});
                else if (k == 1) enemies.push_back({{ex, 2, -34}, 4, 1, 0});
                else rocks.push_back({{(float)(rand() % 1200 / 100.0f - 6.0f), (float)(rand() % 50 / 10.0f), -30}, 0.8f + rand() % 20 / 10.0f, 0});
            }
            // エンジン trail (毎フレーム加算パーティクル)
            Vector3 eL = {px - 0.55f, py, 7.9f}, eR = {px + 0.55f, py, 7.9f};
            if (parts.size() < 750) {
                float fl = 1.0f + sinf(frame * 0.6f) * 0.3f;
                parts.push_back({eL, {(float)(rand() % 20 - 10) / 40.0f, (float)(rand() % 20 - 10) / 40.0f, (4 + rand() % 6) * fl}, 0.35f, 0.35f, {255, 140, 40, 255}, 0.22f});
                parts.push_back({eR, {(float)(rand() % 20 - 10) / 40.0f, (float)(rand() % 20 - 10) / 40.0f, (4 + rand() % 6) * fl}, 0.35f, 0.35f, {80, 180, 255, 255}, 0.22f});
            }
            for (auto &s : shots) {
                s.p = Vector3Add(s.p, Vector3Scale(s.v, dt));
                if (s.p.z < -40) s.dead = true;
                for (auto &e : enemies) {
                    if (s.dead || e.dead) continue;
                    if (Vector3Distance(s.p, e.p) < 1.6f) {
                        s.dead = true; e.hp -= 1;
                        burst(s.p, 6, YELLOW, 0.8f, 0.3f, 0.25f);
                        if (e.hp <= 0) {
                            e.dead = true; chain++; score += 100 + chain * 10;
                            explode(e.p, ORANGE);
                        }
                        break;
                    }
                }
            }
            for (auto &e : enemies) {
                e.t += dt; e.p.z += 10 * dt;
                if (e.kind == 0) e.p.x += sinf(e.t * 2) * 3 * dt;
                if (e.p.z > 8) e.dead = true;
                if ((int)(e.t * 1.5f) != (int)((e.t - dt) * 1.5f) && ebs.size() < 200) {
                    Vector3 from = e.p;
                    Vector3 to = {px, py, 6};
                    Vector3 d = Vector3Subtract(to, from);
                    float l = Vector3Length(d) + 0.001f;
                    ebs.push_back({from, Vector3Scale(d, 16 / l)});
                }
                Vector3 sp = {px, py, 6};
                if (!e.dead && Vector3Distance(e.p, sp) < 1.8f) {
                    e.dead = true; life--; chain = 0;
                    explode(sp, RED); shake = 0.8f;
                    msg = "衝突！残機に注意";
                }
            }
            for (auto &r : rocks) {
                r.p.z += 12 * dt; r.spin += dt;
                if (r.p.z > 8) r.dead = true;
                Vector3 sp = {px, py, 6};
                if (!r.dead && Vector3Distance(r.p, sp) < 1.6f + r.s * 0.5f) {
                    r.dead = true; life--; chain = 0;
                    explode(sp, GRAY); shake = 1.0f;
                    msg = "岩に衝突！";
                }
            }
            for (auto &b : ebs) {
                b.p = Vector3Add(b.p, Vector3Scale(b.v, dt));
                if (b.p.z > 9) b.dead = true;
                Vector3 sp = {px, py, 6};
                if (!b.dead && Vector3Distance(b.p, sp) < 1.0f) {
                    b.dead = true; life--; chain = 0;
                    explode(sp, RED); shake = 0.7f;
                    msg = "被弾！";
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            rocks.erase(std::remove_if(rocks.begin(), rocks.end(), [](auto &r) { return r.dead; }), rocks.end());
            if (life < 0 && !shotMode) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        muzzle = std::max(0.0f, muzzle - dt);
        shake = std::max(0.0f, shake - dt * 1.8f);
        for (int i = (int)parts.size() - 1; i >= 0; i--) {
            parts[i].p = Vector3Add(parts[i].p, Vector3Scale(parts[i].v, dt));
            parts[i].life -= dt;
            if (parts[i].life <= 0) parts.erase(parts.begin() + i);
        }
        for (int i = (int)shocks.size() - 1; i >= 0; i--) {
            shocks[i].life -= dt;
            float k = 1.0f - shocks[i].life / shocks[i].maxLife;
            shocks[i].r = 0.5f + k * shocks[i].maxR;
            if (shocks[i].life <= 0) shocks.erase(shocks.begin() + i);
        }
        cam.position.x = px * 0.5f + (rand() % 100 / 100.0f - 0.5f) * shake;
        cam.position.y = 3.2f + (py - 1) * 0.3f;
        cam.target.x = px * 0.7f;

        BeginDrawing();
        ClearBackground(fogC);
        BeginMode3D(cam);
        // 地面テクスチャ + 移動グリッド + 遠景フォグ
        DrawModel(ground, {0, -2.2f, -30}, 1.0f, WHITE);
        // 高速感グリッド (distでスクロール)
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
        // 星空 + 遠景の山
        for (auto &s : stars) DrawSphere(s, 0.25f, WHITE);
        DrawCylinderEx({-28, -2, -70}, {-28, 14, -70}, 12, 2, 6, FogBlend({30, 34, 60, 255}, -40, fogC));
        DrawCylinderEx({26, -2, -80}, {26, 18, -80}, 14, 2, 6, FogBlend({30, 34, 60, 255}, -40, fogC));

        Vector3 sp = {px, py - 0.2f, 1.5f};
        DrawShip(sp, roll, panelTex, fogC);
        // マズルフラッシュ (加算)
        BeginBlendMode(BLEND_ADDITIVE);
        if (muzzle > 0) {
            DrawSphere({sp.x - 0.8f, sp.y, sp.z - 1.2f}, 0.5f, {255, 220, 120, 200});
            DrawSphere({sp.x + 0.8f, sp.y, sp.z - 1.2f}, 0.5f, {255, 220, 120, 200});
        }
        // エンジン炎
        float pulse = 1.0f + sinf(GetTime() * 30) * 0.25f;
        DrawSphere({sp.x - 0.55f, sp.y, sp.z + 2.0f}, 0.35f * pulse, {255, 150, 50, 200});
        DrawSphere({sp.x + 0.55f, sp.y, sp.z + 2.0f}, 0.35f * pulse, {120, 200, 255, 200});
        EndBlendMode();

        for (auto &e : enemies) {
            if (e.kind == 0) DrawEnemyFighter(e, fogC);
            else DrawEnemyGunship(e, fogC);
        }
        for (auto &r : rocks) DrawRock(r, fogC);

        // ビーム (芯+加算グロー)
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
        // パーティクル + 衝撃波 (加算)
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

        // 軽量フォグ + ビネット overlay (F1で切替, RTX4060でも余裕の2D数枚)
        if (fx) {
            DrawRectangleGradientV(0, 150, W, 180, {5, 7, 15, 0}, {120, 160, 220, 70});
            DrawRectangleGradientV(0, H - 120, W, 120, {0, 0, 0, 0}, {0, 0, 0, 90});
            DrawRectangleGradientH(0, 0, 140, H, {0, 0, 0, 110}, {0, 0, 0, 0});
            DrawRectangleGradientH(W - 140, 0, 140, H, {0, 0, 0, 0}, {0, 0, 0, 110});
        }

        DrawRectangle(0, 0, W, 56, {8, 14, 28, 230});
        jp::Text(font, TextFormat("3DレールSTG エリア%d/3 距離%.0f スコア%d 残機%d 連鎖%d 入力:%s FX:%s", std::min(phase, 3), dist, score, life, chain, pad::Name(), fx ? "ON" : "OFF"), 12, 12, 22, WHITE);
        jp::Text(font, msg.c_str(), 12, H - 30, 16, YELLOW);
        jp::Text(font, "移動:スティック/WASD 射撃:Z/A 回避:C/Y 停止:P 演出:F1", 560, H - 52, 15, GRAY);

        if (!started && !(shotMode && frame > 14)) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 160});
            jp::TextC(font, "3Dレールシューティング", W / 2, 240, 52, WHITE);
            jp::TextC(font, "奥へ進んで狙い撃つ立体STG", W / 2, 320, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 370, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "全エリア突破！", W / 2, 300, 56, GOLD); jp::TextC(font, TextFormat("スコア %d", score), W / 2, 370, 26, WHITE); jp::TextC(font, "決定で再挑戦", W / 2, 420, 22, LIGHTGRAY); }
        if (over && overT > 0.6f) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndDrawing();

        if (shotMode) {
            if (frame == 8 && !titleSaved) {
                Image img = LoadImageFromScreen();
                ExportImage(img, "shots/g3_title.png");
                UnloadImage(img);
                titleSaved = true;
            }
            if (frame == 14) { started = true; dist = 120; score = 1250; chain = 4; setupDemo(); }
            if (frame == 60 && !playSaved) {
                Image img = LoadImageFromScreen();
                ExportImage(img, "shots/g3_play.png");
                UnloadImage(img);
                playSaved = true;
            }
            if (frame > 75) break;
        }
        frame++;
    }
    UnloadTexture(groundTex);
    UnloadTexture(panelTex);
    UnloadModel(ground);
    UnloadFont(font);
    CloseWindow();
    return 0;
}
