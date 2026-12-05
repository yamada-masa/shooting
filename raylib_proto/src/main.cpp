// BREAK THROUGH // OVERDRIVE - Proto A: core loop (AUTO_FLY -> CUTIN_SLOW -> ACTION_PLAY)
// 1280x720, 3D boxes only. No textures/shaders. RTX4060 safe: bullets<400, parts<600.
#include "raylib.h"
#include "raymath.h"
#include "common.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

static const int W = 1280;
static const int H = 720;
static const int MAXB = 380;
static const int MAXP = 600;

struct Bullet { Vector3 pos, vel; float r; Color col; };
struct Part { Vector3 pos, vel; float life, maxLife, size; Color col; };
struct Star { Vector3 p; float sp; };

static std::vector<Bullet> bullets;
static std::vector<Part> parts;
static std::vector<Star> stars;
static std::mt19937 rng(12345);

static overdrive::RunState run;
static int phaseIdx = 0;
static overdrive::State state = overdrive::State::AUTO_FLY;
static float stateT = 0.0f;
static float timeScale = 1.0f;
static float shipRoll = 0.0f;
static float shipSway = 0.0f;
static float actionT = 0.0f;
static std::string actionText = "";
static std::string actionId = "";
static std::string opMsg = "AUTO FLY: watch. Crisis incoming...";
static std::string lastMsg = "";
static float cutinFlash = 0.0f;
static float actionWhite = 0.0f;

static std::vector<overdrive::CardDef> cards;
static std::vector<overdrive::PhaseDef> phases;
static const char *phaseEn[5] = {"P1 FLEET BREAK", "P2 DEBRIS FIELD", "P3 RIVAL DUEL", "P4 FORTRESS WALL", "P5 CORE KILL"};

struct HandCard { int defIdx; bool sealed; bool boosted; std::string syn; };
static std::vector<HandCard> hand;

static int IdxOf(const std::string &id) {
    for (int i = 0; i < (int)cards.size(); i++) if (cards[i].id == id) return i;
    return 0;
}

static void Burst(Vector3 p, int n, float spd, float life, float size, Color c) {
    for (int i = 0; i < n; i++) {
        if ((int)parts.size() >= MAXP) return;
        Part pt;
        pt.pos = p;
        pt.vel = {(float)(rand() % 1000 / 500.0f - 1.0f) * spd,
                  (float)(rand() % 1000 / 500.0f - 1.0f) * spd,
                  (float)(rand() % 1000 / 500.0f - 1.0f) * spd};
        pt.maxLife = life * (0.6f + 0.8f * (rand() % 1000 / 1000.0f));
        pt.life = pt.maxLife;
        pt.size = size;
        pt.col = c;
        parts.push_back(pt);
    }
}

static void DealHand() {
    hand.clear();
    int n = run.scanNext ? 4 : 3;
    run.scanNext = false;
    std::vector<int> pool;
    for (int i = 0; i < (int)cards.size(); i++) {
        const auto &c = cards[i];
        if (c.id == "odcannon" && !(run.charge >= 3 || phaseIdx == 4)) continue;
        if (c.id == "phantom" && !run.has(overdrive::Tag::STEALTH)) {
            if (rand() % 100 < 70) continue;
        }
        pool.push_back(i);
    }
    std::shuffle(pool.begin(), pool.end(), rng);
    if (phaseIdx == 4 && run.charge >= 3) {
        int od = IdxOf("odcannon");
        hand.push_back({od, false, true, "CHARGE3 READY"});
        pool.erase(std::remove(pool.begin(), pool.end(), od), pool.end());
        n--;
    }
    for (int i = 0; i < n && i < (int)pool.size(); i++) hand.push_back({pool[i], false, false, ""});
    bool stealth = run.has(overdrive::Tag::STEALTH);
    bool heat = run.has(overdrive::Tag::OVERHEAT);
    bool dmg = run.has(overdrive::Tag::DAMAGED);
    for (auto &h : hand) {
        std::string id = cards[h.defIdx].id;
        if (id == "barrel" && dmg) { h.sealed = true; h.syn = "SEALED by DAMAGED"; }
        else if (id == "phantom" && stealth) { h.boosted = true; h.syn = "STEALTH CRIT"; }
        else if (id == "pile" && heat) { h.boosted = true; h.syn = "OVERHEAT BLAST"; }
        else if (id == "odcannon") { h.boosted = true; h.syn = "FINISHER"; }
        else if (id == "reflect" && !run.sync) h.syn = "SYNC opens A";
        else if ((id == "graze" || id == "siphon") && run.charge < 3) h.syn = "charges OD";
    }
}

static void ApplyPick(int k) {
    if (k < 0 || k >= (int)hand.size()) return;
    if (hand[k].sealed) { opMsg = "SEALED by DAMAGED. Pick another!"; return; }
    std::string id = cards[hand[k].defIdx].id;
    actionId = id;
    actionText = cards[hand[k].defIdx].action_text;
    if (id == "graze" || id == "siphon") { run.charge = std::min(5, run.charge + 1); lastMsg = "CHARGE+1"; }
    else if (id == "reflect") { run.sync = true; run.addTag(overdrive::Tag::SYNC); lastMsg = "SYNC! A route open"; }
    else if (id == "debris") { run.addTag(overdrive::Tag::STEALTH); lastMsg = "STEALTH! phantom up"; }
    else if (id == "burner") { run.addTag(overdrive::Tag::OVERHEAT); run.addTag(overdrive::Tag::DAMAGED); lastMsg = "OVERHEAT+DAMAGED! brawler"; }
    else if (id == "chaff") { run.densityDown = true; lastMsg = "density DOWN"; }
    else if (id == "scan") { run.scanNext = true; lastMsg = "next 4 cards"; }
    else if (id == "limiter") { run.addTag(overdrive::Tag::DAMAGED); run.limiter = true; lastMsg = "next x2, DAMAGED"; }
    else if (id == "odcannon") { run.charge = 0; lastMsg = "OVERDRIVE!!"; actionWhite = 1.0f; }
    else if (id == "phantom") { lastMsg = run.has(overdrive::Tag::STEALTH) ? "STEALTH crit!" : "fizzle..."; }
    else if (id == "pile") { lastMsg = run.has(overdrive::Tag::OVERHEAT) ? "OVERHEAT blast!" : "poke"; }
    else lastMsg = "stable dodge";
    if (run.limiter && id != "limiter") { lastMsg += " [x2]"; run.limiter = false; }
    opMsg = std::string("ACTION: ") + actionText + " -- " + lastMsg;
    Burst({0, 0, 2}, 90, 6.0f, 0.8f, 0.35f, (id == "pile" || id == "burner") ? ORANGE : SKYBLUE);
    bullets.clear();
    state = overdrive::State::ACTION_PLAY;
    stateT = 0; actionT = 0;
    timeScale = 1.0f;
}

static void EnterCutin() {
    state = overdrive::State::CUTIN_SLOW;
    stateT = 0;
    timeScale = 0.05f;
    cutinFlash = 1.0f;
    actionWhite = 0.0f;
    for (auto &b : bullets) { b.vel = Vector3Scale(b.vel, 0.4f); }
    DealHand();
    opMsg = "WARNING! timeScale=0.05. Pick 1 card! (1-4 / click)";
}

static void NextPhase() {
    phaseIdx++;
    run.densityDown = false;
    stateT = 0;
    if (phaseIdx >= 5) {
        state = overdrive::State::ENDING;
        std::string e = overdrive::EndingFor(run);
        if (e == "A") opMsg = "ENDING A: ACE RETURNS";
        else if (e == "B") opMsg = "ENDING B: BATTERED HERO";
        else if (e == "C") opMsg = "ENDING C: SHADOW KILLER";
        else opMsg = "ENDING A-: SAFE RETURN";
        return;
    }
    state = overdrive::State::AUTO_FLY;
    timeScale = 1.0f;
    opMsg = std::string("AUTO FLY: ") + phaseEn[phaseIdx] + " -- " + phases[(size_t)phaseIdx].op_text;
}

static void SpawnBullets(float dt) {
    float dens = phases[phaseIdx].density * (run.densityDown ? 0.5f : 1.0f);
    int want = (int)(30 * dens);
    if (phaseIdx == 0 && stateT < 3.0f) want = 48;  // P1 opening grab for PV 0-8s
    if ((int)bullets.size() < want && (int)bullets.size() < MAXB) {
        Bullet b;
        b.pos = {(float)(rand() % 2000 / 100.0f - 10.0f), (float)(rand() % 1200 / 100.0f - 2.0f), -22.0f};
        b.vel = {0, -0.4f, (7.0f + phaseIdx * 1.6f) * (run.densityDown ? 0.7f : 1.0f)};
        b.r = 0.22f;
        b.col = (rand() % 100 < 30) ? RED : SKYBLUE;
        bullets.push_back(b);
    }
}

static void DrawShip(Vector3 p, float roll) {
    // boxy fighter, boxes only (no rl calls so MinGW build stays simple)
    DrawCube(p, 1.6f, 0.5f, 2.6f, DARKGRAY);
    DrawCube({p.x, p.y + 0.35f, p.z - 0.2f}, 0.7f, 0.5f, 1.2f, SKYBLUE);
    float w = 1.0f + sinf(roll) * 0.25f;
    DrawCube({p.x - 1.1f, p.y, p.z + 0.3f}, w, 0.18f, 1.1f, GRAY);
    DrawCube({p.x + 1.1f, p.y, p.z + 0.3f}, w, 0.18f, 1.1f, GRAY);
    DrawCube({p.x, p.y, p.z + 1.9f}, 0.25f, 0.25f, 1.2f, ORANGE);
    // roll indicator tips
    DrawCube({p.x - 1.1f, p.y + sinf(roll) * 0.8f, p.z + 0.3f}, 0.25f, 0.25f, 0.25f, SKYBLUE);
    DrawCube({p.x + 1.1f, p.y - sinf(roll) * 0.8f, p.z + 0.3f}, 0.25f, 0.25f, 0.25f, SKYBLUE);
}

static void DrawEnemies(float t) {
    if (phaseIdx == 0) {
        for (int i = 0; i < 5; i++)
            DrawCube({-8.0f + i * 4.0f, 2.0f + sinf(t * 2 + i) * 0.5f, -14.0f}, 1.6f, 1.0f, 1.6f, MAROON);
    } else if (phaseIdx == 1) {
        for (int i = 0; i < 7; i++)
            DrawSphere({-9.0f + i * 3.0f, (float)(sin(i * 2.1) * 3.0), -12.0f - (i % 3) * 3.0f}, 1.1f, DARKGRAY);
        DrawCube({0, 4.5f, -16}, 18, 0.4f, 0.4f, RED);
    } else if (phaseIdx == 2) {
        float rx = sinf(t * 1.4f) * 6.0f;
        DrawCube({rx, 1.5f, -10}, 1.4f, 0.6f, 2.2f, PURPLE);
        DrawCube({rx, 1.5f, -10}, 3.2f, 0.25f, 0.6f, VIOLET);
    } else if (phaseIdx == 3) {
        for (int i = 0; i < 8; i++)
            DrawCube({-10.5f + i * 3.0f, 5.0f, -15}, 1.8f, 1.8f, 1.8f, DARKGRAY);
        DrawCube({0, 5.0f, -15}, 24, 0.6f, 0.6f, RED);
    } else {
        DrawSphere({0, 1.5f, -16}, 3.0f, MAROON);
        DrawSphere({0, 1.5f, -12.8f}, 0.9f, ORANGE);
        for (int i = 0; i < 4; i++) {
            float a = t + i * 1.57f;
            DrawCube({cosf(a) * 5.0f, 1.5f + sinf(a) * 2.0f, -14}, 1.0f, 1.0f, 1.0f, DARKGRAY);
        }
    }
}

int main() {
    InitWindow(W, H, "BREAK THROUGH // OVERDRIVE - overdrive (proto A core loop)");
    SetTargetFPS(60);
    cards = overdrive::AllCards();
    phases = overdrive::AllPhases();
    for (int i = 0; i < 140; i++) stars.push_back({{(float)(rand() % 2000 / 100.0f - 10.0f), (float)(rand() % 1400 / 100.0f - 4.0f), (float)(rand() % 3000 / 100.0f - 25.0f)}, 6.0f + rand() % 10});

    Camera3D cam = {};
    cam.position = {0, 3.2f, 13.5f};
    cam.target = {0, 0.6f, -6.0f};
    cam.up = {0, 1, 0};
    cam.fovy = 60;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;
        float dt = rawDt * timeScale;
        float t = (float)GetTime();
        stateT += rawDt;

        for (auto &s : stars) {
            s.p.z += s.sp * dt;
            if (s.p.z > 14) { s.p.z = -26; s.p.x = rand() % 2000 / 100.0f - 10.0f; s.p.y = rand() % 1400 / 100.0f - 4.0f; }
        }
        for (int i = (int)bullets.size() - 1; i >= 0; i--) {
            bullets[i].pos = Vector3Add(bullets[i].pos, Vector3Scale(bullets[i].vel, dt));
            if (bullets[i].pos.z > 12) bullets.erase(bullets.begin() + i);
        }
        for (int i = (int)parts.size() - 1; i >= 0; i--) {
            parts[i].pos = Vector3Add(parts[i].pos, Vector3Scale(parts[i].vel, rawDt));
            parts[i].life -= rawDt;
            if (parts[i].life <= 0) parts.erase(parts.begin() + i);
        }

        shipSway = sinf(t * 1.2f) * 1.2f;
        Vector3 shipPos = {shipSway * 0.6f, 0, 6.5f};

        if (state == overdrive::State::AUTO_FLY) {
            SpawnBullets(dt);
            if (stateT > 7.0f) EnterCutin();
            shipRoll *= 0.9f;
        } else if (state == overdrive::State::ACTION_PLAY) {
            actionT += rawDt;
            if (actionId == "barrel") shipRoll += rawDt * 9.0f;
            if (actionId == "burner" || actionId == "pile") shipPos.z -= actionT * 6.0f;
            if (actionId == "odcannon" && (int)(actionT * 20) % 4 == 0)
                Burst({shipPos.x, shipPos.y + 0.5f, shipPos.z - 3}, 6, 3.0f, 0.5f, 0.4f, GOLD);
            if (actionT > 1.5f) NextPhase();
        }

        if (state == overdrive::State::CUTIN_SLOW) {
            for (int k = 0; k < (int)hand.size() && k < 4; k++) {
                if (IsKeyPressed(KEY_ONE + k)) ApplyPick(k);
            }
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 m = GetMousePosition();
                int n = hand.size();
                float cw = 270, chh = 300, gap = 16;
                float tw = n * cw + (n - 1) * gap;
                float x0 = (W - tw) / 2, y0 = 250;
                for (int k = 0; k < n; k++) {
                    Rectangle rc{x0 + k * (cw + gap), y0, cw, chh};
                    if (CheckCollisionPointRec(m, rc)) { ApplyPick(k); break; }
                }
            }
        }
        if (IsKeyPressed(KEY_R)) {
            run = overdrive::RunState(); phaseIdx = 0; bullets.clear(); parts.clear();
            state = overdrive::State::AUTO_FLY; stateT = 0; timeScale = 1.0f;
            opMsg = "AUTO FLY: watch. Crisis incoming...";
        }

        cutinFlash = std::max(0.0f, cutinFlash - rawDt * 2.2f);
        actionWhite = std::max(0.0f, actionWhite - rawDt * 1.6f);
        float shake = (state == overdrive::State::ACTION_PLAY) ? 0.35f : 0.05f;
        cam.position.x = sinf(t * 0.3f) * 1.2f + (rand() % 100 / 100.0f - 0.5f) * shake;
        cam.position.y = 3.2f + sinf(t * 0.5f) * 0.3f;
        if (state == overdrive::State::CUTIN_SLOW) { cam.position.x = -4.5f; cam.position.y = 2.2f; }

        BeginDrawing();
        ClearBackground({5, 7, 15, 255});
        BeginMode3D(cam);
        for (auto &s : stars) DrawSphere(s.p, 0.06f, {40, 60, 90, 255});
        DrawGrid(40, 2.0f);
        DrawShip(shipPos, shipRoll);
        DrawEnemies(t);
        for (auto &b : bullets) DrawSphere(b.pos, b.r, b.col);
        for (auto &p : parts) {
            float a = p.life / p.maxLife;
            Color c = p.col; c.a = (unsigned char)(255 * a);
            DrawSphere(p.pos, p.size * (0.5f + a), c);
        }
        if (state == overdrive::State::ACTION_PLAY && (actionId == "odcannon" || actionId == "reflect")) {
            DrawCylinderEx({shipPos.x, shipPos.y + 0.4f, shipPos.z - 1}, {0, 1.5f, -18}, 0.9f, 0.9f, 12, GOLD);
            DrawCylinderEx({shipPos.x, shipPos.y + 0.4f, shipPos.z - 1}, {0, 1.5f, -18}, 0.4f, 0.4f, 12, WHITE);
        }
        if (state == overdrive::State::ACTION_PLAY && actionId == "debris") {
            for (int i = 0; i < 5; i++) DrawSphere({shipPos.x + (float)(i - 2) * 1.5f, 1.0f + (float)(i % 2), -2.0f - (float)i}, 0.8f, GRAY);
        }
        EndMode3D();

        // HUD + cutin flash + action whiteout (r1 tune: crisis readable, OD pop)
        DrawRectangle(0, 0, W, 92, {10, 16, 32, 220});
        DrawText(TextFormat("PHASE %d/5  %s", phaseIdx + 1 > 5 ? 5 : phaseIdx + 1, phaseIdx < 5 ? phaseEn[phaseIdx] : "COMPLETE"), 16, 10, 22, SKYBLUE);
        DrawText(TextFormat("CHARGE %d/3 %s  SYNC:%s  LAST:%s", run.charge, run.charge >= 3 ? "[OD READY]" : "", run.sync ? "ON" : "--", lastMsg.c_str()), 16, 38, 18, run.charge >= 3 ? GOLD : RAYWHITE);
        const char *tn[4] = {"OVERHEAT", "STEALTH", "DAMAGED", "SYNC"};
        Color tc[4] = {ORANGE, SKYBLUE, RED, GREEN};
        for (int i = 0; i < 4; i++) {
            bool on = false;
            for (auto v : run.tags) if ((int)v == i) on = true;
            DrawRectangle(560 + i * 130, 12, 120, 28, on ? tc[i] : DARKGRAY);
            DrawText(tn[i], 566 + i * 130, 18, 16, on ? BLACK : GRAY);
        }
        DrawText(opMsg.c_str(), 16, 64, 17, YELLOW);

        if (state == overdrive::State::CUTIN_SLOW) {
            DrawRectangle(0, 0, W, H, {0, 0, 0, 120});
            DrawText("!! WARNING !!  timeScale=0.05  -- pick 1 (click or 1-4)", 300, 190, 24, RED);
            int n = hand.size();
            float cw = 270, chh = 300, gap = 16;
            float tw = n * cw + (n - 1) * gap;
            float x0 = (W - tw) / 2, y0 = 250;
            for (int k = 0; k < n; k++) {
                const auto &hc = hand[k];
                const auto &d = cards[hc.defIdx];
                Color fill = hc.sealed ? Color{40, 40, 44, 255} : (hc.boosted ? Color{24, 48, 32, 255} : Color{30, 34, 48, 255});
                DrawRectangle((int)(x0 + k * (cw + gap)), (int)y0, (int)cw, (int)chh, fill);
                DrawRectangleLines((int)(x0 + k * (cw + gap)), (int)y0, (int)cw, (int)chh, hc.sealed ? DARKGRAY : (hc.boosted ? GREEN : SKYBLUE));
                float x = x0 + k * (cw + gap);
                DrawText(TextFormat("[%d] %s", k + 1, d.name_en.c_str()), (int)x + 10, (int)y0 + 10, 18, hc.sealed ? DARKGRAY : WHITE);
                DrawText(d.desc.c_str(), (int)x + 10, (int)y0 + 60, 15, LIGHTGRAY);
                DrawText(d.effect.c_str(), (int)x + 10, (int)y0 + 120, 15, YELLOW);
                if (!hc.syn.empty()) DrawText(hc.syn.c_str(), (int)x + 10, (int)y0 + 150, 15, hc.boosted ? GREEN : RED);
                DrawText(d.action_text.c_str(), (int)x + 10, (int)y0 + 220, 18, GOLD);
            }
            if (stateT < 0.6f) DrawText("SLOW-MO CUTIN", 470, 120, 40, WHITE);
        }
        if (state == overdrive::State::ACTION_PLAY) {
            int a = (int)(255 * (1.0f - actionT / 1.5f));
            if (a < 0) a = 0;
            DrawText(actionText.c_str(), 320, 300, 54, {255, 255, 255, (unsigned char)a});
        }
        if (state == overdrive::State::ENDING) {
            DrawRectangle(0, 150, W, 380, {0, 0, 0, 210});
            std::string e = overdrive::EndingFor(run);
            DrawText(opMsg.c_str(), 330, 200, 40, GOLD);
            const char *ed = e == "A" ? "True ace: SYNC + charge overdrive." : e == "B" ? "Scrap hero: OVERHEAT/DAMAGED brawl." : e == "C" ? "Ghost: STEALTH phantom kill." : "Safe return, no legend. Try tags!";
            DrawText(ed, 330, 260, 20, RAYWHITE);
            std::string tg;
            for (auto v : run.tags) { tg += overdrive::TagName(v) + std::string(" "); }
            DrawText(TextFormat("tags: %s charge:%d  (R: retry)", tg.c_str(), run.charge), 330, 300, 20, YELLOW);
            DrawText("Proto A complete: any card clears crisis, tags change route.", 330, 340, 18, LIGHTGRAY);
        }
        DrawText("overdrive proto A | 1-4 pick, R retry | boxes only", 16, H - 26, 15, GRAY);
        if (cutinFlash > 0.01f) DrawRectangle(0, 0, W, H, Color{255, 45, 80, (unsigned char)(160 * cutinFlash)});
        if (actionWhite > 0.01f) DrawRectangle(0, 0, W, H, Color{255, 255, 255, (unsigned char)(200 * actionWhite)});
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
