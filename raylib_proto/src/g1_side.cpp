// ゲーム1: 横スクロールSTG (グラディウス風) - visual upgrade版
// コード生成テクスチャ + 視差背景 + 1パスシェーダ + --shot スクショ
// 日本語は jp::, 入力は pad:: を必ず使う
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

static const int W = 1280, H = 720;
struct Shot { float x, y, vx; bool dead = false; bool missile = false; };
struct Enemy { float x, y, vx, hp; int kind; float t = 0; bool dead = false; };
struct Cap { float x, y; bool dead = false; };
struct Star { float x, y, s; int layer; };
struct Boom { float x, y, r, life, maxLife; };
struct Spark { float x, y, vx, vy, life, maxLife; Color c; };

// コード生成テクスチャ: Image に描いて LoadTextureFromImage
static Texture2D MakePlayerTex() {
    Image im = GenImageColor(56, 30, BLANK);
    ImageDrawRectangle(&im, 6, 11, 34, 8, WHITE);
    ImageDrawRectangle(&im, 30, 6, 12, 18, {200, 220, 255, 255});
    ImageDrawRectangle(&im, 40, 12, 12, 6, {255, 80, 60, 255}); // 機首
    ImageDrawRectangle(&im, 30, 9, 8, 4, {80, 160, 255, 255});  // キャノピー
    ImageDrawRectangle(&im, 2, 4, 6, 6, {120, 140, 160, 255});
    ImageDrawRectangle(&im, 2, 20, 6, 6, {120, 140, 160, 255});
    ImageDrawRectangle(&im, 8, 12, 6, 6, {60, 90, 140, 255});
    ImageDrawRectangle(&im, 0, 13, 4, 4, ORANGE); // 排気
    ImageDrawRectangle(&im, 18, 3, 10, 3, {90, 120, 170, 255}); // 翼
    ImageDrawRectangle(&im, 18, 24, 10, 3, {90, 120, 170, 255});
    ImageDrawRectangle(&im, 12, 13, 20, 2, {180, 200, 230, 255}); // ハイライト
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeOptionTex() {
    Image im = GenImageColor(44, 22, BLANK);
    ImageDrawRectangle(&im, 6, 8, 26, 6, {200, 170, 255, 255});
    ImageDrawRectangle(&im, 30, 9, 10, 4, {255, 120, 220, 255});
    ImageDrawRectangle(&im, 24, 6, 6, 10, {140, 90, 220, 255});
    ImageDrawRectangle(&im, 2, 9, 4, 4, {255, 200, 80, 255});
    ImageDrawRectangle(&im, 10, 9, 14, 2, WHITE);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeEnemyTex(int kind) {
    Image im = GenImageColor(44, 30, BLANK);
    if (kind == 0) { // ダート: 赤い矢型
        ImageDrawRectangle(&im, 8, 9, 24, 12, {200, 40, 40, 255});
        ImageDrawRectangle(&im, 0, 12, 10, 6, {255, 90, 80, 255});
        ImageDrawRectangle(&im, 30, 4, 8, 6, {120, 20, 20, 255});
        ImageDrawRectangle(&im, 30, 20, 8, 6, {120, 20, 20, 255});
        ImageDrawRectangle(&im, 14, 12, 8, 6, {255, 220, 180, 255});
        ImageDrawRectangle(&im, 32, 13, 6, 4, DARKGRAY);
    } else if (kind == 1) { // 重装甲: オレンジ四角
        ImageDrawRectangle(&im, 4, 4, 32, 22, {220, 130, 30, 255});
        ImageDrawRectangle(&im, 4, 4, 32, 4, {255, 200, 120, 255});
        ImageDrawRectangle(&im, 8, 10, 16, 10, {150, 70, 20, 255});
        ImageDrawRectangle(&im, 26, 11, 12, 8, {60, 60, 70, 255});
        ImageDrawRectangle(&im, 12, 12, 6, 6, {255, 240, 200, 255});
        ImageDrawRectangle(&im, 4, 12, 4, 6, RED);
    } else { // ウィーバー: 紫
        ImageDrawRectangle(&im, 10, 8, 24, 14, {150, 70, 220, 255});
        ImageDrawRectangle(&im, 2, 2, 10, 6, {100, 50, 170, 255});
        ImageDrawRectangle(&im, 2, 22, 10, 6, {100, 50, 170, 255});
        ImageDrawRectangle(&im, 32, 12, 8, 6, {255, 150, 255, 255});
        ImageDrawRectangle(&im, 16, 11, 8, 8, {230, 200, 255, 255});
        ImageDrawRectangle(&im, 18, 13, 4, 4, {80, 20, 120, 255});
    }
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeGlowTex(Color core, Color halo) {
    Image im = GenImageColor(24, 12, BLANK);
    ImageDrawRectangle(&im, 0, 3, 24, 6, halo);
    ImageDrawRectangle(&im, 2, 1, 20, 10, halo);
    ImageDrawRectangle(&im, 4, 4, 16, 4, core);
    ImageDrawCircle(&im, 18, 6, 5, core);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeLaserTex() {
    Image im = GenImageColor(36, 10, BLANK);
    ImageDrawRectangle(&im, 0, 2, 36, 6, {80, 200, 255, 200});
    ImageDrawRectangle(&im, 0, 4, 36, 2, {220, 250, 255, 255});
    ImageDrawCircle(&im, 33, 5, 4, WHITE);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeMissileTex() {
    Image im = GenImageColor(18, 10, BLANK);
    ImageDrawRectangle(&im, 0, 2, 14, 6, {230, 230, 240, 255});
    ImageDrawRectangle(&im, 12, 3, 6, 4, ORANGE);
    ImageDrawRectangle(&im, 4, 0, 5, 3, {150, 160, 180, 255});
    ImageDrawRectangle(&im, 14, 4, 4, 2, YELLOW);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeCapTex() {
    Image im = GenImageColor(28, 28, BLANK);
    ImageDrawCircle(&im, 14, 14, 12, {255, 200, 40, 255});
    ImageDrawCircle(&im, 14, 14, 9, {255, 150, 30, 255});
    ImageDrawCircle(&im, 14, 14, 7, {255, 210, 90, 255});
    ImageDrawRectangle(&im, 11, 8, 6, 12, {180, 60, 20, 255});
    ImageDrawRectangle(&im, 12, 10, 4, 8, WHITE);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeDotTex() {
    Image im = GenImageColor(12, 12, BLANK);
    ImageDrawCircle(&im, 6, 6, 5, WHITE);
    ImageDrawCircle(&im, 6, 6, 3, WHITE);
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    return t;
}
static Texture2D MakeGroundTex() {
    Image im = GenImageColor(80, 26, BLANK);
    ImageDrawRectangle(&im, 0, 0, 80, 26, {26, 40, 64, 255});
    ImageDrawRectangle(&im, 0, 0, 80, 4, {50, 80, 120, 255});
    for (int x = 0; x < 80; x += 10) ImageDrawRectangle(&im, x, 0, 2, 4, {90, 160, 220, 255});
    ImageDrawRectangle(&im, 0, 22, 80, 4, {16, 24, 44, 255});
    Texture2D t = LoadTextureFromImage(im);
    UnloadImage(im);
    SetTextureWrap(t, TEXTURE_WRAP_REPEAT);
    return t;
}

static const char *kFS =
    "#version 330\n"
    "in vec2 fragTexCoord;\n"
    "out vec4 finalColor;\n"
    "uniform sampler2D texture0;\n"
    "uniform float uTime;\n"
    "void main(){\n"
    " vec2 uv = fragTexCoord;\n"
    " float ab = 0.0008;\n"
    " float r = texture(texture0, uv + vec2(ab, 0.0)).r;\n"
    " float g = texture(texture0, uv).g;\n"
    " float b = texture(texture0, uv - vec2(ab, 0.0)).b;\n"
    " vec4 c = vec4(r, g, b, 1.0);\n"
    " float d = distance(uv, vec2(0.5, 0.5));\n"
    " float vig = smoothstep(0.85, 0.3, d);\n"
    " c.rgb *= mix(0.82, 1.0, vig);\n"
    " float scan = 0.95 + 0.05 * sin(gl_FragCoord.y * 2.0 * 3.14159 / 3.0 + uTime * 6.0);\n"
    " c.rgb *= scan;\n"
    " c.rgb += vec3(0.015, 0.02, 0.03) * (1.0 - vig);\n"
    " finalColor = c;\n"
    "}\n";

int main(int argc, char **argv) {
    bool shotMode = false;
    for (int i = 1; i < argc; i++) if (strcmp(argv[i], "--shot") == 0) shotMode = true;

    InitWindow(W, H, "game_side: 横スクロールSTG");
    SetTargetFPS(60);
    Font font = jp::Load(30);

    Texture2D texPlayer = MakePlayerTex();
    Texture2D texOption = MakeOptionTex();
    Texture2D texEnemy[3] = {MakeEnemyTex(0), MakeEnemyTex(1), MakeEnemyTex(2)};
    Texture2D texShot = MakeGlowTex(YELLOW, {255, 180, 60, 220});
    Texture2D texShot2 = MakeGlowTex(WHITE, {120, 220, 255, 220});
    Texture2D texLaser = MakeLaserTex();
    Texture2D texMissile = MakeMissileTex();
    Texture2D texCap = MakeCapTex();
    Texture2D texDot = MakeDotTex();
    Texture2D texGround = MakeGroundTex();

    RenderTexture2D target = LoadRenderTexture(W, H);
    Shader shader = {0};
    int locTime = -1;
    bool useShader = true;
    shader = LoadShaderFromMemory(0, kFS);
    if (shader.id != 0) locTime = GetShaderLocation(shader, "uTime");
    else useShader = false;

    float px = 200, py = 360;
    float speed = 300;
    int life = 3, score = 0, stage = 1;
    float scroll = 0, spawnT = 0, shotT = 0, overT = 0, timeAcc = 0;
    bool started = false, over = false, clear = false, paused = false;
    int power = 0, stock = 0;
    bool hasMissile = false, hasDouble = false, hasLaser = false, hasOption = false, hasBarrier = false;
    int barrierHp = 0;
    float optX = 0, optY = 0, flameT = 0;
    std::vector<Shot> shots;
    std::vector<Enemy> enemies;
    std::vector<Cap> caps;
    std::vector<Star> stars;
    std::vector<Boom> booms;
    std::vector<Spark> sparks;
    std::vector<std::pair<float, float>> trail;
    srand(12345);
    for (int i = 0; i < 160; i++) {
        int layer = i % 3;
        stars.push_back({(float)(rand() % W), (float)(rand() % H), (float)(1 + layer), layer});
    }

    const char *gauge[7] = {"SPEED", "MISSILE", "DOUBLE", "LASER", "OPTION", "BARRIER", "復活"};
    std::string msg = "Z/パッドA:開始・射撃 C/Y:パワーアップ";
    auto resetRun = [&]() {
        px = 200; py = 360; life = 3; score = 0; stage = 1; scroll = 0;
        shots.clear(); enemies.clear(); caps.clear(); booms.clear(); sparks.clear(); trail.clear();
        power = 0; stock = 0;
        hasMissile = hasDouble = hasLaser = hasOption = hasBarrier = false;
        barrierHp = 0; over = clear = false; overT = 0; started = true; paused = false;
    };

    std::filesystem::create_directories("shots");
    int frame = 0;
    bool shotTitleDone = false, shotPlayDone = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        timeAcc += dt;
        frame++;

        if (IsKeyPressed(KEY_F1) && shader.id != 0) useShader = !useShader;

        bool autoStart = false, autoShoot = false, autoPower = false;
        float autoMx = 0, autoMy = 0;
        if (shotMode) {
            // 60Fまではタイトル放置、70Fで開始、以後自動操縦
            if (frame == 70) started = true;
            if (started) {
                autoStart = true;
                autoShoot = (frame % 6 < 4);
                autoMx = cosf(frame * 0.03f) * 0.8f;
                autoMy = sinf(frame * 0.045f) * 0.9f;
                if (frame % 150 == 0) autoPower = true;
                // 確実にプレイ画面が賑やかになるよう序盤ブースト
                if (frame == 100) { stock = 2; power = 1; }
                if (frame == 200) { stock = 3; power = 3; }
            }
        }

        if (!started) {
            if (pad::Decide()) started = true;
        } else if (!over && !clear) {
            if (!shotMode && pad::Pause()) paused = !paused;
        }
        if ((over || clear) && !shotMode && pad::Decide()) resetRun();

        if (started && !over && !clear && !paused) {
            pad::Move m = pad::Get();
            float mx = m.x, my = m.y;
            if (shotMode) { mx = autoMx; my = autoMy; }
            px += mx * speed * dt;
            py += my * speed * dt;
            px = std::clamp(px, 60.0f, (float)W - 60);
            py = std::clamp(py, 70.0f, (float)H - 50);
            flameT += dt;
            trail.push_back({px, py});
            if (trail.size() > 40) trail.erase(trail.begin());
            if (hasOption && !trail.empty()) {
                auto p = trail.size() > 20 ? trail[trail.size() - 20] : trail[0];
                optX += ((p.first - 46) - optX) * std::min(1.0f, dt * 10);
                optY += (p.second - optY) * std::min(1.0f, dt * 10);
            } else { optX = px - 46; optY = py; }

            shotT -= dt;
            bool wantShot = pad::DecideDown() || autoShoot;
            if (wantShot && shotT <= 0 && (int)shots.size() < 280) {
                shotT = hasLaser ? 0.22f : 0.13f;
                shots.push_back({px + 28, py - 2, 720});
                if (hasDouble) shots.push_back({px + 8, py - 16, 660});
                if (hasMissile) shots.push_back({px - 4, py + 18, 320, false, true});
                if (hasOption) shots.push_back({optX + 24, optY - 2, 720});
            }
            bool wantPower = pad::Special() || autoPower;
            if (wantPower && stock > 0) {
                int pick = power % 7;
                if (pick == 0) speed = std::min(520.0f, speed + 60);
                if (pick == 1) hasMissile = true;
                if (pick == 2) hasDouble = true;
                if (pick == 3) hasLaser = true;
                if (pick == 4) hasOption = true;
                if (pick == 5) { hasBarrier = true; barrierHp = 3; }
                if (pick == 6 && life < 5) life++;
                stock--; power = 0;
                msg = "パワーアップ！ カプセルをあつめよう";
            }

            scroll += dt * 120;
            spawnT -= dt;
            if (spawnT <= 0) {
                spawnT = std::max(0.35f, 0.9f - stage * 0.08f);
                int k = rand() % 3;
                float ey = 90 + rand() % (H - 190);
                if (k == 0) enemies.push_back({(float)W + 40, ey, -170 - stage * 20, 1, 0});
                else if (k == 1) enemies.push_back({(float)W + 40, ey, -115 - stage * 10, 3, 1});
                else enemies.push_back({(float)W + 40, 120, -150, 2, 2, (float)(rand() % 100 / 100.0f)});
                if (rand() % 4 == 0) caps.push_back({(float)W + 40, (float)(90 + rand() % (H - 190))});
            }
            for (auto &s : shots) {
                s.x += s.vx * dt;
                if (s.missile) s.y += 260 * dt;
                if (s.x > W + 40 || s.y > H + 40) s.dead = true;
            }
            for (auto &e : enemies) {
                e.t += dt;
                e.x += e.vx * dt;
                if (e.kind == 2) e.y = 300 + sinf(e.t * 2.2f) * 170;
                if (e.kind == 0) e.y += sinf(e.t * 3.0f) * 30 * dt;
                if (e.x < -60) e.dead = true;
                for (auto &s : shots) {
                    if (s.dead || e.dead) continue;
                    float dx = s.x - e.x, dy = s.y - e.y;
                    if (dx * dx + dy * dy < 30 * 30) {
                        s.dead = true; e.hp -= hasLaser ? 2 : 1;
                        if (e.hp <= 0) {
                            e.dead = true; score += e.kind == 1 ? 150 : 100;
                            booms.push_back({e.x, e.y, 8, 0.45f, 0.45f});
                            for (int i = 0; i < 10 && (int)sparks.size() < 580; i++) {
                                float a = (float)(rand() % 628) / 100.0f;
                                float sp = 80 + rand() % 200;
                                sparks.push_back({e.x, e.y, cosf(a) * sp, sinf(a) * sp, 0.5f, 0.5f, ORANGE});
                            }
                            if (rand() % 4 == 0) caps.push_back({e.x, e.y});
                        }
                        break;
                    }
                }
                float dx = e.x - px, dy = e.y - py;
                if (!e.dead && dx * dx + dy * dy < 32 * 32) {
                    e.dead = true;
                    if (hasBarrier && barrierHp > 0) {
                        barrierHp--;
                        if (barrierHp <= 0) hasBarrier = false;
                        booms.push_back({px, py, 10, 0.4f, 0.4f});
                    } else {
                        life--; px = 200; py = 360;
                        booms.push_back({px, py, 14, 0.55f, 0.55f});
                        for (int i = 0; i < 22 && (int)sparks.size() < 580; i++) {
                            float a = (float)(rand() % 628) / 100.0f;
                            float sp = 100 + rand() % 260;
                            sparks.push_back({px, py, cosf(a) * sp, sinf(a) * sp, 0.6f, 0.6f, SKYBLUE});
                        }
                    }
                }
            }
            for (auto &c : caps) {
                c.x -= 140 * dt;
                c.y += sinf(timeAcc * 4 + c.x * 0.02f) * 20 * dt;
                if (c.x < -30) c.dead = true;
                float dx = c.x - px, dy = c.y - py;
                if (!c.dead && dx * dx + dy * dy < 36 * 36) {
                    c.dead = true; stock++; power++;
                    msg = "カプセルゲット！ C/Yでパワーアップ";
                    for (int i = 0; i < 8 && (int)sparks.size() < 580; i++) {
                        float a = (float)(rand() % 628) / 100.0f;
                        sparks.push_back({c.x, c.y, cosf(a) * 140, sinf(a) * 140, 0.35f, 0.35f, GOLD});
                    }
                }
            }
            // 排気パーティクル
            if ((int)sparks.size() < 580 && frame % 2 == 0) {
                sparks.push_back({px - 26, py + (float)((rand() % 9) - 4), -160 - rand() % 80, (float)((rand() % 40) - 20), 0.3f, 0.3f, {255, 150, 60, 255}});
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &s) { return s.dead; }), enemies.end());
            caps.erase(std::remove_if(caps.begin(), caps.end(), [](auto &s) { return s.dead; }), caps.end());
            for (auto &b : booms) { b.r += 220 * dt; b.life -= dt; }
            booms.erase(std::remove_if(booms.begin(), booms.end(), [](auto &b) { return b.life <= 0; }), booms.end());
            for (auto &p : sparks) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - dt * 2); p.vy *= (1 - dt * 2); p.life -= dt; }
            sparks.erase(std::remove_if(sparks.begin(), sparks.end(), [](auto &p) { return p.life <= 0; }), sparks.end());

            if (score >= stage * 1500) {
                stage++;
                if (stage > 3) clear = true;
                else msg = "ステージクリア！ 次へ";
            }
            if (life <= 0) { over = true; overT = 0; }
        }
        if (over) overT += dt;
        float spd[3] = {24, 60, 130};
        for (auto &s : stars) {
            s.x -= spd[s.layer] * dt * (started ? 1.6f : 0.6f);
            if (s.x < 0) { s.x = W + 4; s.y = (float)(rand() % H); }
        }

        // ===== 描画 (RenderTexture に集めてシェーダ1パス) =====
        BeginTextureMode(target);
        ClearBackground({5, 8, 22, 255});
        // 遠景グラデ + 惑星
        DrawRectangleGradientV(0, 0, W, H, {16, 24, 56, 255}, {6, 10, 26, 255});
        // 星雲 (奥行きと明るさ)
        DrawCircleGradient((int)(180 - scroll * 0.03f), 520, 260, {40, 26, 90, 90}, {0, 0, 0, 0});
        DrawCircleGradient((int)(900 - scroll * 0.02f), 220, 300, {20, 70, 110, 80}, {0, 0, 0, 0});
        DrawCircleGradient((int)(W - 180 + scroll * 0.05f - 200), 130, 90, {40, 60, 120, 255}, {12, 18, 40, 255});
        DrawCircle((int)(W - 180), 130, 62, {30, 44, 88, 255});
        DrawCircle((int)(W - 200), 115, 14, {50, 70, 110, 255});
        // 視差の星
        for (auto &s : stars) {
            Color c = s.layer == 0 ? Color{70, 90, 140, 255} : (s.layer == 1 ? Color{140, 170, 220, 255} : WHITE);
            float tw = 0.7f + 0.3f * sinf(timeAcc * 5 + s.y);
            DrawRectangle((int)s.x, (int)s.y, (int)s.s, (int)s.s, Fade(c, tw));
            if (s.layer == 2) DrawRectangle((int)s.x - 6, (int)s.y, 4, 1, Fade(c, 0.4f));
        }
        // 遠景山シルエット (2層スクロール)
        for (int x = -80; x < W + 80; x += 160) {
            float wx1 = x - fmodf(scroll * 0.25f, 160);
            DrawTriangle({wx1, 560}, {wx1 + 80, 420}, {wx1 + 160, 560}, {16, 26, 52, 255});
            float wx2 = x - fmodf(scroll * 0.5f, 160);
            DrawTriangle({wx2 + 40, 600}, {wx2 + 110, 480}, {wx2 + 180, 600}, {20, 32, 62, 255});
        }
        // 地面 (上下テクスチャ帯)
        for (int x = 0; x < W; x += 80) {
            int off = (int)fmodf(scroll * 1.0f, 80);
            DrawTexture(texGround, x - off, 46 - 26, WHITE);
            DrawTexture(texGround, x - off + 80, 46 - 26, WHITE);
            DrawTexture(texGround, x - off, H - 26, WHITE);
            DrawTexture(texGround, x - off + 80, H - 26, WHITE);
        }
        DrawRectangle(0, 46, W, 3, {70, 140, 200, 255});
        DrawRectangle(0, H - 29, W, 3, {70, 140, 200, 255});

        // 自機
        if (!over) {
            // エンジン炎
            float fl = 10 + 6 * sinf(flameT * 40);
            DrawTriangle({px - 26, py - 5}, {px - 26 - fl, py}, {px - 26, py + 5}, ORANGE);
            DrawTriangle({px - 26, py - 3}, {px - 26 - fl * 0.6f, py}, {px - 26, py + 3}, YELLOW);
            DrawTexture(texPlayer, (int)(px - 28), (int)(py - 15), WHITE);
            if (hasBarrier && barrierHp > 0) {
                DrawCircleLines((int)px, (int)py, 32 + (int)(3 * sinf(timeAcc * 6)), Fade(GREEN, 0.9f));
                DrawCircleLines((int)px, (int)py, 26, Fade(SKYBLUE, 0.6f));
            }
            if (hasOption) DrawTexture(texOption, (int)(optX - 22), (int)(optY - 11), WHITE);
        }
        // 弾
        for (auto &s : shots) {
            if (s.missile) DrawTexture(texMissile, (int)s.x - 9, (int)s.y - 5, WHITE);
            else if (hasLaser) DrawTexture(texLaser, (int)s.x - 4, (int)s.y - 5, WHITE);
            else DrawTexture((fabsf(s.y - py) < 1.0f) ? texShot : texShot2, (int)s.x - 4, (int)s.y - 6, WHITE);
        }
        // 敵 (影+本体+HPバー)
        for (auto &e : enemies) {
            DrawEllipse((int)e.x, (int)e.y + 20, 26, 7, {0, 0, 0, 90});
            DrawTexture(texEnemy[e.kind], (int)(e.x - 22), (int)(e.y - 15), WHITE);
            if (e.hp > 1) {
                DrawRectangle((int)e.x - 16, (int)e.y - 22, 32, 4, {0, 0, 0, 160});
                DrawRectangle((int)e.x - 16, (int)e.y - 22, (int)(32 * e.hp / 3), 4, RED);
            }
            // 敵エンジン光
            DrawCircle((int)e.x + 22, (int)e.y, 3, Fade(ORANGE, 0.7f + 0.3f * sinf(timeAcc * 20 + e.t * 5)));
        }
        // カプセル (点滅リング付き)
        for (auto &c : caps) {
            float p = 0.6f + 0.4f * sinf(timeAcc * 6 + c.x * 0.05f);
            DrawCircleLines((int)c.x, (int)c.y, 16, Fade(GOLD, p));
            DrawTexture(texCap, (int)c.x - 14, (int)c.y - 14, WHITE);
        }
        // 爆発 + 火花
        for (auto &b : booms) {
            float k = 1 - b.life / b.maxLife;
            DrawCircleGradient((int)b.x, (int)b.y, b.r, Fade(YELLOW, 1 - k), Fade(RED, 0.0f));
            DrawCircleLines((int)b.x, (int)b.y, b.r, Fade(ORANGE, 1 - k));
            DrawCircleLines((int)b.x, (int)b.y, b.r * 0.6f, Fade(WHITE, 1 - k));
        }
        for (auto &p : sparks) {
            float a = p.life / p.maxLife;
            DrawTexture(texDot, (int)p.x - 6, (int)p.y - 6, Fade(p.c, a));
        }

        // HUD 日本語
        DrawRectangle(0, 0, W, 46, {8, 14, 28, 230});
        jp::Text(font, TextFormat("スコア %d   ステージ %d/3   残機 %d   入力:%s", score, stage, life, pad::Name()), 12, 10, 22, WHITE);
        for (int i = 0; i < 7; i++) {
            bool sel = (power % 7 == i && stock > 0);
            DrawRectangle(880 + i * 56, 8, 52, 30, sel ? GOLD : DARKGRAY);
            if (sel) DrawRectangleLines(880 + i * 56, 8, 52, 30, WHITE);
            jp::Text(font, gauge[i], 880 + i * 56 + 4, 13, 14, BLACK);
        }
        jp::Text(font, TextFormat("カプセル %d", stock), 880, 40, 14, GRAY);
        jp::Text(font, msg.c_str(), 12, H - 44, 18, LIGHTGRAY);
        jp::Text(font, "移動:左スティック/十字/WASD 射撃:Z/A 強化:C/Y ポーズ:P", 500, H - 44, 16, GRAY);

        if (!started) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 150});
            DrawRectangle(0, 200, W, 200, {8, 16, 36, 200});
            DrawRectangle(0, 200, W, 3, SKYBLUE);
            DrawRectangle(0, 397, W, 3, SKYBLUE);
            jp::TextC(font, "横スクロールSTG", W / 2, 215, 56, WHITE);
            jp::TextC(font, "パワーカプセルをあつめて強化しよう", W / 2, 290, 24, YELLOW);
            jp::TextC(font, "決定ボタンで開始", W / 2, 335, 24, LIGHTGRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, {0, 0, 0, 140}); jp::TextC(font, "ポーズ中", W / 2, 330, 48, WHITE); }
        if (clear) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "全ステージクリア！", W / 2, 300, 56, GOLD); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        if (over && overT > 0.6f) { DrawRectangle(0, 0, W, H, {0, 0, 0, 170}); jp::TextC(font, "撃墜されました", W / 2, 300, 56, RED); jp::TextC(font, "決定で再挑戦", W / 2, 380, 24, WHITE); }
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        if (useShader && shader.id != 0) {
            if (locTime >= 0) SetShaderValue(shader, locTime, &timeAcc, SHADER_UNIFORM_FLOAT);
            BeginShaderMode(shader);
            DrawTextureRec(target.texture, {0, 0, (float)W, (float)-H}, {0, 0}, WHITE);
            EndShaderMode();
        } else {
            DrawTextureRec(target.texture, {0, 0, (float)W, (float)-H}, {0, 0}, WHITE);
        }
        if (shotMode) {
            jp::Text(font, TextFormat("SHOT %d", frame), 10, 50, 16, Fade(WHITE, 0.6f));
        }
        EndDrawing();

        if (shotMode) {
            if (frame == 60 && !shotTitleDone) { Image img = LoadImageFromScreen(); ExportImage(img, "shots/g1_title.png"); ExportImage(img, "raylib_proto/shots/g1_title.png"); UnloadImage(img); shotTitleDone = true; }
            if (frame == 500 && !shotPlayDone) { Image img = LoadImageFromScreen(); ExportImage(img, "shots/g1_play.png"); ExportImage(img, "raylib_proto/shots/g1_play.png"); UnloadImage(img); shotPlayDone = true; }
            if (frame >= 600) break;
        }
    }

    UnloadTexture(texPlayer); UnloadTexture(texOption);
    for (auto &t : texEnemy) UnloadTexture(t);
    UnloadTexture(texShot); UnloadTexture(texShot2); UnloadTexture(texLaser);
    UnloadTexture(texMissile); UnloadTexture(texCap); UnloadTexture(texDot); UnloadTexture(texGround);
    UnloadRenderTexture(target);
    if (shader.id != 0) UnloadShader(shader);
    UnloadFont(font);
    CloseWindow();
    return 0;
}
