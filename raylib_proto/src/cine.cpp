#include "raylib.h"
#include "raymath.h"
#include "common.hpp"

#include <cmath>
#include <string>
#include <vector>
#include <cstdlib>

// BREAK THROUGH // OVERDRIVE - Proto B cine_proto
// 1280x720 3D-only boxes playground. No textures, no shaders.
// DrawCube / DrawSphere / DrawCylinderEx / DrawGrid only.

static constexpr int SW = 1280;
static constexpr int SH = 720;
static constexpr int MAXP = 600;
static constexpr float PV_LOOP = 30.0f;

struct Particle {
    Vector3 pos{};
    Vector3 vel{};
    float life = 0.0f;
    float maxLife = 1.0f;
    float size = 0.3f;
    Color col = WHITE;
    bool smoke = false;
};

static std::vector<Particle> g_parts;
static void Burst(Vector3 p, Vector3 baseVel, int n, float spd, float life, float size, Color col, bool smoke) {
    for (int i = 0; i < n; i++) {
        if ((int)g_parts.size() >= MAXP) return;
        Particle pt;
        pt.pos = p;
        pt.vel = { baseVel.x + ((float)rand() / RAND_MAX - 0.5f) * 2.0f * spd,
                   baseVel.y + ((float)rand() / RAND_MAX - 0.5f) * 2.0f * spd,
                   baseVel.z + ((float)rand() / RAND_MAX - 0.5f) * 2.0f * spd };
        pt.maxLife = life * (0.6f + 0.8f * (float)rand() / RAND_MAX);
        pt.life = pt.maxLife;
        pt.size = size * (0.7f + 0.6f * (float)rand() / RAND_MAX);
        pt.col = col;
        pt.smoke = smoke;
        g_parts.push_back(pt);
    }
}

// Expanding shockwave rings (beam / explosion PV punch). Boxes-only scene,
// so rings are wire spheres. Cheap, no shaders, RTX4060 friendly.
struct Shock {
    Vector3 pos{};
    float r0 = 1.0f;
    float r1 = 6.0f;
    float life = 0.0f;
    float maxLife = 0.6f;
    Color col = WHITE;
};
static std::vector<Shock> g_shocks;
static void ShockBurst(Vector3 p, float r0, float r1, float life, Color col) {
    if ((int)g_shocks.size() >= 24) return;
    Shock s;
    s.pos = p; s.r0 = r0; s.r1 = r1; s.life = life; s.maxLife = life; s.col = col;
    g_shocks.push_back(s);
}

struct Bullet {
    Vector3 pos;
    Vector3 vel;
    float r = 0.25f;
    Color col = RED;
    bool alive = true;
};

struct Star {
    Vector3 pos;
    float s;
    Color c;
};

int main() {
    InitWindow(SW, SH, "BREAK THROUGH // OVERDRIVE - cine_proto (Proto B)");
    SetTargetFPS(60);

    Camera3D cam{};
    cam.position = { 10, 5, 10 };
    cam.target = { 0, 1, -8 };
    cam.up = { 0, 1, 0 };
    cam.fovy = 60.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    // Starfield boxes (static)
    std::vector<Star> stars;
    for (int i = 0; i < 160; i++) {
        Star st;
        st.pos = { (float)(rand() % 120 - 60), (float)(rand() % 40 - 10), (float)(rand() % 160 - 120) };
        st.s = 0.1f + (float)rand() / RAND_MAX * 0.35f;
        int k = rand() % 3;
        st.c = (k == 0) ? SKYBLUE : (k == 1) ? WHITE : GRAY;
        stars.push_back(st);
    }
    // Debris field boxes
    struct Rock { Vector3 p; float s; float spin; bool alive; };
    std::vector<Rock> rocks;
    for (int i = 0; i < 14; i++) {
        Rock r;
        r.p = { (float)(rand() % 40 - 20), (float)(rand() % 12 - 3), (float)(-15 - rand() % 45) };
        r.s = 1.0f + (float)rand() / RAND_MAX * 2.0f;
        r.spin = (float)rand() / RAND_MAX * 2.0f;
        r.alive = true;
        rocks.push_back(r);
    }

    std::vector<Bullet> bullets;

    // State
    int action = 0;          // 0 idle, 1..9 playing
    float actionT = 0.0f;    // time in action
    float actionDur = 1.0f;
    std::string actionLabel = "AUTO DOLLY - PV 30s LOOP";
    std::string actionSub = "1-9: cards / SPACE: slow-mo / C: auto-cam";
    Color actionCol = GOLD;

    float shipRoll = 0.0f;
    Vector3 shipPos = { 0, 1.5f, 4 };
    Vector3 shipDash = { 0, 0, 0 };
    float burnerFlame = 0.0f;
    float reflectT = -99.0f;
    float phantomT = -99.0f;
    Vector3 phantomFrom{}, phantomTo{};
    float pileT = -99.0f;
    float odT = -99.0f;      // overdrive beam timer
    float whiteout = 0.0f;
    float flash = 0.0f;
    float shake = 0.0f;      // trauma 0..1
    bool slowmo = false;
    float timeScale = 1.0f;
    bool autoCam = true;
    int camMode = 0;         // 0 orbit 1 chase 2 side 3 top
    float camT = 0.0f;
    float fov = 60.0f, fovWant = 60.0f;
    float pvTime = 0.0f;
    float autoTrig = 2.0f;   // auto demo timer
    int autoSeq = 0;
    float grazeSlowPulse = 0.0f;
    int grazeCount = 0;
    float bossPulse = 0.0f;
    float bossHpFlash = 0.0f;
    // Cinematic staging helpers (lane: proto B cinematic cameras + beam PV)
    int pileStage = 0;
    int odStage = 0;
    float cineBlend = 0.0f; // 0 idle dolly, 1 action cine (smooth cut blend)

    auto StartAction = [&](int id) {
        action = id;
        actionT = 0.0f;
        flash = 0.0f;
        switch (id) {
            case 1: actionDur = 1.2f; actionLabel = "1 BARREL ROLL - 緊急バレルロール"; actionSub = "risk zero / safe dodge"; actionCol = SKYBLUE; shake = fmaxf(shake, 0.15f); break;
            case 2: actionDur = 2.2f; actionLabel = "2 GRAZE DIVE - グレイズ・ダイブ"; actionSub = "CHARGE+1 / near-miss!"; actionCol = GOLD; grazeCount = 0;
                    bullets.clear();
                    for (int i = 0; i < 26; i++) {
                        Bullet b;
                        b.pos = { (float)(rand() % 8 - 4) * 0.6f, 1.5f + (float)(rand() % 6 - 3) * 0.5f, -40.0f - (float)(rand() % 20) };
                        b.vel = { 0, 0, 28.0f };
                        b.col = (i % 3 == 0) ? ORANGE : RED;
                        bullets.push_back(b);
                    }
                    break;
            case 3: actionDur = 1.8f; actionLabel = "3 REFLECT - リフレクト・シールド"; actionSub = "SYNC / laser parry flash"; actionCol = LIME; reflectT = 0.0f;
                    Burst({0,1.5f,-6}, {0,0,0}, 40, 8.0f, 0.5f, 0.22f, SKYBLUE, false);
                    shake = fmaxf(shake, 0.3f); flash = 0.7f; break;
            case 4: actionDur = 2.2f; actionLabel = "4 DEBRIS BLAST - デブリ・ブラスト"; actionSub = "STEALTH / smoke spheres"; actionCol = GRAY;
                    for (auto &r : rocks) r.alive = true;
                    shake = fmaxf(shake, 0.4f); break;
            case 5: actionDur = 1.8f; actionLabel = "5 BURNER - アフターバーナー突撃"; actionSub = "OVERHEAT+DAMAGED / zero-range"; actionCol = ORANGE; burnerFlame = 1.0f;
                    shake = fmaxf(shake, 0.45f); fovWant = 78.0f; break;
            case 6: actionDur = 1.6f; actionLabel = "6 CHAFF & FLARE - チャフ＆フレア"; actionSub = "density DOWN / missile jam"; actionCol = YELLOW;
                    Burst(shipPos, {0,2,0}, 60, 7.0f, 1.1f, 0.25f, GOLD, false);
                    Burst(shipPos, {0,0,0}, 25, 3.0f, 1.4f, 0.5f, LIGHTGRAY, true);
                    shake = fmaxf(shake, 0.2f); break;
            case 7: actionDur = 1.6f; actionLabel = "7 PHANTOM STEP - ファントム・ステップ"; actionSub = "STEALTH warp / afterimages"; actionCol = PURPLE;
                    phantomT = 0.0f; phantomFrom = shipPos; phantomTo = { -6.0f, 3.0f, -6.0f };
                    Burst(shipPos, {0,0,0}, 30, 5.0f, 0.8f, 0.3f, PURPLE, false);
                    break;
            case 8: actionDur = 2.0f; actionLabel = "8 PILE BUNKER - パイルバンカー"; actionSub = "OVERHEAT super damage / explosion"; actionCol = RED; pileT = 0.0f;
                    pileStage = 0;
                    shake = 1.0f; flash = 1.0f;
                    Burst({0,2.0f,-26}, {0,3,2}, 90, 12.0f, 1.2f, 0.35f, ORANGE, false);
                    Burst({0,2.0f,-26}, {0,1,0}, 25, 4.0f, 1.8f, 0.8f, DARKGRAY, true);
                    ShockBurst({0,2.0f,-27.0f}, 1.0f, 9.0f, 0.6f, ORANGE);
                    bossHpFlash = 1.0f; break;
            case 9: actionDur = 3.0f; actionLabel = "9 OVERDRIVE - オーバードライブ砲"; actionSub = "CHARGE3 / beam + WHITEOUT"; actionCol = WHITE; odT = 0.0f;
                    odStage = 0;
                    shake = 1.0f; fovWant = 50.0f;
                    Burst({0,1.5f,2.5f}, {0,0,0}, 30, 2.0f, 0.8f, 0.3f, SKYBLUE, false);
                    break;
        }
    };

    const int seq[9] = {1,2,3,5,4,6,7,8,9};

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        if (rawDt > 0.05f) rawDt = 0.05f;

        // Inputs
        if (IsKeyPressed(KEY_SPACE)) slowmo = !slowmo;
        if (IsKeyPressed(KEY_C)) autoCam = !autoCam;
        if (IsKeyPressed(KEY_N)) { camMode = (camMode + 1) % 4; camT = 0.0f; }
        for (int k = 1; k <= 9; k++) {
            if (IsKeyPressed(KEY_ONE + k - 1)) StartAction(k);
        }
        if (IsKeyPressed(KEY_ZERO) || IsKeyPressed(KEY_X)) { action = 0; whiteout = 0; odT = -99; pileT = -99; reflectT = -99; fovWant = 60; }

        float wantScale = slowmo ? 0.22f : 1.0f;
        timeScale += (wantScale - timeScale) * fminf(1.0f, rawDt * 8.0f);
        float dt = rawDt * timeScale;

        pvTime += rawDt; // PV clock runs real-time
        if (pvTime >= PV_LOOP) pvTime = 0.0f;

        // Auto demo: fire a card every ~3s when idle
        if (action == 0) {
            autoTrig -= rawDt;
            if (autoTrig <= 0.0f) { StartAction(seq[autoSeq % 9]); autoSeq++; autoTrig = 3.2f; }
        } else {
            actionT += dt;
            if (actionT >= actionDur) {
                action = 0; actionT = 0.0f;
                actionLabel = "AUTO DOLLY - PV 30s LOOP";
                actionSub = "1-9: cards / SPACE: slow-mo / C: auto-cam";
                fovWant = 60.0f; burnerFlame = 0.0f;
                autoTrig = 1.6f;
            }
        }

        // Per-action updates (scaled time)
        bossPulse += dt * 4.0f;
        grazeSlowPulse = fmaxf(0.0f, grazeSlowPulse - dt);
        if (action == 1) { // barrel roll
            shipRoll = (actionT / actionDur) * 2.0f * PI * 2.0f;
            shipPos.x = sinf(actionT / actionDur * PI) * 3.0f;
            if (actionT < dt * 1.5f) Burst(shipPos, {0,0,4}, 20, 4.0f, 0.6f, 0.2f, SKYBLUE, false);
        } else if (action != 7) {
            shipRoll *= (1.0f - fminf(1.0f, dt * 4.0f));
            if (action != 5) shipPos.x += (0.0f - shipPos.x) * fminf(1.0f, dt * 3.0f);
        }
        if (action == 2) { // graze: bullets fly past
            for (auto &b : bullets) {
                b.pos = Vector3Add(b.pos, Vector3Scale(b.vel, dt));
                float d = Vector3Distance(b.pos, shipPos);
                if (d < 0.8f && b.alive) {
                    b.alive = false; grazeCount++;
                    grazeSlowPulse = 0.5f;
                    Burst(b.pos, {0,0,0}, 12, 5.0f, 0.5f, 0.18f, GOLD, false);
                    shake = fmaxf(shake, 0.25f);
                }
            }
        }
        if (action == 4) { // debris: rocks drift + explode into smoke
            float k = actionT / actionDur;
            for (auto &r : rocks) {
                if (!r.alive) continue;
                r.p.z += dt * 6.0f;
                r.spin += dt;
                if (k > 0.35f && r.p.z > -30.0f && r.p.z < -4.0f && (rand() % 100) < 4) {
                    r.alive = false;
                    Burst(r.p, {0,1,2}, 14, 4.0f, 1.6f, 0.6f, GRAY, true);
                    Burst(r.p, {0,0,0}, 10, 7.0f, 0.5f, 0.22f, ORANGE, false);
                    shake = fmaxf(shake, 0.3f);
                }
            }
            if ((int)(actionT * 20.0f) != (int)((actionT - dt) * 20.0f))
                Burst({(float)(rand()%10-5), 1.0f + (float)(rand()%4), -10.0f}, {0,0.5f,1}, 6, 2.0f, 1.5f, 0.55f, DARKGRAY, true);
        } else {
            for (auto &r : rocks) { r.p.z += dt * 1.0f; if (r.p.z > 8.0f) { r.p.z = -60.0f; r.alive = true; } }
        }
        if (action == 5) { // burner dash
            float k = actionT / actionDur;
            shipPos.z = 4.0f - sinf(k * PI) * 14.0f;
            shipPos.x = sinf(k * PI * 2.0f) * 1.5f;
            burnerFlame = 1.0f + sinf(actionT * 40.0f) * 0.3f;
            if ((int)(actionT * 30.0f) != (int)((actionT - dt) * 30.0f))
                Burst({shipPos.x, shipPos.y, shipPos.z + 1.5f}, {0,0,6}, 8, 3.0f, 0.5f, 0.28f, ORANGE, false);
        } else {
            shipPos.z += (4.0f - shipPos.z) * fminf(1.0f, dt * 3.0f);
            burnerFlame *= (1.0f - fminf(1.0f, dt * 3.0f));
        }
        if (action == 7) { // phantom warp
            float k = actionT / actionDur;
            if (k < 0.4f) {
                shipPos = phantomFrom;
                if ((int)(actionT * 24.0f) != (int)((actionT - dt) * 24.0f))
                    Burst(shipPos, {0,0,0}, 6, 3.0f, 0.6f, 0.28f, PURPLE, false);
            } else if (k < 0.5f) {
                shipPos = phantomTo; // snap
                Burst(phantomTo, {0,0,0}, 30, 6.0f, 0.7f, 0.3f, VIOLET, false);
                shake = fmaxf(shake, 0.35f);
            } else {
                shipPos = phantomTo;
                shipPos.x += (0.0f - shipPos.x) * fminf(1.0f, dt * 1.5f);
                shipPos.z += (4.0f - shipPos.z) * fminf(1.0f, dt * 1.5f);
            }
        }
        if (action == 3) reflectT += dt;
        if (action == 9) {
            odT += dt;
            float k = odT / actionDur;
            shake = fmaxf(shake, 0.5f + 0.5f * k);
            if (k > 0.55f) whiteout = fminf(1.0f, whiteout + rawDt * 1.1f);
            if ((int)(odT * 30.0f) != (int)((odT - dt) * 30.0f))
                Burst({shipPos.x, shipPos.y, shipPos.z - 2.0f}, {0,0,-10}, 6, 2.0f, 0.4f, 0.3f, SKYBLUE, false);
            // Staged PV beats: charge -> full beam -> core detonation.
            Vector3 odHit = { 0, 2.0f, -27.6f };
            if (odStage == 0 && k > 0.12f) {
                odStage = 1;
                ShockBurst({shipPos.x, shipPos.y, shipPos.z - 1.5f}, 0.5f, 4.0f, 0.5f, SKYBLUE);
                flash = fmaxf(flash, 0.4f);
                Burst({shipPos.x, shipPos.y, shipPos.z - 1.5f}, {0,0,-6}, 24, 4.0f, 0.5f, 0.3f, WHITE, false);
            }
            if (odStage == 1 && k > 0.55f) {
                odStage = 2;
                ShockBurst(odHit, 1.0f, 10.0f, 0.7f, WHITE);
                ShockBurst(odHit, 0.5f, 6.0f, 0.5f, GOLD);
                Burst(odHit, {0,2,-2}, 60, 10.0f, 0.9f, 0.35f, GOLD, false);
                Burst(odHit, {0,1,0}, 20, 4.0f, 1.4f, 0.7f, LIGHTGRAY, true);
                shake = 1.0f; flash = 1.0f;
            }
            if (odStage == 2 && k > 0.8f) {
                odStage = 3;
                ShockBurst(odHit, 2.0f, 15.0f, 0.9f, GOLD);
                Burst(odHit, {0,3,0}, 40, 8.0f, 1.2f, 0.4f, ORANGE, false);
            }
            if (k > 0.8f && bossHpFlash <= 0.0f) bossHpFlash = 1.0f;
        } else {
            whiteout = fmaxf(0.0f, whiteout - rawDt * 1.2f);
        }
        if (action == 8) {
            pileT += dt;
            float k = pileT / actionDur;
            Vector3 hit = { 0, 2.0f, -27.0f };
            if (pileStage == 0 && k > 0.25f) {
                pileStage = 1;
                ShockBurst(hit, 1.0f, 6.0f, 0.5f, RED);
                Burst(hit, {0,2,0}, 30, 8.0f, 0.6f, 0.3f, WHITE, false);
                shake = fmaxf(shake, 1.0f);
            }
            if (pileStage == 1 && k > 0.5f) {
                pileStage = 2;
                ShockBurst(hit, 1.5f, 12.0f, 0.7f, GOLD);
                ShockBurst(hit, 0.5f, 5.0f, 0.5f, WHITE);
                Burst(hit, {0,4,2}, 50, 11.0f, 1.0f, 0.35f, YELLOW, false);
                Burst(hit, {0,1,0}, 20, 3.0f, 1.6f, 0.7f, DARKGRAY, true);
                flash = fmaxf(flash, 0.8f);
                bossHpFlash = 1.0f;
            }
            if (pileStage == 2 && k > 0.75f) {
                pileStage = 3;
                Burst(hit, {0,2,1}, 25, 5.0f, 1.5f, 0.6f, GRAY, true);
            }
        }
        bossHpFlash = fmaxf(0.0f, bossHpFlash - dt * 0.8f);
        flash = fmaxf(0.0f, flash - rawDt * 2.0f);

        // Particles + shockwaves
        for (auto &p : g_parts) {
            p.life -= dt;
            p.pos = Vector3Add(p.pos, Vector3Scale(p.vel, dt));
            if (p.smoke) { p.size += dt * 0.8f; p.vel = Vector3Scale(p.vel, 1.0f - dt * 1.2f); p.vel.y += dt * 0.6f; }
            else { p.vel = Vector3Scale(p.vel, 1.0f - dt * 2.0f); }
        }
        // swap-remove dead
        for (int i = (int)g_parts.size() - 1; i >= 0; i--) if (g_parts[i].life <= 0.0f) { g_parts[i] = g_parts.back(); g_parts.pop_back(); }
        for (auto &s : g_shocks) s.life -= dt;
        for (int i = (int)g_shocks.size() - 1; i >= 0; i--) if (g_shocks[i].life <= 0.0f) { g_shocks[i] = g_shocks.back(); g_shocks.pop_back(); }

        // Camera: idle dolly vs per-action cinematic shot (smooth-cut blend)
        camT += rawDt;
        if (autoCam && camT > 7.0f && action == 0) { camMode = (camMode + 1) % 4; camT = 0.0f; }
        Vector3 wantPos{}, wantTgt = { 0, 1.5f, -10 };
        float t = pvTime;
        if (!autoCam) { wantPos = cam.position; wantTgt = cam.target; }
        else if (action == 0 || cineBlend < 0.02f) {
            if (camMode == 0) { // orbit
                float a = t * 0.35f;
                wantPos = { cosf(a) * 13.0f, 5.0f + sinf(t * 0.5f) * 1.5f, -6.0f + sinf(a) * 13.0f };
                wantTgt = { 0, 1.5f, -10 };
            } else if (camMode == 1) { // chase behind ship
                wantPos = { shipPos.x * 0.6f, shipPos.y + 2.2f, shipPos.z + 7.5f };
                wantTgt = { shipPos.x * 0.5f, 1.5f, -20 };
            } else if (camMode == 2) { // side dolly
                float x = sinf(t * 0.45f) * 14.0f;
                wantPos = { x, 2.5f, 2.0f };
                wantTgt = { 0, 1.5f, -12 };
            } else { // top dive
                wantPos = { sinf(t * 0.3f) * 4.0f, 14.0f, -2.0f };
                wantTgt = { 0, 0.0f, -12 };
            }
        }
        // Per-card cine shot overrides idle dolly (blended by cineBlend)
        Vector3 cinePos = wantPos, cineTgt = wantTgt;
        if (action != 0 && autoCam) {
            float k = (actionDur > 0.001f) ? fminf(1.0f, actionT / actionDur) : 0.0f;
            Vector3 hit = { 0, 2.0f, -27.0f };
            Vector3 beamMid = { (shipPos.x + 0.0f) * 0.5f, (shipPos.y + 2.0f) * 0.5f, (shipPos.z - 1.5f - 27.6f) * 0.5f };
            switch (action) {
                case 1: { // BARREL: swing around ship as it rolls
                    float a = k * 2.0f * PI;
                    cinePos = { shipPos.x + sinf(a) * 5.5f, shipPos.y + 1.8f + cosf(a) * 1.2f, shipPos.z + 5.0f };
                    cineTgt = shipPos;
                    break; }
                case 2: { // GRAZE: tight chase, skim with bullets
                    float sway = (grazeSlowPulse > 0.0f) ? sinf(actionT * 30.0f) * 0.5f : 0.0f;
                    cinePos = { shipPos.x * 0.8f + 1.4f + sway, shipPos.y + 1.1f, shipPos.z + 3.4f };
                    cineTgt = { shipPos.x * 0.4f, 1.5f, -22.0f };
                    break; }
                case 3: { // REFLECT: front 3/4 swing, parry at center
                    float a = -0.6f + k * 1.4f;
                    cinePos = { shipPos.x + sinf(a) * 6.0f, shipPos.y + 2.0f, shipPos.z + cosf(a) * 6.0f };
                    cineTgt = { (shipPos.x) * 0.5f, 1.6f, -14.0f };
                    break; }
                case 4: { // DEBRIS: slow push through smoke field
                    cinePos = { sinf(t * 0.3f) * 5.0f, 3.4f, 5.0f - k * 3.0f };
                    cineTgt = { 0, 1.0f, -16.0f };
                    break; }
                case 5: { // BURNER: low chase, dives at boss
                    cinePos = { shipPos.x * 0.7f, shipPos.y + 1.7f, shipPos.z + 5.5f - k * 1.5f };
                    cineTgt = { shipPos.x * 0.3f, 1.8f, -28.0f };
                    break; }
                case 6: { // CHAFF: top spin around ship
                    float a = t * 2.2f;
                    cinePos = { shipPos.x + cosf(a) * 6.5f, shipPos.y + 5.5f, shipPos.z + sinf(a) * 6.5f };
                    cineTgt = shipPos;
                    break; }
                case 7: { // PHANTOM: hard cut - behind origin, then flank of dest
                    if (k < 0.45f) {
                        cinePos = { phantomFrom.x * 0.6f, phantomFrom.y + 2.0f, phantomFrom.z + 6.5f };
                        cineTgt = phantomFrom;
                    } else {
                        cinePos = { phantomTo.x + 5.5f, phantomTo.y + 1.6f, phantomTo.z + 5.5f };
                        cineTgt = { 0.0f, 2.0f, -20.0f };
                    }
                    break; }
                case 8: { // PILE: low side push into boss weak point
                    Vector3 p0 = { 8.5f, 3.2f, -2.0f };
                    Vector3 p1 = { 3.2f, 2.3f, -18.0f };
                    cinePos = Vector3Lerp(p0, p1, k * k);
                    cineTgt = hit;
                    break; }
                case 9: { // OVERDRIVE: side profile so beam length reads, slow push
                    cinePos = { 7.2f - k * 1.8f, 2.7f + sinf(odT * 2.0f) * 0.2f, -11.0f };
                    cineTgt = beamMid;
                    break; }
                default: break;
            }
            float b = cineBlend;
            wantPos = Vector3Lerp(wantPos, cinePos, b);
            wantTgt = Vector3Lerp(wantTgt, cineTgt, b);
        }
        float wantBlend = (action == 0) ? 0.0f : 1.0f;
        cineBlend += (wantBlend - cineBlend) * fminf(1.0f, rawDt * 3.5f);
        if (action == 0 && cineBlend < 0.02f) cineBlend = 0.0f;
        if (action != 0 && cineBlend > 0.98f) cineBlend = 1.0f;
        float smRate = (action == 0) ? 2.2f : 5.0f;
        float sm = 1.0f - expf(-rawDt * smRate);
        cam.position = Vector3Lerp(cam.position, wantPos, autoCam ? sm : 1.0f);
        cam.target = Vector3Lerp(cam.target, wantTgt, autoCam ? sm : 1.0f);
        // shake
        shake = fmaxf(0.0f, shake - rawDt * 1.6f);
        float sh = shake * shake * 0.9f + (action == 9 ? 0.08f : 0.0f);
        Vector3 shOff = { ((float)rand() / RAND_MAX - 0.5f) * sh, ((float)rand() / RAND_MAX - 0.5f) * sh, 0 };
        // fov: punch + slow-mo squeeze
        float fovTgt = fovWant + (slowmo ? -12.0f : 0.0f) + (grazeSlowPulse > 0.0f ? -8.0f : 0.0f);
        fov += (fovTgt - fov) * fminf(1.0f, rawDt * 4.0f);
        cam.fovy = fov;

        // ---- draw ----
        BeginDrawing();
        ClearBackground(BLACK);
        Camera3D rcam = cam;
        rcam.position = Vector3Add(rcam.position, shOff);
        rcam.target = Vector3Add(rcam.target, shOff);
        BeginMode3D(rcam);

        DrawGrid(40, 4.0f);

        // stars as small cubes
        for (auto &st : stars) DrawCube(st.pos, st.s, st.s, st.s, st.c);

        // rocks
        for (auto &r : rocks) {
            if (!r.alive) continue;
            DrawCube(r.p, r.s, r.s, r.s, BROWN);
            DrawCubeWires(r.p, r.s, r.s, r.s, DARKBROWN);
        }

        // Boss: core box + weak point + rings
        Vector3 bossPos = { 0, 2.0f, -30 };
        float pulse = 1.0f + sinf(bossPulse) * 0.06f;
        Color bossCol = bossHpFlash > 0.0f ? WHITE : MAROON;
        DrawCube(bossPos, 8.0f * pulse, 4.0f * pulse, 3.0f, bossCol);
        DrawCubeWires(bossPos, 8.0f * pulse, 4.0f * pulse, 3.0f, RED);
        // core
        Vector3 corePos = { 0, 2.0f, -28.2f };
        DrawCube(corePos, 2.2f, 2.2f, 0.8f, DARKGRAY);
        DrawCubeWires(corePos, 2.2f, 2.2f, 0.8f, RED);
        // weak point: pulsing sphere
        float wp = 0.55f + sinf(bossPulse * 1.7f) * 0.18f + bossHpFlash * 0.5f;
        DrawSphere({ 0, 2.0f, -27.6f }, wp, bossHpFlash > 0.0f ? WHITE : YELLOW);
        DrawSphereWires({ 0, 2.0f, -27.6f }, wp + 0.15f, 8, 8, RED);
        // boss cannons (boxes)
        DrawCube({ -5, 2.0f, -28.5f }, 1.2f, 1.2f, 3.0f, DARKGRAY);
        DrawCube({ 5, 2.0f, -28.5f }, 1.2f, 1.2f, 3.0f, DARKGRAY);

        // Enemy bullets (graze)
        for (auto &b : bullets) if (b.pos.z < 12.0f) DrawSphere(b.pos, b.r, b.col);

        // Player ship: fuselage + wings + cockpit + engine (roll around Z)
        {
            Vector3 sp = shipPos;
            // engine flame
            if (burnerFlame > 0.03f) {
                DrawSphere({ sp.x, sp.y, sp.z + 1.4f }, 0.5f * burnerFlame, ORANGE);
                DrawSphere({ sp.x, sp.y, sp.z + 1.9f }, 0.3f * burnerFlame, YELLOW);
            }
            // simple roll: draw wings rotated by rolling offsets
            float cr = cosf(shipRoll), sr = sinf(shipRoll);
            Vector3 wingL = { sp.x - 1.4f * cr, sp.y + 1.4f * sr * 0.4f, sp.z };
            Vector3 wingR = { sp.x + 1.4f * cr, sp.y - 1.4f * sr * 0.4f, sp.z };
            DrawCube(sp, 0.9f, 0.9f, 2.6f, SKYBLUE);            // fuselage
            DrawCubeWires(sp, 0.9f, 0.9f, 2.6f, WHITE);
            DrawCube(wingL, 1.6f, 0.18f, 1.1f, BLUE);
            DrawCube(wingR, 1.6f, 0.18f, 1.1f, BLUE);
            DrawCube({ sp.x, sp.y + 0.6f, sp.z - 0.2f }, 0.5f, 0.5f, 0.9f, WHITE); // cockpit
            // reflect shield
            if (action == 3 && reflectT < 1.4f) {
                float a = 1.0f - reflectT / 1.4f;
                Color sc = ColorAlpha(SKYBLUE, 0.25f + 0.55f * a);
                DrawSphere(sp, 2.2f + (1.0f - a) * 0.8f, sc);
                DrawSphereWires(sp, 2.2f + (1.0f - a) * 0.8f, 12, 12, WHITE);
                // reflected beams outward (cylinders approximated)
                for (int i = 0; i < 5; i++) {
                    float an = (float)i / 5.0f * 2.0f * PI + reflectT * 6.0f;
                    Vector3 e = { sp.x + cosf(an) * 14.0f, sp.y + sinf(an) * 6.0f, sp.z - 14.0f };
                    DrawCylinderEx(sp, e, 0.12f, 0.12f, 6, YELLOW);
                }
            }
            // phantom afterimages
            if (action == 7) {
                float k = actionT / actionDur;
                if (k < 0.6f) {
                    DrawCube(phantomFrom, 0.9f, 0.9f, 2.6f, ColorAlpha(PURPLE, 0.5f));
                    DrawCube(phantomTo, 0.9f, 0.9f, 2.6f, ColorAlpha(VIOLET, 0.3f + 0.5f * k));
                }
            }
        }

        // Graze ring markers on near bullets
        if (action == 2) {
            for (auto &b : bullets) {
                float d = Vector3Distance(b.pos, shipPos);
                if (d < 2.5f && b.alive) DrawSphereWires(b.pos, 0.55f, 8, 8, GOLD);
            }
        }

        // Pile explosion at boss weak point (PV: staged fireball + lens cross + shocks)
        if (action == 8) {
            float k = pileT / actionDur;
            Vector3 hit = { 0, 2.0f, -27.0f };
            DrawSphere(hit, 1.0f + k * 4.0f, ColorAlpha(ORANGE, 0.8f * (1.0f - k)));
            DrawSphere(hit, 0.6f + k * 2.0f, ColorAlpha(WHITE, 1.0f - k));
            DrawSphereWires(hit, 1.5f + k * 5.0f, 10, 10, RED);
            // Hot core flicker + white flash frame at detonation peak
            float flick = 1.0f + sinf(pileT * 55.0f) * 0.18f;
            DrawSphere(hit, (0.5f + k * 1.4f) * flick, ColorAlpha(YELLOW, 0.9f * (1.0f - k)));
            if (k > 0.35f && k < 0.72f) {
                float a = 1.0f - fabsf(k - 0.53f) / 0.19f; // 0..1..0 peak
                DrawCube(hit, 9.0f * a + 2.0f, 0.35f, 0.35f, ColorAlpha(WHITE, 0.7f * a));
                DrawCube(hit, 0.35f, 6.0f * a + 1.5f, 0.35f, ColorAlpha(WHITE, 0.7f * a));
                DrawSphereWires(hit, 3.0f + k * 8.0f, 12, 8, ColorAlpha(GOLD, 0.8f * a));
            }
        }

        // Overdrive beam: charge aura -> fat core + halo -> impact fireball + shocks
        if (action == 9 && odT > 0.05f) {
            float k = odT / actionDur;
            float chg = fminf(1.0f, odT / 0.8f);
            Vector3 m = { shipPos.x, shipPos.y, shipPos.z - 1.5f };
            Vector3 e = { 0, 2.0f, -27.6f };
            float flick = 1.0f + sinf(odT * 47.0f) * 0.12f + sinf(odT * 31.0f) * 0.08f;
            float rad = (0.3f + chg * 0.9f + (k > 0.55f ? 0.5f : 0.0f)) * flick;
            // Charge aura before full beam
            if (k < 0.2f) {
                float ca = k / 0.2f;
                DrawSphereWires(m, 1.0f + ca * 2.5f, 10, 8, ColorAlpha(SKYBLUE, 0.7f));
                DrawSphere(m, 0.6f + ca * 1.0f, ColorAlpha(WHITE, 0.5f + 0.5f * ca));
                for (int i = 0; i < 6; i++) {
                    float an = (float)i / 6.0f * 2.0f * PI + odT * 9.0f;
                    Vector3 sp2 = { m.x + cosf(an) * (2.5f - ca * 2.0f), m.y + sinf(an) * (2.5f - ca * 2.0f), m.z - 0.5f };
                    DrawSphere(sp2, 0.22f, SKYBLUE);
                }
            }
            if (odT > 0.15f) {
                // Halo + white-hot core + thin hot filament
                DrawCylinderEx(m, e, rad * 1.7f, rad * 2.0f, 12, ColorAlpha(SKYBLUE, 0.32f));
                DrawCylinderEx(m, e, rad, rad * 1.4f, 12, ColorAlpha(SKYBLUE, 0.9f));
                DrawCylinderEx(m, e, rad * 0.45f, rad * 0.6f, 12, WHITE);
                DrawSphere(m, rad + 0.4f, WHITE);
                DrawSphereWires(m, rad + 1.2f + sinf(odT * 20.0f) * 0.25f, 10, 8, ColorAlpha(SKYBLUE, 0.8f));
                // Impact fireball + short pillar + flicker crown
                DrawSphere(e, (rad + 0.8f + sinf(odT * 30.0f) * 0.3f) * flick, WHITE);
                DrawSphere(e, rad * 1.8f, ColorAlpha(GOLD, k > 0.55f ? 0.75f : 0.35f));
                DrawSphereWires(e, rad + 1.4f, 10, 10, YELLOW);
                if (k > 0.55f) {
                    Vector3 top = { e.x, e.y + 7.0f, e.z };
                    DrawCylinderEx(e, top, rad * 0.8f, 0.2f, 8, ColorAlpha(ORANGE, 0.55f));
                    DrawCube(e, 7.0f * (k - 0.55f) + 2.0f, 0.3f, 0.3f, ColorAlpha(WHITE, 0.6f));
                }
            }
        }

        // Shockwave rings (cheap PV punch, no shaders)
        for (auto &s : g_shocks) {
            float a = s.life / s.maxLife;
            if (a < 0) a = 0; if (a > 1) a = 1;
            float r = s.r0 + (s.r1 - s.r0) * (1.0f - a);
            DrawSphereWires(s.pos, r, 14, 8, ColorAlpha(s.col, 0.8f * a));
            DrawSphereWires(s.pos, r * 0.7f, 12, 6, ColorAlpha(WHITE, 0.5f * a));
        }

        // Particles: spheres only
        for (auto &p : g_parts) {
            float a = p.life / p.maxLife;
            if (a < 0) a = 0; if (a > 1) a = 1;
            Color c = ColorAlpha(p.col, p.smoke ? 0.55f * a + 0.1f : a);
            DrawSphere(p.pos, p.size * (p.smoke ? (1.5f - a * 0.5f) : (0.5f + a * 0.5f)), c);
        }

        EndMode3D();

        // ---- 2D overlay: letterbox + HUD ----
        // letterbox
        DrawRectangle(0, 0, SW, 64, BLACK);
        DrawRectangle(0, SH - 64, SW, 64, BLACK);
        DrawRectangle(0, 64, SW, 2, GOLD);
        DrawRectangle(0, SH - 66, SW, 2, GOLD);

        DrawText("BREAK THROUGH // OVERDRIVE - PV PROTO-B", 20, 16, 22, GOLD);
        const char *cineShot = "";
        if (action != 0 && autoCam) {
            switch (action) {
                case 1: cineShot = "CINE:BARREL-SWING"; break;
                case 2: cineShot = "CINE:GRAZE-CHASE"; break;
                case 3: cineShot = "CINE:REFLECT-ARC"; break;
                case 4: cineShot = "CINE:SMOKE-PUSH"; break;
                case 5: cineShot = "CINE:BURNER-DIVE"; break;
                case 6: cineShot = "CINE:CHAFF-ORBIT"; break;
                case 7: cineShot = "CINE:PHANTOM-CUT"; break;
                case 8: cineShot = "CINE:PILE-PUSH"; break;
                case 9: cineShot = "CINE:BEAM-PROFILE"; break;
                default: break;
            }
        }
        DrawText(TextFormat("PV %04.1fs / 30s  CAM:%s %s %s  %s", pvTime,
            (action != 0 && autoCam) ? "CINE" : (camMode == 0 ? "ORBIT" : camMode == 1 ? "CHASE" : camMode == 2 ? "SIDE" : "TOP"),
            autoCam ? "AUTO" : "LOCK", cineShot, slowmo ? "[SLOW-MO]" : ""), 20, 42, 16, LIGHTGRAY);

        // PV progress bar
        DrawRectangle(20, 62, 400, 0, BLANK); // noop keep layout
        DrawRectangle(20, 60, 400, 6, DARKGRAY);
        DrawRectangle(20, 60, (int)(400.0f * pvTime / PV_LOOP), 6, GOLD);

        // action label
        Color lc = (action == 0) ? GRAY : actionCol;
        DrawText(actionLabel.c_str(), 20, SH - 56, 24, lc);
        DrawText(actionSub.c_str(), 20, SH - 28, 16, LIGHTGRAY);

        // card list 1-9
        const char *cards[9] = { "1 BARREL", "2 GRAZE", "3 REFLECT", "4 DEBRIS", "5 BURNER", "6 CHAFF", "7 PHANTOM", "8 PILE", "9 OVERDRIVE" };
        for (int i = 0; i < 9; i++) {
            int x = 560 + (i % 3) * 230;
            int y = SH - 58 + (i / 3) * 18;
            Color cc = (action == i + 1) ? actionCol : DARKGRAY;
            if (action == i + 1) DrawRectangle(x - 4, y - 2, 220, 16, ColorAlpha(actionCol, 0.25f));
            DrawText(cards[i], x, y, 14, (action == i + 1) ? WHITE : cc);
        }

        if (action == 2 && grazeCount > 0)
            DrawText(TextFormat("GRAZE x%d !", grazeCount), SW / 2 - 90, 120, 36, GOLD);
        if (slowmo) DrawText("SLOW-MO", SW / 2 - 70, 90, 30, SKYBLUE);
        if (action == 9 && odT > 0.15f) DrawText("OVERDRIVE!!", SW / 2 - 130, 160, 48, WHITE);

        // flash + whiteout
        if (flash > 0.01f) DrawRectangle(0, 0, SW, SH, ColorAlpha(WHITE, flash * 0.55f));
        if (whiteout > 0.01f) DrawRectangle(0, 0, SW, SH, ColorAlpha(WHITE, whiteout));
        // vignette-ish frame
        DrawRectangleLines(0, 0, SW, SH, DARKGRAY);

        // help line
        DrawText("1-9 action / SPACE slow-mo / C auto-cam / N next cam / X reset / ESC quit", 20, 68, 14, DARKGRAY);
        DrawFPS(SW - 90, 70);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
