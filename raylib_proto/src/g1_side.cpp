// ゲーム1: 横スクロールSTG (グラディウス風)
// 2Dだけ。パワーカプセルで SPEED → MISSILE → DOUBLE → LASER → OPTION → BARRIER。
// 日本語 + コントローラー対応。箱と丸だけ。
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

static const int W = 1280, H = 720;
struct Shot { float x, y, vx; bool dead = false; bool missile = false; };
struct Enemy { float x, y, vx, hp; int kind; float t = 0; bool dead = false; };
struct Cap { float x, y; bool dead = false; };
struct Star { float x, y, s; };
struct Boom { float x, y, r, life; };

int main() {
    InitWindow(W, H, "game_side: 横スクロールSTG");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    float px = 200, py = 360;
    float speed = 300;
    int life = 3, score = 0, stage = 1;
    float scroll = 0, spawnT = 0, shotT = 0, overT = 0;
    bool started = false, over = false, clear = false, paused = false;
    int power = 0, stock = 0; // power: 取得ゲージ位置 0..6, stock: 未使用カプセル
    bool hasMissile = false, hasDouble = false, hasLaser = false, hasOption = false, hasBarrier = false;
    int barrierHp = 0;
    float optX = 0, optY = 0;
    std::vector<Shot> shots;
    std::vector<Enemy> enemies;
    std::vector<Cap> caps;
    std::vector<Star> stars;
    std::vector<Boom> booms;
    std::vector<std::pair<float, float>> trail;
    for (int i = 0; i < 120; i++) stars.push_back({(float)(rand() % W), (float)(rand() % H), 1 + rand() % 3});

    const char *gauge[7] = {"SPEED", "MISSILE", "DOUBLE", "LASER", "OPTION", "BARRIER", "復活"};
    std::string msg = "Z/パッドA:開始・射撃 C/Y:パワーアップ";

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        if (!started) {
            if (pad::Decide()) { started = true; }
        } else if (!over && !clear) {
            if (pad::Pause()) paused = !paused;
        }
        if ((over || clear) && pad::Decide()) {
            px = 200; py = 360; life = 3; score = 0; stage = 1; scroll = 0;
            shots.clear(); enemies.clear(); caps.clear(); booms.clear(); trail.clear();
            power = 0; stock = 0;
            hasMissile = hasDouble = hasLaser = hasOption = hasBarrier = false;
            barrierHp = 0; over = clear = false; overT = 0; started = true; paused = false;
        }

        if (started && !over && !clear && !paused) {
            // 移動: パッド優先
            pad::Move m = pad::Get();
            px += m.x * speed * dt;
            py += m.y * speed * dt;
            px = std::clamp(px, 40.0f, (float)W - 40);
            py = std::clamp(py, 60.0f, (float)H - 40);
            trail.push_back({px, py});
            if (trail.size() > 40) trail.erase(trail.begin());
            if (hasOption && !trail.empty()) {
                auto p = trail.size() > 20 ? trail[trail.size() - 20] : trail[0];
                optX = p.first - 40; optY = p.second;
            }

            // 射撃
            shotT -= dt;
            if (pad::DecideDown() && shotT <= 0) {
                shotT = hasLaser ? 0.22f : 0.14f;
                shots.push_back({px + 30, py, 700});
                if (hasDouble) shots.push_back({px + 10, py - 14, 650});
                if (hasMissile) shots.push_back({px, py + 20, 300, false, true});
                if (hasOption) shots.push_back({optX + 30, optY, 700});
            }
            // パワーアップ発動
            if (pad::Special() && stock > 0) {
                int pick = power % 7;
                if (pick == 0) speed = std::min(520.0f, speed + 60);
                if (pick == 1) hasMissile = true;
                if (pick == 2) hasDouble = true;
                if (pick == 3) hasLaser = true;
                if (pick == 4) hasOption = true;
                if (pick == 5) { hasBarrier = true; barrierHp = 3; }
                if (pick == 6 && life < 5) life++;
                stock--; power = 0;
            }

            scroll += dt * 120;
            spawnT -= dt;
            if (spawnT <= 0) {
                spawnT = std::max(0.35f, 0.9f - stage * 0.08f);
                int k = rand() % 3;
                float ey = 80 + rand() % (H - 160);
                if (k == 0) enemies.push_back({(float)W + 40, ey, -160 - stage * 20, 1, 0});
                else if (k == 1) enemies.push_back({(float)W + 40, ey, -110 - stage * 10, 3, 1});
                else enemies.push_back({(float)W + 40, 100, -140, 2, 2, (float)(rand() % 100 / 100.0)});
                if (rand() % 5 == 0) caps.push_back({(float)W + 40, (float)(80 + rand() % (H - 160))});
            }
            // 弾
            for (auto &s : shots) {
                s.x += s.vx * dt;
                if (s.missile) s.y += 260 * dt;
                if (s.x > W + 40 || s.y > H + 40) s.dead = true;
            }
            // 敵
            for (auto &e : enemies) {
                e.t += dt;
                e.x += e.vx * dt;
                if (e.kind == 2) e.y = 200 + sinf(e.t * 2 + e.y) * 140;
                if (e.x < -60) e.dead = true;
                for (auto &s : shots) {
                    if (s.dead || e.dead) continue;
                    float dx = s.x - e.x, dy = s.y - e.y;
                    if (dx * dx + dy * dy < 28 * 28) {
                        s.dead = true; e.hp -= hasLaser ? 2 : 1;
                        if (e.hp <= 0) {
                            e.dead = true; score += e.kind == 1 ? 150 : 100;
                            booms.push_back({e.x, e.y, 10, 0.4f});
                            if (rand() % 4 == 0) caps.push_back({e.x, e.y});
                        }
                        break;
                    }
                }
                // 自機衝突
                float dx = e.x - px, dy = e.y - py;
                if (!e.dead && dx * dx + dy * dy < 30 * 30) {
                    e.dead = true;
                    if (hasBarrier && barrierHp > 0) { barrierHp--; if (barrierHp <= 0) hasBarrier = false; }
                    else { life--; px = 200; py = 360; }
                    booms.push_back({px, py, 14, 0.5f});
                }
            }
            for (auto &c : caps) {
                c.x -= 140 * dt;
                if (c.x < -30) c.dead = true;
                float dx = c.x - px, dy = c.y - py;
                if (!c.dead && dx * dx + dy * dy < 34 * 34) {
                    c.dead = true; stock++; power++;
                    msg = "カプセル取得！ C/Yでパワーアップ";
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &s) { return s.dead; }), enemies.end());
            caps.erase(std::remove_if(caps.begin(), caps.end(), [](auto &s) { return s.dead; }), caps.end());
            for (auto &b : booms) { b.r += 160 * dt; b.life -= dt; }
            booms.erase(std::remove_if(booms.begin(), booms.end(), [](auto &b) { return b.life <= 0; }), booms.end());

            if (score >= stage * 1500) {
                stage++;
                if (stage > 3) clear = true;
                else msg = "ステージクリア！ 次へ";
            }
            if (life <= 0) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        for (auto &s : stars) { s.x -= (20 + s.s * 30) * dt; if (s.x < 0) { s.x = W; s.y = (float)(rand() % H); } }

        BeginDrawing();
        ClearBackground({6, 10, 24, 255});
        for (auto &s : stars) DrawRectangle((int)s.x, (int)s.y, (int)s.s, (int)s.s, {60, 80, 120, 255});
        // 地形
        DrawRectangle(0, 0, W, 46, {20, 30, 50, 255});
        DrawRectangle(0, H - 26, W, 26, {20, 30, 50, 255});
        for (int x = 0; x < W; x += 80) {
            int h = 14 + (int)(10 * sinf((x + scroll) * 0.02f));
            DrawRectangle(x, 46 - h + 14, 80, h, {26, 40, 64, 255});
            DrawRectangle(x, H - 26, 80, 12, {26, 40, 64, 255});
        }
        // 自機
        if (!over) {
            DrawTriangle({px + 26, py}, {px - 14, py - 14}, {px - 14, py + 14}, SKYBLUE);
            DrawRectangle((int)(px - 14), (int)(py - 4), 18, 8, WHITE);
            if (hasBarrier && barrierHp > 0) DrawCircleLines((int)px, (int)py, 30, GREEN);
            if (hasOption) {
                DrawTriangle({optX + 20, optY}, {optX - 10, optY - 10}, {optX - 10, optY + 10}, VIOLET);
            }
        }
        for (auto &s : shots) {
            if (s.missile) DrawRectangle((int)s.x, (int)s.y, 10, 5, ORANGE);
            else if (hasLaser) DrawRectangle((int)s.x, (int)s.y - 2, 26, 5, SKYBLUE);
            else DrawCircle((int)s.x, (int)s.y, 4, YELLOW);
        }
        for (auto &e : enemies) {
            Color c = e.kind == 0 ? RED : (e.kind == 1 ? ORANGE : PURPLE);
            DrawRectangle((int)(e.x - 16), (int)(e.y - 12), 32, 24, c);
            DrawRectangle((int)(e.x + 14), (int)(e.y - 4), 10, 8, DARKGRAY);
        }
        for (auto &c : caps) { DrawCircle((int)c.x, (int)c.y, 10, GOLD); DrawCircle((int)c.x, (int)c.y, 10, RED); jp::Text(font, "P", c.x - 8, c.y - 13, 20, WHITE); }
        for (auto &b : booms) DrawCircleLines((int)b.x, (int)b.y, b.r, ORANGE);

        // HUD 日本語
        DrawRectangle(0, 0, W, 46, {8, 14, 28, 230});
        jp::Text(font, TextFormat("スコア %d   ステージ %d/3   残機 %d   入力:%s", score, stage, life, pad::Name()), 12, 10, 22, WHITE);
        // パワーゲージ
        for (int i = 0; i < 7; i++) {
            Color c = (power % 7 == i && stock > 0) ? GOLD : DARKGRAY;
            DrawRectangle(880 + i * 56, 8, 52, 30, c);
            jp::Text(font, gauge[i], 880 + i * 56 + 4, 13, 14, BLACK);
        }
        jp::Text(font, TextFormat("カプセル %d", stock), 880, 40, 14, GRAY);
        jp::Text(font, msg.c_str(), 12, H - 24, 16, LIGHTGRAY);
        jp::Text(font, "移動:左スティック/十字/WASD 射撃:Z/A 強化:C/Y 停止:P", 560, H - 24, 14, GRAY);

        if (!started) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 160});
            jp::TextC(font, "横スクロールSTG", W / 2, 220, 56, WHITE);
            jp::TextC(font, "パワーカプセルを取って強化しよう", W / 2, 300, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 350, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "全ステージ制覇！", W / 2, 300, 56, GOLD); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        if (over && overT > 0.6f) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
    return 0;
}
