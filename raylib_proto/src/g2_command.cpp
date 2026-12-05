// ゲーム2: 白黒切替弾幕STG (斑鳩式)
// 自機と弾に白/黒の属性がある。同色に触れると吸収、同色を撃つと倍率上昇。
// 異色弾に当たると被弾。3本中いちばん戦略寄り。
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

static const int W = 1280, H = 720;
static const int PW = 640;
struct Shot { float x, y, vy; bool white; bool dead = false; };
struct EB { float x, y, vx, vy, r; bool white; bool dead = false; };
struct Enemy { float x, y, vy, hp, t; int kind; bool white; bool dead = false; };
struct Star { float y, s, v; };
struct Boom { float x, y, r, life; };

int main() {
    InitWindow(W, H, "game_ikaruga: 白黒切替STG");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    float px = PW / 2, py = 600;
    bool selfWhite = true; // 自機属性
    int life = 3, bomb = 3, score = 0, absorb = 0, chainW = 0, chainB = 0;
    float multW = 1.0f, multB = 1.0f, power = 1.0f;
    float shotT = 0, spawnT = 0, overT = 0;
    bool started = false, over = false, clear = false, paused = false;
    int phase = 1; float phaseT = 0;
    std::vector<Shot> shots;
    std::vector<EB> ebs;
    std::vector<Enemy> enemies;
    std::vector<Star> stars;
    std::vector<Boom> booms;
    for (int i = 0; i < 100; i++) stars.push_back({(float)(rand() % H), 1 + rand() % 3, 60 + rand() % 120});
    std::string msg = "同色は吸収、異色は回避。切替で稼げ";

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        if (!started) { if (pad::Decide()) started = true; }
        else if (!over && !clear) { if (pad::Pause()) paused = !paused; }
        if ((over || clear) && pad::Decide()) {
            px = PW / 2; py = 600; selfWhite = true;
            life = 3; bomb = 3; score = 0; absorb = 0; chainW = chainB = 0;
            multW = multB = 1.0f; power = 1.0f; phase = 1; phaseT = 0;
            shots.clear(); ebs.clear(); enemies.clear(); booms.clear();
            over = clear = false; overT = 0; started = true; paused = false;
        }

        // 属性切替
        if (started && !over && !clear && !paused) {
            if (pad::Special() || IsKeyPressed(KEY_C)) { selfWhite = !selfWhite; msg = selfWhite ? "白に切替" : "黒に切替"; }
            if (pad::Any() && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) selfWhite = !selfWhite;
        }

        if (started && !over && !clear && !paused) {
            pad::Move m = pad::Get();
            float sp = 360;
            px += m.x * sp * dt;
            py += m.y * sp * dt;
            px = std::clamp(px, 20.0f, (float)PW - 20);
            py = std::clamp(py, 80.0f, (float)H - 30);

            shotT -= dt;
            if (pad::DecideDown() && shotT <= 0) {
                shotT = 0.10f;
                shots.push_back({px - 8, py - 20, -800, selfWhite});
                shots.push_back({px + 8, py - 20, -800, selfWhite});
            }
            if ((IsKeyPressed(KEY_X)) && bomb > 0 && !ebs.empty()) {
                bomb--; ebs.clear();
                booms.push_back({px, py - 100, 20, 0.8f});
                msg = "ボム！弾消去";
            }

            phaseT += dt;
            if (phaseT > 28) { phaseT = 0; phase++; if (phase > 3) clear = true; else msg = TextFormat("第%d面 突入！", phase); }
            spawnT -= dt;
            if (spawnT <= 0) {
                spawnT = std::max(0.35f, 1.0f - phase * 0.15f);
                bool w = rand() % 2 == 0;
                int k = rand() % 3;
                enemies.push_back({(float)(40 + rand() % (PW - 80)), -30, 90 + phase * 20, (float)(3 + phase), 0, k, w});
            }
            for (auto &s : shots) { s.y += s.vy * dt; if (s.y < -20) s.dead = true; }
            for (auto &e : enemies) {
                e.t += dt; e.y += e.vy * dt;
                if (e.y > H + 40) e.dead = true;
                // 白黒混成弾
                if ((int)(e.t * 2) != (int)((e.t - dt) * 2) && ebs.size() < 280) {
                    if (e.kind == 0) {
                        float dx = px - e.x, dy = py - e.y;
                        float d = sqrtf(dx * dx + dy * dy) + 1;
                        ebs.push_back({e.x, e.y, dx / d * 230, dy / d * 230, 5, e.white});
                    } else if (e.kind == 1) {
                        for (int a = 0; a < 6; a++) {
                            float an = e.t + a * 1.047f;
                            ebs.push_back({e.x, e.y, cosf(an) * 150, sinf(an) * 150 + 60, 5, !e.white});
                        }
                    } else {
                        for (int a = -1; a <= 1; a++) ebs.push_back({e.x, e.y, (float)a * 90, 210, 6, e.white});
                    }
                }
                for (auto &s : shots) {
                    if (s.dead || e.dead) continue;
                    float dx = s.x - e.x, dy = s.y - e.y;
                    if (dx * dx + dy * dy < 26 * 26) {
                        s.dead = true;
                        if (s.white == e.white) {
                            e.hp -= power * 2; // 同色に倍率
                            if (selfWhite) { multW = std::min(5.0f, multW + 0.1f); } else { multB = std::min(5.0f, multB + 0.1f); }
                        } else {
                            e.hp -= power * 0.5f; // 逆色は半減
                        }
                        if (e.hp <= 0) {
                            e.dead = true;
                            float m = selfWhite ? multW : multB;
                            score += (int)(150 * m);
                            booms.push_back({e.x, e.y, 8, 0.35f});
                        }
                        break;
                    }
                }
            }
            // 敵弾と自機: 同色は吸収、異色は被弾
            for (auto &b : ebs) {
                b.x += b.vx * dt; b.y += b.vy * dt;
                if (b.x < -20 || b.x > PW + 20 || b.y < -20 || b.y > H + 20) b.dead = true;
                float dx = b.x - px, dy = b.y - py;
                float d2 = dx * dx + dy * dy;
                if (!b.dead && d2 < 12 * 12) {
                    if (b.white == selfWhite) {
                        b.dead = true; absorb++; score += 30;
                        if (selfWhite) { chainW++; multW = std::min(5.0f, multW + 0.05f); } else { chainB++; multB = std::min(5.0f, multB + 0.05f); }
                        if (absorb % 20 == 0) msg = "吸収で倍率上昇！";
                    } else {
                        b.dead = true; life--;
                        chainW = chainB = 0; multW = multB = 1.0f;
                        booms.push_back({px, py, 16, 0.5f});
                        px = PW / 2; py = 600;
                        msg = "異色弾に被弾！";
                    }
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            for (auto &b : booms) { b.r += 150 * dt; b.life -= dt; }
            booms.erase(std::remove_if(booms.begin(), booms.end(), [](auto &b) { return b.life <= 0; }), booms.end());
            if (life < 0) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        for (auto &s : stars) { s.y += s.v * dt; if (s.y > H) s.y = 0; }

        BeginDrawing();
        ClearBackground(selfWhite ? Color{14, 16, 26, 255} : Color{26, 12, 16, 255});
        DrawRectangle(0, 0, PW, H, {8, 12, 26, 255});
        DrawRectangleLines(0, 0, PW, H, selfWhite ? WHITE : Color{60, 60, 70, 255});
        for (auto &s : stars) DrawRectangle(20, (int)s.y, (int)s.s, (int)(s.s * 3), {50, 70, 110, 255});
        if (!over) {
            Color sc = selfWhite ? WHITE : BLACK;
            DrawTriangle({px, py - 20}, {px - 14, py + 14}, {px + 14, py + 14}, selfWhite ? WHITE : DARKGRAY);
            DrawCircle((int)px, (int)py, 7, sc);
            DrawCircleLines((int)px, (int)py, 7, selfWhite ? BLACK : WHITE);
            DrawCircleLines((int)px, (int)py, 26, selfWhite ? WHITE : GRAY);
        }
        for (auto &s : shots) {
            Color c = s.white ? WHITE : BLACK;
            DrawRectangle((int)s.x - 2, (int)s.y - 8, 4, 14, c);
            DrawRectangleLines((int)s.x - 2, (int)s.y - 8, 4, 14, s.white ? GRAY : WHITE);
        }
        for (auto &e : enemies) {
            Color c = e.white ? WHITE : BLACK;
            DrawCircle((int)e.x, (int)e.y, 14, c);
            DrawCircleLines((int)e.x, (int)e.y, 14, e.white ? GRAY : WHITE);
            DrawCircle((int)e.x, (int)e.y, 6, e.white ? GRAY : WHITE);
        }
        for (auto &b : ebs) {
            if (b.white) { DrawCircle((int)b.x, (int)b.y, (int)b.r, WHITE); DrawCircle((int)b.x, (int)b.y, (int)(b.r / 2), GRAY); }
            else { DrawCircle((int)b.x, (int)b.y, (int)b.r, BLACK); DrawCircleLines((int)b.x, (int)b.y, (int)b.r, WHITE); }
        }
        for (auto &b : booms) DrawCircleLines((int)b.x, (int)b.y, b.r, ORANGE);

        DrawRectangle(PW, 0, W - PW, H, {10, 14, 28, 255});
        jp::Text(font, "白黒切替STG", PW + 20, 20, 34, WHITE);
        jp::Text(font, TextFormat("自機:%s", selfWhite ? "白" : "黒"), PW + 20, 80, 30, selfWhite ? WHITE : GRAY);
        jp::Text(font, TextFormat("スコア %d", score), PW + 20, 130, 26, YELLOW);
        jp::Text(font, TextFormat("残機 %d  ボム %d", life, bomb), PW + 20, 175, 24, WHITE);
        jp::Text(font, TextFormat("白倍率 %.1f (連鎖%d)", multW, chainW), PW + 20, 220, 20, WHITE);
        jp::Text(font, TextFormat("黒倍率 %.1f (連鎖%d)", multB, chainB), PW + 20, 250, 20, GRAY);
        jp::Text(font, TextFormat("吸収 %d  第%d面/3", absorb, phase), PW + 20, 285, 20, SKYBLUE);
        jp::Text(font, TextFormat("入力:%s", pad::Name()), PW + 20, 325, 18, GRAY);
        jp::Text(font, "切替:C/Y/B", PW + 20, 365, 22, YELLOW);
        jp::Text(font, "同色吸収 異色回避", PW + 20, 400, 20, WHITE);
        jp::Text(font, "同色攻撃で倍率上昇", PW + 20, 430, 20, WHITE);
        jp::Text(font, msg.c_str(), PW + 20, 480, 18, LIGHTGRAY);
        jp::Text(font, "移動:スティック/WASD", PW + 20, 540, 16, GRAY);
        jp::Text(font, "射撃:Z/A 停止:P", PW + 20, 565, 16, GRAY);

        if (!started) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 160});
            jp::TextC(font, "白黒切替シューティング", W / 2, 240, 48, WHITE);
            jp::TextC(font, "斑鳩式。同色を吸収して倍率を上げろ", W / 2, 320, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 370, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "全3面制覇！", W / 2, 300, 56, GOLD); jp::TextC(font, TextFormat("スコア %d 吸収 %d", score, absorb), W / 2, 370, 26, WHITE); jp::TextC(font, "決定で再挑戦", W / 2, 420, 22, LIGHTGRAY); }
        if (over && overT > 0.6f) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
    return 0;
}
