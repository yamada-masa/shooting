// ゲーム3: 3Dレールシューティング (スターフォックス風)
// 奥へ自動前進、照準で狙い撃ち、障害物を回避。
// 横・縦とは別物。日本語 + コントローラー対応。箱だけ。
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
struct Part { Vector3 p, v; float life, max; Color c; };

int main() {
    InitWindow(W, H, "game_rail: 3Dレールシューティング");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    Camera3D cam{};
    cam.position = {0, 3.2f, 10}; cam.target = {0, 1, -10}; cam.up = {0, 1, 0};
    cam.fovy = 60; cam.projection = CAMERA_PERSPECTIVE;

    float px = 0, py = 1; // 自機の左右上下 (-6..6, -1..4)
    float dist = 0; // 進行距離
    int life = 3, score = 0, chain = 0, phase = 1;
    float shotT = 0, spawnT = 0, overT = 0, lockT = 0;
    bool started = false, over = false, clear = false, paused = false;
    float shake = 0, flash = 0;
    std::vector<Shot> shots;
    std::vector<Enemy> enemies;
    std::vector<EB> ebs;
    std::vector<Rock> rocks;
    std::vector<Part> parts;
    auto burst = [&](Vector3 p, int n, Color c) {
        for (int i = 0; i < n && parts.size() < 500; i++)
            parts.push_back({p, {(float)(rand() % 200 - 100) / 14.0f, (float)(rand() % 200 - 100) / 14.0f, (float)(rand() % 200 - 100) / 14.0f}, 0.6f, 0.6f, c});
    };
    std::string msg = "照準で狙って撃て！岩は避けろ";

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        if (!started) { if (pad::Decide()) started = true; }
        else if (!over && !clear) { if (pad::Pause()) paused = !paused; }
        if ((over || clear) && pad::Decide()) {
            px = 0; py = 1; dist = 0; life = 3; score = 0; chain = 0; phase = 1;
            shots.clear(); enemies.clear(); ebs.clear(); rocks.clear(); parts.clear();
            over = clear = false; paused = false; started = true; overT = 0;
        }

        if (started && !over && !clear && !paused) {
            pad::Move m = pad::Get();
            px += m.x * 10 * dt;
            py -= m.y * 6 * dt;
            px = std::clamp(px, -6.0f, 6.0f);
            py = std::clamp(py, -1.0f, 4.0f);
            dist += 22 * dt;
            if (dist > phase * 400) {
                phase++;
                if (phase > 3) clear = true;
                else msg = TextFormat("エリア%d 突入！", phase);
            }
            // 射撃: 照準直進
            shotT -= dt;
            if (pad::DecideDown() && shotT <= 0) {
                shotT = 0.13f;
                shots.push_back({{px, py, 6}, {0, 0, -60}});
                shots.push_back({{px - 0.8f, py, 6}, {0, 0, -60}});
                shots.push_back({{px + 0.8f, py, 6}, {0, 0, -60}});
            }
            // ロール回避 (特殊)
            if (pad::Special()) { px += m.x * 14 * dt; }

            // スポーン
            spawnT -= dt;
            if (spawnT <= 0) {
                spawnT = std::max(0.35f, 0.9f - phase * 0.15f);
                int k = rand() % 3;
                float ex = (float)(rand() % 1200 / 100.0f - 6.0f);
                if (k == 0) enemies.push_back({{ex, 1 + rand() % 30 / 10.0f, -30}, 2, 0, 0});
                else if (k == 1) enemies.push_back({{ex, 2, -34}, 4, 1, 0});
                else rocks.push_back({{(float)(rand() % 1200 / 100.0f - 6.0f), (float)(rand() % 50 / 10.0f), -30}, 0.8f + rand() % 20 / 10.0f, 0});
            }
            for (auto &s : shots) {
                s.p = Vector3Add(s.p, Vector3Scale(s.v, dt));
                if (s.p.z < -40) s.dead = true;
                for (auto &e : enemies) {
                    if (s.dead || e.dead) continue;
                    if (Vector3Distance(s.p, e.p) < 1.6f) {
                        s.dead = true; e.hp -= 1;
                        if (e.hp <= 0) {
                            e.dead = true; chain++; score += 100 + chain * 10;
                            burst(e.p, 24, ORANGE);
                        }
                        break;
                    }
                }
            }
            for (auto &e : enemies) {
                e.t += dt; e.p.z += 10 * dt;
                if (e.kind == 0) e.p.x += sinf(e.t * 2) * 3 * dt;
                if (e.p.z > 8) e.dead = true;
                // 敵弾
                if ((int)(e.t * 1.5f) != (int)((e.t - dt) * 1.5f) && ebs.size() < 200) {
                    Vector3 from = e.p;
                    Vector3 to = {px, py, 6};
                    Vector3 d = Vector3Subtract(to, from);
                    float l = Vector3Length(d) + 0.001f;
                    ebs.push_back({from, Vector3Scale(d, 16 / l)});
                }
                // 体当たり
                Vector3 sp = {px, py, 6};
                if (!e.dead && Vector3Distance(e.p, sp) < 1.8f) {
                    e.dead = true; life--; chain = 0;
                    burst(sp, 30, RED); shake = 0.8f;
                    msg = "衝突！残機に注意";
                }
            }
            for (auto &r : rocks) {
                r.p.z += 12 * dt; r.spin += dt;
                if (r.p.z > 8) r.dead = true;
                Vector3 sp = {px, py, 6};
                if (!r.dead && Vector3Distance(r.p, sp) < 1.6f + r.s * 0.5f) {
                    r.dead = true; life--; chain = 0;
                    burst(sp, 30, GRAY); shake = 1.0f;
                    msg = "岩に衝突！";
                }
            }
            for (auto &b : ebs) {
                b.p = Vector3Add(b.p, Vector3Scale(b.v, dt));
                if (b.p.z > 9) b.dead = true;
                Vector3 sp = {px, py, 6};
                if (!b.dead && Vector3Distance(b.p, sp) < 1.0f) {
                    b.dead = true; life--; chain = 0;
                    burst(sp, 24, RED); shake = 0.7f;
                    msg = "被弾！";
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            rocks.erase(std::remove_if(rocks.begin(), rocks.end(), [](auto &r) { return r.dead; }), rocks.end());
            if (life < 0) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        shake = std::max(0.0f, shake - dt * 1.8f);
        flash = std::max(0.0f, flash - dt * 2);
        for (int i = (int)parts.size() - 1; i >= 0; i--) {
            parts[i].p = Vector3Add(parts[i].p, Vector3Scale(parts[i].v, dt));
            parts[i].life -= dt;
            if (parts[i].life <= 0) parts.erase(parts.begin() + i);
        }
        cam.position.x = px * 0.5f + (rand() % 100 / 100.0f - 0.5f) * shake;
        cam.position.y = 3.2f + (py - 1) * 0.3f;
        cam.target.x = px * 0.7f;

        BeginDrawing();
        ClearBackground({5, 7, 15, 255});
        BeginMode3D(cam);
        DrawGrid(40, 4.0f);
        // 自機
        Vector3 sp = {px, py, 6};
        DrawCube(sp, 1.6f, 0.5f, 2.4f, DARKGRAY);
        DrawCube({px, py + 0.35f, 5.8f}, 0.7f, 0.5f, 1.1f, SKYBLUE);
        DrawCube({px - 1.1f, py, 6.3f}, 1.0f, 0.18f, 1.0f, GRAY);
        DrawCube({px + 1.1f, py, 6.3f}, 1.0f, 0.18f, 1.0f, GRAY);
        DrawCube({px, py, 7.4f}, 0.25f, 0.25f, 1.0f, ORANGE);
        // 敵・岩・弾
        for (auto &e : enemies) {
            Color c = e.kind == 0 ? MAROON : ORANGE;
            DrawCube(e.p, 1.6f, 1.0f, 1.6f, c);
            DrawSphere({e.p.x, e.p.y, e.p.z + 1.0f}, 0.4f, YELLOW);
        }
        for (auto &r : rocks) { DrawSphere(r.p, r.s, DARKGRAY); }
        for (auto &s : shots) DrawSphere(s.p, 0.18f, YELLOW);
        for (auto &b : ebs) DrawSphere(b.p, 0.28f, RED);
        for (auto &p : parts) {
            Color c = p.c; c.a = (unsigned char)(255 * (p.life / p.max));
            DrawSphere(p.p, 0.3f, c);
        }
        // 照準
        DrawSphere({px, py, -6}, 0.3f, GREEN);
        DrawCube({px - 1, py, -6}, 0.6f, 0.08f, 0.08f, GREEN);
        DrawCube({px + 1, py, -6}, 0.6f, 0.08f, 0.08f, GREEN);
        EndMode3D();

        DrawRectangle(0, 0, W, 56, {8, 14, 28, 230});
        jp::Text(font, TextFormat("3DレールSTG エリア%d/3 距離%.0f スコア%d 残機%d 連鎖%d 入力:%s", std::min(phase, 3), dist, score, life, chain, pad::Name()), 12, 12, 22, WHITE);
        jp::Text(font, msg.c_str(), 12, H - 30, 16, YELLOW);
        jp::Text(font, "移動:スティック/WASD 射撃:Z/A 回避ダッシュ:C/Y 停止:P", 560, H - 30, 15, GRAY);

        if (!started) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 160});
            jp::TextC(font, "3Dレールシューティング", W / 2, 240, 52, WHITE);
            jp::TextC(font, "奥へ進んで狙い撃つ立体STG", W / 2, 320, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 370, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "全エリア突破！", W / 2, 300, 56, GOLD); jp::TextC(font, TextFormat("スコア %d", score), W / 2, 370, 26, WHITE); jp::TextC(font, "決定で再挑戦", W / 2, 420, 22, LIGHTGRAY); }
        if (over && overT > 0.6f) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
    return 0;
}
