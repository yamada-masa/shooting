// ゲーム2: 白黒切替×OVERDRIVE試作 (斑鳩風 + 共通骨格)
// TITLE→AUTO_FLY(自動縦STG・極性自動・吸収演出)→CUTIN_SLOW(ts=0.05,3枚)→ACTION_PLAY(2-3秒極性バースト)→5 phases→3 endings
// 日本語は jp::, 入力は pad::。--shot で shots/g2_*.png 4枚保存。弾<300 粒<600。
#include "raylib.h"
#include "jp.hpp"
#include "pad.hpp"
#include "screen.hpp"
#include "assets.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

static const int W = 1280, H = 720;
static const int PW = 640;

enum class State { TITLE, AUTO_FLY, CUTIN_SLOW, ACTION_PLAY, ENDING };

struct Shot { float x, y, vy; bool white; bool dead = false; };
struct EB { float x, y, vx, vy, r; bool white; bool grazed = false; bool dead = false; };
struct Enemy { float x, y, vy, hp, maxHp, t; int kind; bool white; bool dead = false; };
struct Part { float x, y, vx, vy, life, max; bool white; float sz; };
struct Boom { float x, y, r, life, max; };

static const char *CardName(int id) {
    switch (id) {
        case 1: return "緊急バレルロール";
        case 2: return "グレイズ・ダイブ";
        case 3: return "リフレクト・シールド";
        case 4: return "デブリ・ブラスト";
        case 5: return "アフターバーナー突撃";
        case 6: return "チャフ&フレア";
        case 7: return "エネルギー・サイフォン";
        case 8: return "ファントム・ステップ";
        case 9: return "リミッター解除";
        case 10: return "パイルバンカー";
        case 11: return "タクティカル・スキャン";
        case 12: return "オーバードライブ砲";
        default: return "不明";
    }
}
static const char *CardDesc(int id) {
    switch (id) {
        case 1: return "回避 回転で抜ける";
        case 2: return "特殊 CHARGE+1";
        case 3: return "防御 SYNC付与";
        case 4: return "環境 STEALTH付与";
        case 5: return "攻撃 過熱+損傷";
        case 6: return "回避 敵密度低下";
        case 7: return "吸収 CHARGE+1";
        case 8: return "特殊 隠密時大打撃";
        case 9: return "強化 威力2倍+損傷";
        case 10: return "近接 過熱時超威力";
        case 11: return "補助 次回4枚";
        case 12: return "必殺 極太ビーム";
        default: return "";
    }
}
static const char *CardTag(int id) {
    switch (id) {
        case 2: return "CHARGE";
        case 3: return "SYNC";
        case 4: return "STEALTH";
        case 5: return "OVERHEAT";
        case 7: return "CHARGE";
        case 9: return "DAMAGED";
        case 10: return "OVERHEAT";
        default: return "";
    }
}
static const char *PhaseName(int ph) {
    switch (ph) {
        case 1: return "前衛艦隊突破";
        case 2: return "隕石デブリ地帯";
        case 3: return "ライバル機戦";
        case 4: return "要塞防衛網突破";
        case 5: return "コア殲滅戦";
        default: return "";
    }
}
static const char *PhaseCrisis(int ph) {
    switch (ph) {
        case 1: return "危機:弾幕カーテン";
        case 2: return "危機:障害物とレーザー";
        case 3: return "危機:高速斬撃とミサイル";
        case 4: return "危機:画面を埋める弾幕";
        case 5: return "危機:最終攻撃";
        default: return "";
    }
}
static const char *OpLine(int ph) {
    switch (ph) {
        case 1: return "オペ「前衛艦隊突破、いけるよ」";
        case 2: return "オペ「デブリ濃いよ、極性合わせろ」";
        case 3: return "オペ「ライバル機だ、吸収で溜めろ」";
        case 4: return "オペ「防衛網突破、残り少し」";
        case 5: return "オペ「コアだ、解放いくよ」";
        default: return "";
    }
}
static const char *RivalLine(int ph) {
    switch (ph) {
        case 1: return "敵「白か黒か、見極めろ」";
        case 2: return "敵「岩に隠れても無駄だ」";
        case 3: return "ライバル「いい腕だ。でも止まらないよ」";
        case 4: return "敵「防衛網は破らせない」";
        case 5: return "ライバル「決着だ、極性全開で来い」";
        default: return "";
    }
}

static bool HasTag(std::string t0, std::string t1, const char *t) {
    return t0 == t || t1 == t;
}
static void AddTag(std::string &t0, std::string &t1, const std::string &t) {
    if (t.empty()) return;
    if (t0 == t || t1 == t) return;
    if (t0.empty()) { t0 = t; return; }
    if (t1.empty()) { t1 = t; return; }
    t0 = t1; t1 = t; // 古い方から上書き
}
static float CardDur(int id) { return 2.0f + (float)(id % 3) * 0.5f; } // 2.0/2.5/3.0

int main(int argc, char **argv) {
    // g1形式の全argv走査（hog監査推奨）: --shot / --seed S。既定seedなし時は時刻で初期化。
    bool shotMode = false;
    unsigned int seedVal = 0;
    bool hasSeed = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--shot") == 0) shotMode = true;
        if (strcmp(argv[i], "--seed") == 0 && i + 1 < argc) { seedVal = (unsigned int)strtoul(argv[++i], nullptr, 10); hasSeed = true; }
    }
    srand(hasSeed ? seedVal : (unsigned int)time(nullptr));
    ScreenInit("game_command: 白黒切替×OVERDRIVE");
    SetTargetFPS(60);
    Font font = jp::Load(96);
    LoadAssets();
    if (!DirectoryExists("shots")) MakeDirectory("shots");

    State st = State::TITLE;
    int phase = 1;
    std::vector<int> hand;
    int sel = 0;
    std::string tag0, tag1;
    int charge = 0;
    bool densityDown = false;
    bool scanNext4 = false;
    bool powerBoost = false;
    int actionId = 1;
    float actionT = 0, actionDur = 2.5f;
    float timeScale = 1.0f;
    bool paused = false;
    bool fxOn = true;

    // 自機・極性
    float px = PW / 2.0f, py = 520.0f;
    bool selfWhite = true;
    float autoPolT = 0;
    float globalT = 0;
    float flyT = 0;
    float flyDur = 10.0f;
    float shotT = 0, spawnT = 0;
    float radioT = 0;
    int absorb = 0, graze = 0, dodge = 0, score = 0;
    int ending = 1; // 1:A 2:B 3:C
    float endT = 0;
    float beamW = 0;

    std::vector<Shot> shots;
    std::vector<EB> ebs;
    std::vector<Enemy> enemies;
    std::vector<Part> parts;
    std::vector<Boom> booms;
    std::vector<float> stars;
    for (int i = 0; i < 90; i++) stars.push_back((float)(rand() % H));

    auto BuildHand = [&]() {
        hand.clear(); sel = 0;
        int n = scanNext4 ? 4 : 3;
        scanNext4 = false;
        std::vector<int> pool;
        for (int i = 1; i <= 11; i++) {
            if (HasTag(tag0, tag1, "DAMAGED") && (i == 1 || i == 6)) continue; // 封印候補
            pool.push_back(i);
        }
        if (pool.size() < (size_t)n) { pool.clear(); for (int i = 1; i <= 11; i++) pool.push_back(i); }
        // シャッフル
        for (size_t i = 0; i < pool.size(); i++) {
            size_t j = (size_t)(rand() % (int)pool.size());
            std::swap(pool[i], pool[j]);
        }
        for (int i = 0; i < n && i < (int)pool.size(); i++) hand.push_back(pool[i]);
        // STEALTH保持時は8を優先混ぜ
        if (HasTag(tag0, tag1, "STEALTH")) {
            bool has8 = false;
            for (int c : hand) if (c == 8) has8 = true;
            if (!has8 && !hand.empty()) hand[hand.size() - 1] = 8;
        }
        // CHARGE3で最終面は12を確定1枚
        if (charge >= 3 && phase == 5 && !hand.empty()) {
            bool has12 = false;
            for (int c : hand) if (c == 12) has12 = true;
            if (!has12) hand[0] = 12;
        }
    };

    auto ClearField = [&]() {
        // 危機突破:敵弾を吸収粒子に変換
        for (auto &b : ebs) {
            if ((int)parts.size() < 590) {
                for (int i = 0; i < 2; i++) {
                    float a = (float)(rand() % 628) / 100.0f;
                    parts.push_back({b.x, b.y, cosf(a) * 120, sinf(a) * 120, 0.5f, 0.5f, b.white, 3.0f});
                }
            }
            b.dead = true;
        }
    };

    auto StartAction = [&](int id) {
        actionId = id; actionT = 0; actionDur = CardDur(id);
        ClearField();
        beamW = 0;
        if (id == 12 && hasSeBomb) PlaySound(seBomb);
        else if (hasSeDecide) PlaySound(seDecide);
        if (fxOn) booms.push_back({px, py - 80, 10, 0.5f, 0.5f});
    };

    auto FinishAction = [&]() {
        int id = actionId;
        if (id == 2 || id == 7) {
            charge++;
            if (id == 2) { absorb += 5; }
        } else if (id == 12) {
            if (charge >= 3) charge -= 3;
            score += 3000;
        } else if (id == 6) {
            densityDown = true;
        } else if (id == 11) {
            scanNext4 = true;
        } else if (id == 9) {
            powerBoost = true;
            AddTag(tag0, tag1, "DAMAGED");
        } else if (id == 5) {
            AddTag(tag0, tag1, "OVERHEAT");
            AddTag(tag0, tag1, "DAMAGED");
        } else {
            std::string tg = CardTag(id);
            if (id == 8 && HasTag(tag0, tag1, "STEALTH")) score += 1500;
            AddTag(tag0, tag1, tg);
        }
        if (id == 5 || id == 10) score += 1200; else score += 600;
        // 撮影時は1回目の突破後に最終面へワープして4枚を短時間で集める
        if (shotMode && phase < 5) phase = 5;
        else phase++;
        if (phase > 5) {
            if (HasTag(tag0, tag1, "SYNC") || charge >= 2) ending = 1;
            else if (HasTag(tag0, tag1, "STEALTH")) ending = 3;
            else ending = 2;
            st = State::ENDING; endT = 0;
        } else {
            st = State::AUTO_FLY; flyT = 0; radioT = 0;
            flyDur = shotMode ? 3.0f : 10.0f;
        }
    };

    bool savedTitle = false, savedCutin = false, savedAction = false, savedEnding = false;
    float shotCutinT = 0;
    int frame = 0;

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        frame++;
        if (!paused) globalT += rawDt;
        float dt = paused ? 0 : rawDt * timeScale;

        if (pad::Pause() && st != State::TITLE) paused = !paused;
        if (IsKeyPressed(KEY_F1)) fxOn = !fxOn;

        // ===== 状態遷移 (入力は生dt) =====
        if (!paused) {
            if (st == State::TITLE) {
                timeScale = 1.0f;
                bool go = pad::Decide();
                if (shotMode && frame > 20) go = true;
                if (go) {
                    st = State::AUTO_FLY; phase = 1; flyT = 0; radioT = 0;
                    tag0.clear(); tag1.clear(); charge = 0;
                    densityDown = false; scanNext4 = false; powerBoost = false;
                    absorb = graze = dodge = score = 0;
                    shots.clear(); ebs.clear(); enemies.clear(); parts.clear(); booms.clear();
                    selfWhite = true; autoPolT = 0;
                    flyDur = shotMode ? 3.5f : 10.0f;
                }
            } else if (st == State::AUTO_FLY) {
                timeScale = 1.0f;
                flyT += rawDt;
                if (flyT >= flyDur) {
                    st = State::CUTIN_SLOW; timeScale = 0.05f;
                    if (hasSeShow) PlaySound(seShow);
                    BuildHand(); shotCutinT = 0;
                }
            } else if (st == State::CUTIN_SLOW) {
                timeScale = 0.05f;
                shotCutinT += rawDt;
                pad::Move m = pad::Get();
                if (m.x < -0.5f || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
                    sel = (sel + (int)hand.size() - 1) % (int)hand.size();
                }
                if (m.x > 0.5f || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
                    sel = (sel + 1) % (int)hand.size();
                }
                // 上下でも選べる (4枚対応)
                if (m.y < -0.5f || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                    sel = (sel + (int)hand.size() - 1) % (int)hand.size();
                }
                if (m.y > 0.5f || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                    sel = (sel + 1) % (int)hand.size();
                }
                // マウス選択
                for (size_t i = 0; i < hand.size(); i++) {
                    float cw = 300, chh = 110;
                    float cx = W / 2.0f + ((int)i - ((int)hand.size() - 1) / 2.0f) * 330.0f;
                    Vector2 mp = ScreenMouse();
                    if (mp.x > cx - cw / 2 && mp.x < cx + cw / 2 && mp.y > 480 - chh / 2 && mp.y < 480 + chh / 2) {
                        sel = (int)i;
                        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) { StartAction(hand[sel]); st = State::ACTION_PLAY; break; }
                    }
                }
                bool decide = pad::Decide();
                if (shotMode && shotCutinT > 1.2f) decide = true;
                if (decide && st == State::CUTIN_SLOW) {
                    // 撮影は必殺があれば優先
                    if (shotMode) {
                        for (size_t i = 0; i < hand.size(); i++) if (hand[i] == 12) sel = (int)i;
                    }
                    StartAction(hand[sel]);
                    st = State::ACTION_PLAY;
                }
            } else if (st == State::ACTION_PLAY) {
                timeScale = 1.0f;
                actionT += rawDt;
                if (actionT >= actionDur) FinishAction();
            } else if (st == State::ENDING) {
                timeScale = 1.0f;
                endT += rawDt;
                if (pad::Decide()) { st = State::TITLE; }
                if (shotMode && endT > 1.5f && savedEnding) break;
            }
        }

        // ===== ワールド更新 (dt=timeScale適用・失敗なし) =====
        if (!paused && (st == State::AUTO_FLY || st == State::CUTIN_SLOW || st == State::ACTION_PLAY)) {
            // 自機は自動 (縦STG)。極性は自動切替
            px = PW / 2.0f + sinf(globalT * 0.9f) * 210.0f;
            py = 520.0f + cosf(globalT * 0.6f) * 90.0f;
            autoPolT += dt;
            float polPeriod = (st == State::ACTION_PLAY) ? 0.7f : 2.2f;
            if (autoPolT > polPeriod) { autoPolT = 0; selfWhite = !selfWhite; }
            if (st == State::ACTION_PLAY) {
                // 演出中は中央へ寄せて極性バースト
                px = PW / 2.0f + sinf(actionT * 6.0f) * 40.0f;
                py = 480.0f + cosf(actionT * 4.0f) * 30.0f;
            }

            // 自弾 (自動連射)
            if (st != State::CUTIN_SLOW) {
                shotT -= dt;
                if (shotT <= 0) {
                    shotT = 0.12f;
                    if ((int)shots.size() < 120) {
                        float pw2 = powerBoost ? 1.5f : 1.0f;
                        (void)pw2;
                        shots.push_back({px - 10, py - 24, -760, selfWhite});
                        shots.push_back({px + 10, py - 24, -760, selfWhite});
                        if (actionId == 12 && st == State::ACTION_PLAY) {
                            shots.push_back({px - 24, py - 24, -900, selfWhite});
                            shots.push_back({px + 24, py - 24, -900, selfWhite});
                        }
                    }
                }
            }
            // 敵スポーン
            if (st == State::AUTO_FLY) {
                spawnT -= dt;
                float iv = densityDown ? 0.85f : (phase >= 4 ? 0.38f : 0.55f);
                if (spawnT <= 0) {
                    spawnT = iv;
                    if ((int)enemies.size() < 22) {
                        bool w = rand() % 2 == 0;
                        int k = rand() % 3;
                        enemies.push_back({(float)(50 + rand() % (PW - 100)), -30,
                            (float)(95 + phase * 22), (float)(4 + phase * 2), 0, 0, k, w});
                        enemies.back().maxHp = enemies.back().hp;
                    }
                }
            }
            // 自弾更新
            for (auto &s : shots) {
                s.y += s.vy * dt;
                if (s.y < -20) s.dead = true;
            }
            // 敵更新
            for (auto &e : enemies) {
                e.t += dt; e.y += e.vy * dt;
                if (e.y > H + 40) e.dead = true;
                // 弾発射 (ACTION中は撃たせない)
                if (st == State::AUTO_FLY && (int)(e.t * 2) != (int)((e.t - dt) * 2) && (int)ebs.size() < 280) {
                    if (e.kind == 0) {
                        float dx = px - e.x, dy = py - e.y;
                        float d = sqrtf(dx * dx + dy * dy) + 1;
                        float sp = 200 + phase * 20;
                        ebs.push_back({e.x, e.y, dx / d * sp, dy / d * sp, 6, e.white});
                    } else if (e.kind == 1) {
                        for (int a = 0; a < 6; a++) {
                            float an = e.t * 1.5f + a * 1.047f;
                            ebs.push_back({e.x, e.y, cosf(an) * 140, sinf(an) * 140 + 70, 6, !e.white});
                        }
                    } else {
                        for (int a = -1; a <= 1; a++) ebs.push_back({e.x, e.y, (float)a * 95, (float)(205 + phase * 10), 7.0f, e.white});
                    }
                }
                // 被弾
                for (auto &s : shots) {
                    if (s.dead || e.dead) continue;
                    float dx = s.x - e.x, dy = s.y - e.y;
                    if (dx * dx + dy * dy < 26 * 26) {
                        s.dead = true;
                        float dmg = (s.white == e.white) ? 2.0f : 0.5f;
                        if (powerBoost) dmg *= 1.5f;
                        if (st == State::ACTION_PLAY) dmg *= 3.0f;
                        if (actionId == 10 && HasTag(tag0, tag1, "OVERHEAT")) dmg *= 3.0f;
                        if (actionId == 8 && HasTag(tag0, tag1, "STEALTH")) dmg *= 3.0f;
                        e.hp -= dmg;
                        if (e.hp <= 0) {
                            e.dead = true;
                            score += (s.white == e.white) ? 200 : 100;
                            if (fxOn) {
                                booms.push_back({e.x, e.y, 8, 0.35f, 0.35f});
                                for (int i = 0; i < 8 && (int)parts.size() < 590; i++) {
                                    float a = (float)(rand() % 628) / 100.0f;
                                    parts.push_back({e.x, e.y, cosf(a) * 140, sinf(a) * 140, 0.5f, 0.5f, e.white, 3.0f});
                                }
                            }
                        }
                        break;
                    }
                }
            }
            // ACTION中は敵が溶ける
            if (st == State::ACTION_PLAY) {
                for (auto &e : enemies) {
                    e.hp -= dt * (actionId == 12 ? 30.0f : 12.0f);
                    if (e.hp <= 0 && !e.dead) {
                        e.dead = true; score += 300;
                        booms.push_back({e.x, e.y, 12, 0.4f, 0.4f});
                    }
                }
                beamW = std::min(beamW + dt * 300.0f, actionId == 12 ? 160.0f : 70.0f);
            }
            // 敵弾更新:同色は吸収・異色は自動回避(失敗なし)。スレスレでグレイズCHARGE
            for (auto &b : ebs) {
                b.x += b.vx * dt; b.y += b.vy * dt;
                if (b.x < -20 || b.x > PW + 20 || b.y < -20 || b.y > H + 20) { b.dead = true; continue; }
                float dx = b.x - px, dy = b.y - py;
                float d2 = dx * dx + dy * dy;
                if (b.dead) continue;
                if (d2 < 16 * 16) {
                    if (b.white == selfWhite) {
                        b.dead = true; absorb++; score += 30;
                        if (absorb % 12 == 0) { charge++; if (hasSeDraft) PlaySound(seDraft); }
                        if (fxOn) for (int i = 0; i < 6 && (int)parts.size() < 595; i++) {
                            float a = (float)(rand() % 628) / 100.0f;
                            parts.push_back({b.x, b.y, (px - b.x) * 3 + cosf(a) * 60, (py - b.y) * 3 + sinf(a) * 60, 0.35f, 0.35f, b.white, 2.5f});
                        }
                    } else if (d2 < 10 * 10) {
                        // 自動回避 (無敵)
                        b.dead = true; dodge++;
                        if ((int)parts.size() < 595) parts.push_back({px, py, 0, -120, 0.3f, 0.3f, !selfWhite, 4.0f});
                    }
                } else if (!b.grazed && d2 < 36 * 36 && b.white != selfWhite) {
                    b.grazed = true; graze++; score += 10;
                    if (graze % 8 == 0) charge++;
                    if ((int)parts.size() < 595) parts.push_back({b.x, b.y, -b.vx * 0.2f, -b.vy * 0.2f, 0.3f, 0.3f, b.white, 2.0f});
                }
            }
            shots.erase(std::remove_if(shots.begin(), shots.end(), [](auto &s) { return s.dead; }), shots.end());
            ebs.erase(std::remove_if(ebs.begin(), ebs.end(), [](auto &b) { return b.dead; }), ebs.end());
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto &e) { return e.dead; }), enemies.end());
            for (auto &b : booms) { b.r += 160 * dt; b.life -= dt; }
            booms.erase(std::remove_if(booms.begin(), booms.end(), [](auto &b) { return b.life <= 0; }), booms.end());
            for (auto &p : parts) { p.x += p.vx * dt; p.y += p.vy * dt; p.vx *= (1 - 2.0f * dt); p.vy *= (1 - 2.0f * dt); p.life -= dt; }
            parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto &p) { return p.life <= 0; }), parts.end());
            if (radioT < 10) radioT += rawDt;
        }
        for (size_t i = 0; i < stars.size(); i++) {
            stars[i] += rawDt * 40.0f;
            if (stars[i] > H) stars[i] = 0;
        }

        if (hasBgm && !paused) UpdateMusicStream(bgm);

        // ===== 描画 =====
        ScreenBeginDraw();
        Color bgTop = selfWhite ? Color{10, 16, 34, 255} : Color{34, 10, 14, 255};
        Color bgBot = selfWhite ? Color{10, 26, 52, 255} : Color{52, 14, 20, 255};
        if (st == State::ACTION_PLAY && actionId == 12) {
            bgTop = Color{30, 34, 60, 255}; bgBot = Color{60, 60, 90, 255};
        }
        ClearBackground(bgTop);
        DrawRectangleGradientV(0, 0, PW, H, bgTop, bgBot);
        // 極性ライン
        Color edge = selfWhite ? Color{170, 210, 255, 255} : Color{255, 150, 130, 255};
        DrawRectangle(0, 0, 6, H, edge);
        DrawRectangle(PW - 6, 0, 6, H, edge);
        DrawRectangleLines(0, 0, PW, H, selfWhite ? WHITE : Color{120, 120, 130, 255});
        for (float sy : stars) {
            Color sc = selfWhite ? Color{100, 140, 200, 255} : Color{200, 120, 120, 255};
            DrawRectangle(24, (int)sy, 3, 9, sc);
        }
        for (int gy = 0; gy < H; gy += 80) {
            Color lc = selfWhite ? Color{50, 70, 120, 90} : Color{120, 55, 60, 90};
            int off = (int)(globalT * 30) % 80;
            DrawLine(0, gy + off, PW, gy + off, lc);
        }
        // 自機 (白黒三角)
        if (st != State::ENDING) {
            Color body = selfWhite ? WHITE : Color{18, 18, 26, 255};
            Color line = selfWhite ? Color{120, 170, 220, 255} : WHITE;
            Vector2 p0 = {px, py - 22}, p1 = {px - 17, py + 16}, p2 = {px + 17, py + 16};
            DrawTriangle(p0, p1, p2, body);
            DrawTriangleLines(p0, p1, p2, line);
            DrawCircle((int)px, (int)py, 5, selfWhite ? Color{140, 210, 255, 255} : Color{255, 150, 80, 255});
            DrawCircleLines((int)px, (int)py, 24 + 2 * sinf(globalT * 8), selfWhite ? WHITE : Color{255, 150, 120, 255});
            // 吸収圏
            DrawCircleLines((int)px, (int)py, 16, Color{150, 255, 180, 120});
            DrawCircle((int)px, (int)(py + 22), (float)(4 + 2 * sinf(globalT * 20)), selfWhite ? SKYBLUE : ORANGE);
            // ACTIONビーム
            if (st == State::ACTION_PLAY) {
                float bw = beamW;
                Color bc = selfWhite ? Color{160, 220, 255, 200} : Color{255, 180, 140, 200};
                if (actionId == 12) { bw = 160; bc = Color{255, 255, 255, 220}; }
                DrawRectangle((int)(px - bw / 2), 0, (int)bw, (int)py, bc);
                DrawRectangle((int)(px - bw / 4), 0, (int)(bw / 2), (int)py, WHITE);
                float rr = actionT * 220.0f;
                DrawCircleLines((int)px, (int)py, (int)rr, Color{255, 255, 255, 150});
                DrawCircleLines((int)px, (int)py, (int)(rr * 0.6f), edge);
            }
        }
        for (auto &s : shots) {
            Color c = s.white ? WHITE : Color{20, 20, 28, 255};
            Color o = s.white ? Color{120, 180, 255, 255} : Color{255, 160, 80, 255};
            DrawRectangle((int)(s.x - 3), (int)(s.y - 10), 6, 20, c);
            DrawRectangleLines((int)(s.x - 3), (int)(s.y - 10), 6, 20, o);
        }
        for (auto &e : enemies) {
            Color body = e.white ? WHITE : Color{16, 16, 24, 255};
            Color line = e.white ? Color{140, 140, 160, 255} : WHITE;
            float pulse = 1.0f + 0.08f * sinf(e.t * 5);
            if (e.kind == 0) {
                DrawCircle((int)e.x, (int)e.y, (float)(20 * pulse), body);
                DrawCircleLines((int)e.x, (int)e.y, (float)(20 * pulse), line);
                DrawCircle((int)e.x, (int)e.y, 7, e.white ? Color{255, 200, 120, 255} : Color{150, 120, 255, 255});
            } else if (e.kind == 1) {
                DrawRectangle((int)(e.x - 20 * pulse), (int)(e.y - 13 * pulse), (int)(40 * pulse), (int)(26 * pulse), body);
                DrawRectangleLines((int)(e.x - 20 * pulse), (int)(e.y - 13 * pulse), (int)(40 * pulse), (int)(26 * pulse), line);
            } else {
                for (int i = 0; i < 6; i++) {
                    float a = i * 1.047f + e.t;
                    DrawCircle((int)(e.x + cosf(a) * 15), (int)(e.y + sinf(a) * 15), 7, body);
                }
                DrawCircle((int)e.x, (int)e.y, 8, e.white ? ORANGE : SKYBLUE);
            }
            DrawRectangle((int)(e.x - 16), (int)(e.y - 28), 32, 4, Color{0, 0, 0, 150});
            float f = std::clamp(e.hp / e.maxHp, 0.0f, 1.0f);
            DrawRectangle((int)(e.x - 16), (int)(e.y - 28), (int)(32 * f), 4, e.white ? WHITE : GRAY);
        }
        for (auto &b : ebs) {
            if (b.white) {
                DrawCircle((int)b.x, (int)b.y, b.r, WHITE);
                DrawCircle((int)b.x, (int)b.y, b.r / 2, Color{150, 180, 210, 255});
            } else {
                DrawCircle((int)b.x, (int)b.y, b.r, Color{8, 8, 12, 255});
                DrawCircleLines((int)b.x, (int)b.y, b.r, WHITE);
                DrawCircle((int)b.x, (int)b.y, 3, Color{255, 120, 80, 255});
            }
            if (b.white == selfWhite) DrawCircleLines((int)b.x, (int)b.y, (int)(b.r + 3), Color{150, 255, 180, 140});
        }
        for (auto &p : parts) {
            if (!fxOn) break;
            float a = std::clamp(p.life / p.max, 0.0f, 1.0f);
            Color c = p.white ? Color{255, 255, 255, (unsigned char)(255 * a)} : Color{50, 50, 60, (unsigned char)(255 * a)};
            DrawCircle((int)p.x, (int)p.y, p.sz * (0.5f + a), c);
        }
        for (auto &b : booms) {
            if (!fxOn) break;
            float a = std::clamp(b.life / b.max, 0.0f, 1.0f);
            DrawCircleLines((int)b.x, (int)b.y, b.r, Color{255, 200, 120, (unsigned char)(255 * a)});
        }

        // 右パネル
        DrawRectangle(PW, 0, W - PW, H, Color{8, 12, 24, 255});
        DrawRectangle(PW, 0, 4, H, edge);
        jp::Text(font, "白黒切替×OVERDRIVE", PW + 20, 16, 32, WHITE);
        jp::Text(font, TextFormat("第%d面/5 %s", phase <= 5 ? phase : 5, PhaseName(phase <= 5 ? phase : 5)), PW + 20, 70, 26, YELLOW);
        jp::Text(font, TextFormat("自機:%s 自動操縦", selfWhite ? "白" : "黒"), PW + 20, 112, 24, selfWhite ? WHITE : GRAY);
        jp::Text(font, TextFormat("スコア %d", score), PW + 20, 152, 24, YELLOW);
        std::string tg = "タグ:";
        tg += tag0.empty() ? " -" : " " + tag0;
        tg += tag1.empty() ? " -" : " " + tag1;
        jp::Text(font, tg.c_str(), PW + 20, 192, 22, SKYBLUE);
        jp::Text(font, TextFormat("CHARGE %d 吸収%d 擦弾%d", charge, absorb, graze), PW + 20, 228, 22, GREEN);
        jp::Text(font, PhaseCrisis(phase <= 5 ? phase : 5), PW + 20, 264, 20, LIGHTGRAY);
        jp::Text(font, TextFormat("入力:%s", pad::Name()), PW + 20, 300, 18, GRAY);
        jp::Text(font, "選択:左右 切替不要(自動)", PW + 20, 330, 18, WHITE);
        jp::Text(font, "決定:Z/Enter 停止:P", PW + 20, 356, 18, WHITE);
        jp::Text(font, fxOn ? "演出:ON (F1切替)" : "演出:OFF (F1切替)", PW + 20, 386, 18, GREEN);
        if (densityDown) jp::Text(font, "敵密度低下中", PW + 20, 416, 20, GREEN);
        if (powerBoost) jp::Text(font, "威力上昇中(自傷バフ)", PW + 20, 442, 20, ORANGE);
        if (st == State::AUTO_FLY && radioT < 2) {
            jp::Text(font, OpLine(phase <= 5 ? phase : 5), 30, H - 90, 20, SKYBLUE);
            jp::Text(font, RivalLine(phase <= 5 ? phase : 5), 30, H - 60, 20, PINK);
        }
        if (st == State::CUTIN_SLOW) {
            jp::Text(font, "危機!カードを選べ(失敗なし)", PW + 20, 570, 20, RED);
        }
        if (st == State::ACTION_PLAY) {
            jp::Text(font, TextFormat("再生中:%s", CardName(actionId)), PW + 20, 560, 20, YELLOW);
            jp::Text(font, TextFormat("残り %.1f秒", actionDur - actionT), PW + 20, 590, 20, YELLOW);
        }

        // CUTIN帯 + 手札 (帯はプレイ域のみ。手札は前面UI)
        if (st == State::CUTIN_SLOW) {
            DrawRectangle(0, 0, W, H, Color{0, 0, 0, 150});
            DrawRectangle(0, 150, PW, 120, Color{6, 8, 16, 235});
            DrawRectangle(0, 150, PW / 2, 5, WHITE);
            DrawRectangle(PW / 2, 150, PW / 2, 5, Color{120, 120, 130, 255});
            jp::TextC(font, "カットイン:極性バーストの好機", PW / 2, 165, 30, WHITE);
            jp::TextC(font, PhaseCrisis(phase <= 5 ? phase : 5), PW / 2, 215, 24, YELLOW);
            for (size_t i = 0; i < hand.size(); i++) {
                float cw = 300, chh = 110;
                float cx = W / 2.0f + ((int)i - ((int)hand.size() - 1) / 2.0f) * 330.0f;
                float cy = 480;
                bool cur = (int)i == sel;
                DrawRectangle((int)(cx - cw / 2), (int)(cy - chh / 2), (int)cw, (int)chh, cur ? Color{40, 60, 110, 245} : Color{16, 20, 34, 240});
                DrawRectangleLines((int)(cx - cw / 2), (int)(cy - chh / 2), (int)cw, (int)chh, cur ? YELLOW : GRAY);
                jp::TextC(font, TextFormat("%d:%s", hand[i], CardName(hand[i])), (int)cx, (int)(cy - 38), 22, WHITE);
                jp::TextC(font, CardDesc(hand[i]), (int)cx, (int)(cy - 8), 18, LIGHTGRAY);
                jp::TextC(font, CardTag(hand[i]), (int)cx, (int)(cy + 20), 18, GREEN);
            }
            jp::TextC(font, "左右で選択 決定で発動", W / 2, 580, 20, LIGHTGRAY);
        }
        // ACTION帯 (プレイ域のみ。右パネルと重ねない)
        if (st == State::ACTION_PLAY) {
            DrawRectangle(0, 60, PW, 70, Color{6, 8, 16, 210});
            jp::TextC(font, TextFormat("発動:%s 無敵2〜3秒", CardName(actionId)), PW / 2, 75, 26, YELLOW);
            float f = 1.0f - (actionDur - actionT) / actionDur;
            DrawRectangle(PW / 2 - 260, 116, 520, 8, Color{40, 40, 60, 255});
            DrawRectangle(PW / 2 - 260, 116, (int)(520 * f), 8, YELLOW);
        }

        if (st == State::TITLE) {
            DrawRectangle(0, 0, W, H, Color{0, 0, 0, 215});
            DrawRectangle(W / 2 - 380, 180, 760, 260, Color{6, 8, 16, 245});
            DrawRectangle(W / 2 - 380, 180, 380, 5, WHITE);
            DrawRectangle(W / 2, 180, 380, 5, Color{120, 120, 130, 255});
            DrawRectangleLines(W / 2 - 380, 180, 760, 260, GRAY);
            jp::TextC(font, "白黒切替×OVERDRIVE", W / 2, 200, 46, WHITE);
            jp::TextC(font, "自動縦STG。同色吸収でCHARGE、必殺を撃て", W / 2, 270, 22, YELLOW);
            if ((frame / 30) % 2 == 0) jp::TextC(font, "決定ボタンで開始", W / 2, 350, 26, LIGHTGRAY);
            jp::TextC(font, "TITLE→自動→選択→再生→5面→結末3分岐", W / 2, 395, 20, GRAY);
        }
        if (paused) { DrawRectangle(0, 0, W, H, Color{0, 0, 0, 140}); jp::TextC(font, "一時停止中", W / 2, 330, 48, WHITE); }
        if (st == State::ENDING) {
            DrawRectangle(0, 0, W, H, Color{0, 0, 0, 225});
            if (ending == 1) {
                jp::TextC(font, "結末A エースの帰還", W / 2, 240, 54, GOLD);
                jp::TextC(font, "同調と蓄電が完全勝利を呼んだ", W / 2, 320, 24, WHITE);
            } else if (ending == 3) {
                jp::TextC(font, "結末C 影の暗殺者", W / 2, 240, 54, SKYBLUE);
                jp::TextC(font, "静かに破壊し、誰にも見られず帰還した", W / 2, 320, 24, WHITE);
            } else {
                jp::TextC(font, "結末B 満身創痍の英雄", W / 2, 240, 54, ORANGE);
                jp::TextC(font, "傷だらけの特攻がコアを砕いた", W / 2, 320, 24, WHITE);
            }
            jp::TextC(font, TextFormat("スコア %d 吸収 %d 擦弾 %d CHARGE %d", score, absorb, graze, charge), W / 2, 380, 22, LIGHTGRAY);
            jp::TextC(font, "決定でタイトルへ", W / 2, 430, 22, GRAY);
        }
        ScreenEndDraw();

        // ===== --shot 保存 =====
        if (shotMode) {
            if (!savedTitle && frame >= 10) {
                ScreenSaveShot("g2_title.png");
                savedTitle = true;
            }
            if (st == State::CUTIN_SLOW && !savedCutin && shotCutinT > 0.7f) {
                ScreenSaveShot("g2_cutin.png");
                savedCutin = true;
            }
            if (st == State::ACTION_PLAY && !savedAction && actionT > 1.0f) {
                ScreenSaveShot("g2_action.png");
                savedAction = true;
            }
            if (st == State::ENDING && !savedEnding && endT > 0.8f) {
                ScreenSaveShot("g2_ending.png");
                savedEnding = true;
            }
            if (savedTitle && savedCutin && savedAction && savedEnding) break;
            if (frame > 3600) break;
        }
    }

    UnloadFont(font);
    UnloadAssets();
    ScreenClose();
    CloseWindow();
    return 0;
}
