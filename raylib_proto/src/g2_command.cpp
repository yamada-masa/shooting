// ゲーム2: 白黒切替弾幕STG (斑鳩式) - visual upgrade版
// 白/黒テクスチャ生成、背景極性、吸収パーティクル、1-passシェーダ(F1)、--shot撮影
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <filesystem>

static const int W = 1280, H = 720;
static const int PW = 640;
struct Shot { float x, y, vy; bool white; bool dead = false; };
struct EB { float x, y, vx, vy, r; bool white; bool dead = false; };
struct Enemy { float x, y, vy, hp, t; int kind; bool white; bool dead = false; };
struct Star { float y, s, v; };
struct Boom { float x, y, r, life; };
struct Part { float x, y, vx, vy, life, max; bool white; float sz; };

// RenderTextureでコード生成スプライトを作る
static Texture2D BakeTex(int sz, void (*draw)(int)) {
    RenderTexture2D rt = LoadRenderTexture(sz, sz);
    BeginTextureMode(rt);
    ClearBackground(BLANK);
    draw(sz);
    EndTextureMode();
    Image img = LoadImageFromTexture(rt.texture);
    ImageFlipVertical(&img);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    UnloadRenderTexture(rt);
    return tex;
}

static bool g_drawWhite = true;
static int g_drawKind = 0;
static bool g_drawEnemyBullet = false;

static void DrawShipSprite(int sz) {
    float c = sz / 2.0f;
    Color body = g_drawWhite ? WHITE : Color{22, 22, 30, 255};
    Color edge = g_drawWhite ? Color{120, 150, 200, 255} : WHITE;
    Color core = g_drawWhite ? Color{120, 200, 255, 255} : Color{255, 140, 60, 255};
    Color sub  = g_drawWhite ? Color{200, 220, 255, 255} : Color{90, 90, 110, 255};
    DrawTriangle({c, 4}, {c - 22, (float)sz - 8}, {c + 22, (float)sz - 8}, body);
    DrawTriangleLines({c, 4}, {c - 22, (float)sz - 8}, {c + 22, (float)sz - 8}, edge);
    DrawRectangle((int)(c - 4), (int)(c - 6), 8, 26, sub);
    DrawCircle((int)c, (int)(c + 6), 9, core);
    DrawCircleLines((int)c, (int)(c + 6), 9, edge);
    DrawCircle((int)c, (int)(c + 6), 4, g_drawWhite ? Color{20, 30, 60, 255} : WHITE);
    // 翼端ライト
    DrawCircle((int)(c - 20), sz - 10, 4, core);
    DrawCircle((int)(c + 20), sz - 10, 4, core);
}
static void DrawEnemySprite(int sz) {
    float c = sz / 2.0f;
    Color body = g_drawWhite ? WHITE : Color{18, 18, 26, 255};
    Color edge = g_drawWhite ? Color{130, 130, 150, 255} : Color{255, 255, 255, 255};
    Color core = g_drawWhite ? Color{255, 200, 120, 255} : Color{150, 120, 255, 255};
    if (g_drawKind == 0) {
        DrawCircle((int)c, (int)c, 24, body);
        DrawCircleLines((int)c, (int)c, 24, edge);
        DrawCircleLines((int)c, (int)c, 17, edge);
        DrawCircle((int)c, (int)c, 8, core);
        DrawCircle((int)c, (int)c, 3, g_drawWhite ? BLACK : WHITE);
    } else if (g_drawKind == 1) {
        DrawRectangle((int)(c - 22), (int)(c - 16), 44, 32, body);
        DrawRectangleLines((int)(c - 22), (int)(c - 16), 44, 32, edge);
        DrawRectangle((int)(c - 8), (int)(c - 8), 16, 16, core);
        DrawTriangle({c - 26, c}, {c - 34, c - 10}, {c - 34, c + 10}, edge);
        DrawTriangle({c + 26, c}, {c + 34, c - 10}, {c + 34, c + 10}, edge);
    } else {
        for (int i = 0; i < 6; i++) {
            float a = i * 1.047f;
            float x = c + cosf(a) * 18, y = c + sinf(a) * 18;
            DrawCircle((int)x, (int)y, 9, body);
            DrawCircleLines((int)x, (int)y, 9, edge);
        }
        DrawCircle((int)c, (int)c, 10, core);
        DrawCircleLines((int)c, (int)c, 10, edge);
    }
}
static void DrawBulletSprite(int sz) {
    float c = sz / 2.0f;
    if (g_drawEnemyBullet) {
        if (g_drawWhite) {
            DrawCircle((int)c, (int)c, 12, WHITE);
            DrawCircle((int)c, (int)c, 6, Color{150, 170, 200, 255});
            DrawCircle((int)c, (int)c, 2, Color{40, 60, 120, 255});
        } else {
            DrawCircle((int)c, (int)c, 12, Color{10, 10, 14, 255});
            DrawCircleLines((int)c, (int)c, 12, WHITE);
            DrawCircleLines((int)c, (int)c, 8, Color{200, 200, 220, 255});
            DrawCircle((int)c, (int)c, 3, Color{255, 120, 80, 255});
        }
    } else {
        // 自弾: 縦長
        Color b = g_drawWhite ? WHITE : Color{25, 25, 35, 255};
        Color e = g_drawWhite ? Color{120, 180, 255, 255} : Color{255, 160, 80, 255};
        DrawRectangle((int)(c - 4), 4, 8, sz - 8, b);
        DrawRectangleLines((int)(c - 4), 4, 8, sz - 8, e);
        DrawCircle((int)c, 8, 5, e);
    }
}

static const char *kFrag = R"GLSL(
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec2 resolution;
uniform float time;
uniform float polarity;
uniform int useFx;
out vec4 finalColor;
void main() {
    vec4 c = texture(texture0, fragTexCoord);
    if (useFx == 1) {
        vec2 uv = fragTexCoord;
        float d = length(uv - vec2(0.5, 0.5)) * 1.35;
        float vig = smoothstep(1.05, 0.35, d);
        c.rgb *= mix(0.72, 1.0, vig);
        float scan = 0.965 + 0.035 * sin(uv.y * resolution.y * 1.4 + time * 6.0);
        c.rgb *= scan;
        vec3 tintW = vec3(0.05, 0.08, 0.16);
        vec3 tintB = vec3(0.16, 0.05, 0.07);
        vec3 tint = mix(tintW, tintB, polarity);
        c.rgb += tint * 0.35 * (1.0 - vig);
        // 極性グロー: 白時は上部、黒時は下部をうっすら光らせる
        float band = mix(1.0 - uv.y, uv.y, polarity);
        c.rgb += vec3(0.05, 0.06, 0.09) * band * 0.5;
    }
    finalColor = c;
}
)GLSL";

int main(int argc, char **argv) {
    bool shotMode = false;
    for (int i = 1; i < argc; i++) if (std::string(argv[i]) == "--shot") shotMode = true;

    InitWindow(W, H, "game_ikaruga: 白黒切替STG");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    // コード生成テクスチャ
    g_drawWhite = true;  Texture2D shipW = BakeTex(64, DrawShipSprite);
    g_drawWhite = false; Texture2D shipB = BakeTex(64, DrawShipSprite);
    Texture2D enemyW[3], enemyB[3];
    for (int k = 0; k < 3; k++) {
        g_drawKind = k; g_drawWhite = true;  enemyW[k] = BakeTex(64, DrawEnemySprite);
        g_drawKind = k; g_drawWhite = false; enemyB[k] = BakeTex(64, DrawEnemySprite);
    }
    g_drawEnemyBullet = false; g_drawWhite = true;  Texture2D shotW = BakeTex(32, DrawBulletSprite);
    g_drawEnemyBullet = false; g_drawWhite = false; Texture2D shotB = BakeTex(32, DrawBulletSprite);
    g_drawEnemyBullet = true;  g_drawWhite = true;  Texture2D ebulW = BakeTex(32, DrawBulletSprite);
    g_drawEnemyBullet = true;  g_drawWhite = false; Texture2D ebulB = BakeTex(32, DrawBulletSprite);

    Shader fx = LoadShaderFromMemory(0, kFrag);
    int locRes = GetShaderLocation(fx, "resolution");
    int locTime = GetShaderLocation(fx, "time");
    int locPol = GetShaderLocation(fx, "polarity");
    int locOn = GetShaderLocation(fx, "useFx");
    float res[2] = {(float)W, (float)H};
    SetShaderValue(fx, locRes, res, SHADER_UNIFORM_VEC2);
    bool fxOn = true;

    RenderTexture2D scene = LoadRenderTexture(W, H);

    float px = PW / 2, py = 600;
    bool selfWhite = true;
    int life = 3, bomb = 3, score = 0, absorb = 0, chainW = 0, chainB = 0;
    float multW = 1.0f, multB = 1.0f, power = 1.0f;
    float shotT = 0, spawnT = 0, overT = 0, fxTime = 0;
    bool started = false, over = false, clear = false, paused = false;
    int phase = 1; float phaseT = 0;
    std::vector<Shot> shots;
    std::vector<EB> ebs;
    std::vector<Enemy> enemies;
    std::vector<Star> stars;
    std::vector<Boom> booms;
    std::vector<Part> parts;
    for (int i = 0; i < 100; i++) stars.push_back({(float)(rand() % H), (float)(1 + rand() % 3), (float)(60 + rand() % 120)});
    std::string msg = "同色は吸収、異色は回避。切替で稼げ";

    if (shotMode) std::filesystem::create_directories("shots");
    int frame = 0;
    bool titleSaved = false, playSaved = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        frame++;
        fxTime += dt;

        if (IsKeyPressed(KEY_F1)) fxOn = !fxOn;

        if (shotMode) {
            // 自動デモ: タイトル→開始→豪華プレイ
            if (frame == 5 && !titleSaved) { /* 下で保存 */ }
            if (frame == 12) started = true;
            if (started && !over && !clear) {
                px = PW / 2 + sinf(frame * 0.025f) * 220;
                py = 520 + cosf(frame * 0.017f) * 110;
                if (frame % 150 == 0) { selfWhite = !selfWhite; }
                shotT -= dt;
                if (shotT <= 0) {
                    shotT = 0.10f;
                    shots.push_back({px - 8, py - 20, -800, selfWhite});
                    shots.push_back({px + 8, py - 20, -800, selfWhite});
                }
            }
        } else {
            if (!started) { if (pad::Decide()) started = true; }
            else if (!over && !clear) { if (pad::Pause()) paused = !paused; }
        }
        if ((over || clear) && pad::Decide() && !shotMode) {
            px = PW / 2; py = 600; selfWhite = true;
            life = 3; bomb = 3; score = 0; absorb = 0; chainW = chainB = 0;
            multW = multB = 1.0f; power = 1.0f; phase = 1; phaseT = 0;
            shots.clear(); ebs.clear(); enemies.clear(); booms.clear(); parts.clear();
            over = clear = false; overT = 0; started = true; paused = false;
        }

        if (!shotMode && started && !over && !clear && !paused) {
            if (pad::Special() || IsKeyPressed(KEY_C)) { selfWhite = !selfWhite; msg = selfWhite ? "白に切替" : "黒に切替"; }
            if (pad::Any() && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) selfWhite = !selfWhite;
        }

        if (started && !over && !clear && !paused) {
            if (!shotMode) {
                pad::Move m = pad::Get();
                float sp = 360;
                px += m.x * sp * dt;
                py += m.y * sp * dt;
                px = std::clamp(px, 20.0f, (float)PW - 20);
                py = std::clamp(py, 80.0f, (float)H - 30);
            } else {
                px = std::clamp(px, 20.0f, (float)PW - 20);
                py = std::clamp(py, 80.0f, (float)H - 30);
            }

            if (!shotMode) {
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
            }

            phaseT += dt;
            if (phaseT > 28) { phaseT = 0; phase++; if (phase > 3) clear = true; else msg = TextFormat("第%d面 突入！", phase); }
            spawnT -= dt;
            if (spawnT <= 0) {
                spawnT = std::max(0.35f, 1.0f - phase * 0.15f);
                bool w = rand() % 2 == 0;
                int k = rand() % 3;
                enemies.push_back({(float)(40 + rand() % (PW - 80)), -30, (float)(90 + phase * 20), (float)(3 + phase), 0, k, w});
            }
            for (auto &s : shots) { s.y += s.vy * dt; if (s.y < -20) s.dead = true; }
            for (auto &e : enemies) {
                e.t += dt; e.y += e.vy * dt;
                if (e.y > H + 40) e.dead = true;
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
                            e.hp -= power * 2;
                            if (selfWhite) { multW = std::min(5.0f, multW + 0.1f); } else { multB = std::min(5.0f, multB + 0.1f); }
                        } else {
                            e.hp -= power * 0.5f;
                        }
                        if (e.hp <= 0) {
                            e.dead = true;
                            float m = selfWhite ? multW : multB;
                            score += (int)(150 * m);
                            booms.push_back({e.x, e.y, 8, 0.35f});
                            for (int i = 0; i < 10; i++) {
                                float a = (float)(rand() % 628) / 100.0f;
                                parts.push_back({e.x, e.y, cosf(a) * (60 + rand() % 120), sinf(a) * (60 + rand() % 120), 0.5f, 0.5f, e.white, 3});
                            }
                        }
                        break;
                    }
                }
            }
            for (auto &b : ebs) {
                b.x += b.vx * dt; b.y += b.vy * dt;
                if (b.x < -20 || b.x > PW + 20 || b.y < -20 || b.y > H + 20) b.dead = true;
                float dx = b.x - px, dy = b.y - py;
                float d2 = dx * dx + dy * dy;
                if (!b.dead && d2 < 14 * 14) {
                    if (b.white == selfWhite) {
                        b.dead = true; absorb++; score += 30;
                        if (selfWhite) { chainW++; multW = std::min(5.0f, multW + 0.05f); } else { chainB++; multB = std::min(5.0f, multB + 0.05f); }
                        // 吸収パーティクル: 自機へ吸い込まれる
                        for (int i = 0; i < 8; i++) {
                            float a = (float)(rand() % 628) / 100.0f;
                            float r = 30 + rand() % 40;
                            parts.push_back({b.x + cosf(a) * r, b.y + sinf(a) * r, (px - b.x) * 3, (py - b.y) * 3, 0.4f, 0.4f, b.white, 2.5f});
                        }
                        if (absorb % 20 == 0) msg = "吸収で倍率上昇！";
                    } else {
                        b.dead = true; life--;
                        chainW = chainB = 0; multW = multB = 1.0f;
                        booms.push_back({px, py, 16, 0.5f});
                        if (!shotMode) { px = PW / 2; py = 600; }
                        msg = "異色弾に被弾！";
                        if (shotMode && life < 0) { life = 3; over = false; } // 撮影用は粘る
                    }
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            for (auto &b : booms) { b.r += 150 * dt; b.life -= dt; }
            booms.erase(std::remove_if(booms.begin(), booms.end(), [](auto &b) { return b.life <= 0; }), booms.end());
            for (auto &p : parts) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - 2.5f * dt); p.vy *= (1 - 2.5f * dt); p.life -= dt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
            if (life < 0 && !shotMode) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        for (auto &s : stars) { s.y += s.v * dt; if (s.y > H) s.y = 0; }

        // ===== 描画 (sceneに描いて1-passシェーダで出力) =====
        BeginTextureMode(scene);
        Color bgTop = selfWhite ? Color{10, 14, 30, 255} : Color{30, 10, 14, 255};
        Color bgBot = selfWhite ? Color{8, 20, 44, 255} : Color{44, 12, 18, 255};
        ClearBackground(bgTop);
        DrawRectangleGradientV(0, 0, PW, H, bgTop, bgBot);
        DrawRectangle(0, 0, PW, H, Color{8, 12, 26, 120});
        // 極性ライン
        DrawRectangle(0, 0, 6, H, selfWhite ? Color{160, 200, 255, 255} : Color{255, 140, 120, 255});
        DrawRectangle(PW - 6, 0, 6, H, selfWhite ? Color{160, 200, 255, 160} : Color{255, 140, 120, 160});
        DrawRectangleLines(0, 0, PW, H, selfWhite ? WHITE : Color{90, 90, 100, 255});
        // 星 + 極性グリッド
        for (auto &s : stars) {
            Color sc = selfWhite ? Color{90, 130, 190, 255} : Color{190, 110, 110, 255};
            DrawRectangle(20, (int)s.y, (int)s.s, (int)(s.s * 3), sc);
        }
        for (int gy = 0; gy < H; gy += 80) {
            Color lc = selfWhite ? Color{40, 60, 110, 90} : Color{110, 50, 55, 90};
            DrawLine(0, gy + (int)(fxTime * 30) % 80, PW, gy + (int)(fxTime * 30) % 80, lc);
        }
        // 自機テクスチャ
        if (!over) {
            Texture2D st = selfWhite ? shipW : shipB;
            float sc = 1.0f + 0.04f * sinf(fxTime * 6);
            DrawTextureEx(st, {px - 32 * sc, py - 32 * sc}, 0, sc, WHITE);
            // 属性リング + エンジン炎
            DrawCircleLines((int)px, (int)py, 26 + 2 * sinf(fxTime * 8), selfWhite ? WHITE : Color{255, 150, 120, 255});
            DrawCircle((int)px, (int)(py + 26), 4 + 2 * sinf(fxTime * 20), selfWhite ? SKYBLUE : ORANGE);
            DrawCircle((int)px, (int)py, 5, selfWhite ? WHITE : BLACK);
            DrawCircleLines((int)px, (int)py, 5, selfWhite ? BLACK : WHITE);
        }
        for (auto &s : shots) {
            Texture2D t = s.white ? shotW : shotB;
            DrawTextureEx(t, {s.x - 16, s.y - 16}, 0, 1.0f, WHITE);
        }
        for (auto &e : enemies) {
            Texture2D t = e.white ? enemyW[e.kind % 3] : enemyB[e.kind % 3];
            float pulse = 1.0f + 0.06f * sinf(e.t * 5);
            DrawTextureEx(t, {e.x - 32 * pulse, e.y - 32 * pulse}, 0, pulse, WHITE);
            // HPバー
            DrawRectangle((int)(e.x - 16), (int)(e.y - 28), 32, 4, Color{0, 0, 0, 150});
            DrawRectangle((int)(e.x - 16), (int)(e.y - 28), (int)(32 * std::clamp(e.hp / 6.0f, 0.0f, 1.0f)), 4, e.white ? WHITE : GRAY);
        }
        for (auto &b : ebs) {
            Texture2D t = b.white ? ebulW : ebulB;
            float bs = b.r / 12.0f;
            DrawTextureEx(t, {b.x - 16 * bs, b.y - 16 * bs}, 0, bs, WHITE);
            // 自機と同色なら吸収圏ヒント
            if (b.white == selfWhite) DrawCircleLines((int)b.x, (int)b.y, (int)(b.r + 3 + sinf(fxTime * 10) * 2), Color{150, 255, 180, 160});
        }
        for (auto &p : parts) {
            float a = std::clamp(p.life / p.max, 0.0f, 1.0f);
            Color c = p.white ? Color{255, 255, 255, (unsigned char)(255 * a)} : Color{40, 40, 50, (unsigned char)(255 * a)};
            DrawCircle((int)p.x, (int)p.y, p.sz * (0.5f + a), c);
            DrawCircleLines((int)p.x, (int)p.y, p.sz * (0.5f + a) + 1, Color{150, 200, 255, (unsigned char)(180 * a)});
        }
        for (auto &b : booms) DrawCircleLines((int)b.x, (int)b.y, b.r, ORANGE);

        DrawRectangle(PW, 0, W - PW, H, Color{10, 14, 28, 255});
        DrawRectangle(PW, 0, 4, H, selfWhite ? WHITE : GRAY);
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
        jp::Text(font, fxOn ? "FX:ON (F1切替)" : "FX:OFF (F1切替)", PW + 20, 600, 16, GREEN);

        if (!started) {
            DrawRectangle(0, 0, W, H, Color{0, 0, 0, 160});
            // タイトル帯 (暗帯 + 白黒アクセント線)
            DrawRectangle(W / 2 - 360, 205, 720, 130, Color{6, 8, 16, 220});
            DrawRectangle(W / 2 - 360, 205, 360, 4, WHITE);
            DrawRectangle(W / 2, 205, 360, 4, Color{120, 120, 130, 255});
            DrawRectangleLines(W / 2 - 360, 205, 720, 130, Color{120, 120, 130, 255});
            jp::TextC(font, "白黒切替シューティング", W / 2, 232, 44, WHITE);
            jp::TextC(font, "斑鳩式。同色を吸収して倍率を上げろ", W / 2, 320, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 370, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, Color{0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, Color{0, 0, 0, 170}); jp::TextC(font, "全3面制覇！", W / 2, 300, 56, GOLD); jp::TextC(font, TextFormat("スコア %d 吸収 %d", score, absorb), W / 2, 370, 26, WHITE); jp::TextC(font, "決定で再挑戦", W / 2, 420, 22, LIGHTGRAY); }
        // shotModeではクリア/死亡で止めず撮影継続
        if (over && overT > 0.6f && !shotMode) { DrawRectangle(0, 0, W, H, Color{0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndTextureMode();

        // 出力
        BeginDrawing();
        ClearBackground(BLACK);
        float pol = selfWhite ? 0.0f : 1.0f;
        int on = fxOn ? 1 : 0;
        SetShaderValue(fx, locTime, &fxTime, SHADER_UNIFORM_FLOAT);
        SetShaderValue(fx, locPol, &pol, SHADER_UNIFORM_FLOAT);
        SetShaderValue(fx, locOn, &on, SHADER_UNIFORM_INT);
        if (fxOn) BeginShaderMode(fx);
        DrawTextureRec(scene.texture, {0, 0, (float)W, (float)-H}, {0, 0}, WHITE);
        if (fxOn) EndShaderMode();
        EndDrawing();

        if (shotMode) {
            if (frame == 8 && !titleSaved) {
                Image img = LoadImageFromScreen();
                ExportImage(img, "shots/g2_title.png");
                UnloadImage(img);
                titleSaved = true;
            }
            if (frame >= 600 && !playSaved) {
                Image img = LoadImageFromScreen();
                ExportImage(img, "shots/g2_play.png");
                UnloadImage(img);
                playSaved = true;
                break;
            }
        }
    }

    UnloadShader(fx);
    UnloadRenderTexture(scene);
    UnloadTexture(shipW); UnloadTexture(shipB);
    for (int k = 0; k < 3; k++) { UnloadTexture(enemyW[k]); UnloadTexture(enemyB[k]); }
    UnloadTexture(shotW); UnloadTexture(shotB);
    UnloadTexture(ebulW); UnloadTexture(ebulB);
    UnloadFont(font);
    CloseWindow();
    return 0;
}
