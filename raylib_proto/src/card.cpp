// BREAK THROUGH // OVERDRIVE - Proto C: card synergy simulator (2D only)
// 1280x720 instant 5-phase run. Click or 1-4 to pick. A = auto-sim 500 runs.
// Focus: full synergy rules + balanced A/B/C endings (local, no common.hpp edit).
#include "raylib.h"
#include "common.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <random>
#include <string>
#include <vector>

namespace {

const int W = 1280;
const int H = 720;

std::mt19937 Rng() {
    static std::mt19937 r((unsigned)GetTime() * 7919u + 12345u);
    return r;
}

// English UI text per card id (default font has no JP glyphs).
std::string CardRule(const std::string &id) {
    if (id == "barrel") return "Stable. No tags.";
    if (id == "graze") return "CHARGE+1. Safe poke.";
    if (id == "reflect") return "Gain SYNC (A route).";
    if (id == "debris") return "Gain STEALTH.";
    if (id == "burner") return "Gain OVERHEAT+DAMAGED.";
    if (id == "chaff") return "Next density DOWN. +50.";
    if (id == "siphon") return "CHARGE+1. Drain.";
    if (id == "phantom") return "Big DMG if STEALTH else chip.";
    if (id == "limiter") return "DAMAGED. Next score x2.";
    if (id == "pile") return "MASSIVE if OVERHEAT else weak.";
    if (id == "scan") return "Next hand 4 cards.";
    if (id == "odcannon") return "Needs CHARGE3. Finisher.";
    return "";
}

struct HandCard {
    int defIdx = -1;      // index into AllCards()
    bool sealed = false;  // sealed by DAMAGED
    bool boosted = false; // synergy highlight
    std::string syn;      // synergy label
};

struct Run {
    overdrive::RunState st;
    int phase = 0; // 0..4, 5 = done
    int score = 0;
    std::vector<HandCard> hand;
    std::vector<std::string> log;
    std::string lastAction;
    std::map<std::string, int> picks; // card id -> count this run
    std::string ending;               // set when phase==5
    bool odUsed = false;
    int phantomCrits = 0;
    int pileBlasts = 0;
};

std::vector<overdrive::CardDef> Cards() {
    static std::vector<overdrive::CardDef> c = overdrive::AllCards();
    return c;
}
std::vector<overdrive::PhaseDef> Phases() {
    static std::vector<overdrive::PhaseDef> p = overdrive::AllPhases();
    return p;
}

int IdxOf(const std::string &id) {
    auto c = Cards();
    for (int i = 0; i < (int)c.size(); i++)
        if (c[i].id == id) return i;
    return -1;
}

bool HandHas(const Run &r, const std::string &id) {
    auto c = Cards();
    for (auto &h : r.hand)
        if (c[(size_t)h.defIdx].id == id) return true;
    return false;
}

// Replace one random non-key card with the given id (synergy injection).
void InjectCard(Run &r, const std::string &id, std::mt19937 &rng) {
    int want = IdxOf(id);
    if (want < 0 || HandHas(r, id)) return;
    std::vector<int> cand;
    auto c = Cards();
    for (int i = 0; i < (int)r.hand.size(); i++) {
        std::string cur = c[(size_t)r.hand[(size_t)i].defIdx].id;
        if (cur == "odcannon") continue; // never evict finisher
        cand.push_back(i);
    }
    if (cand.empty()) return;
    int slot = cand[(size_t)(rng() % cand.size())];
    r.hand[(size_t)slot].defIdx = want;
}

void FlagSynergy(Run &r) {
    auto c = Cards();
    bool stealth = r.st.has(overdrive::Tag::STEALTH);
    bool heat = r.st.has(overdrive::Tag::OVERHEAT);
    bool dmg = r.st.has(overdrive::Tag::DAMAGED);
    for (auto &h : r.hand) {
        std::string id = c[(size_t)h.defIdx].id;
        h.sealed = false;
        h.boosted = false;
        h.syn = "";
        if (id == "barrel" && dmg) {
            h.sealed = true;
            h.syn = "SEALED by DAMAGED";
        } else if (id == "chaff" && dmg) {
            // DAMAGED weakens evasion: not sealed, but debuff label
            h.syn = "DAMAGED: chaff weak (-30%)";
        } else if (id == "phantom" && stealth) {
            h.boosted = true;
            h.syn = "STEALTH: PHANTOM CRIT";
        } else if (id == "pile" && heat) {
            h.boosted = true;
            h.syn = "OVERHEAT: PILE x2 BLAST";
        } else if (id == "burner" && dmg) {
            h.boosted = true;
            h.syn = "DAMAGED:捨て身 counter+";
        } else if (id == "odcannon" && r.st.charge >= 3) {
            h.boosted = true;
            h.syn = "CHARGE3: OD CANNON UNLOCK";
        } else if ((id == "graze" || id == "siphon") && r.st.charge < 3) {
            h.syn = "charges OD cannon";
        } else if (id == "reflect" && !r.st.sync) {
            h.syn = "SYNC opens A route";
        } else if (id == "debris" && !stealth) {
            h.syn = "STEALTH opens C route";
        }
        if (heat && (id == "reflect" || id == "barrel" || id == "chaff")) {
            if (!h.sealed) {
                if (!h.syn.empty()) h.syn += " / ";
                h.syn += "OVERHEAT: def HALF!";
            }
        }
    }
}

void DealHand(Run &r, std::mt19937 &rng) {
    r.hand.clear();
    if (r.phase >= 5) return;
    int n = r.st.scanNext ? 4 : 3;
    r.st.scanNext = false;
    // Candidate pool: all cards; odcannon only if CHARGE>=3.
    std::vector<int> pool;
    auto c = Cards();
    for (int i = 0; i < (int)c.size(); i++) {
        if (c[i].id == "odcannon" && r.st.charge < 3) continue;
        pool.push_back(i);
    }
    std::shuffle(pool.begin(), pool.end(), rng);
    // Guarantee: phase 5 with charge>=3 always offers odcannon.
    if (r.phase == 4 && r.st.charge >= 3) {
        int od = IdxOf("odcannon");
        if (std::find(pool.begin(), pool.end(), od) == pool.end()) pool.push_back(od);
        // force it into hand
        r.hand.push_back(HandCard{od});
        pool.erase(std::remove(pool.begin(), pool.end(), od), pool.end());
        n--;
    }
    for (int i = 0; i < n && i < (int)pool.size(); i++)
        r.hand.push_back(HandCard{pool[(size_t)i]});

    // ---- synergy-guaranteed draws (so combos actually appear) ----
    bool stealth = r.st.has(overdrive::Tag::STEALTH);
    bool heat = r.st.has(overdrive::Tag::OVERHEAT);
    if (stealth && r.phase >= 1 && (rng() % 100) < 65) InjectCard(r, "phantom", rng);
    if (heat && r.phase >= 1 && (rng() % 100) < 65) InjectCard(r, "pile", rng);
    if (!r.st.sync && r.phase <= 3 && (rng() % 100) < 45) InjectCard(r, "reflect", rng);
    if (r.st.charge < 3 && r.phase <= 3 && (rng() % 100) < 45) {
        InjectCard(r, (rng() % 2) ? "graze" : "siphon", rng);
    }
    if (!stealth && r.phase <= 2 && (rng() % 100) < 35) InjectCard(r, "debris", rng);
    FlagSynergy(r);
}

// Local ending judgement (stricter than common.hpp, no header edit).
// A: SYNC + (OD fired or CHARGE2+) = true ace route.
// B: DAMAGED/OVERHEAT brawler (priority when both B and C conditions hold).
// C: STEALTH phantom route. A-: clean but plain finish.
std::string LocalEnding(const Run &r) {
    bool hasS = r.st.has(overdrive::Tag::STEALTH);
    bool hasD = r.st.has(overdrive::Tag::DAMAGED) || r.st.has(overdrive::Tag::OVERHEAT);
    if (r.st.sync && (r.odUsed || r.st.charge >= 2)) return "A";
    if (r.odUsed && r.st.sync) return "A";
    if (hasD) return "B";
    if (hasS) return "C";
    return "A-";
}

const char *EndingBlurb(const std::string &e) {
    if (e == "A") return "True ACE: SYNC + overdrive. Flawless return.";
    if (e == "A-") return "Clean finish, no SYNC. Solid but plain.";
    if (e == "B") return "Scrap HERO: OVERHEAT/DAMAGED brawler finish.";
    if (e == "C") return "Ghost route: STEALTH phantom finish.";
    return "";
}

// Apply pick, advance phase. Returns gained score.
int ApplyPick(Run &r, int handPos) {
    auto c = Cards();
    HandCard h = r.hand[(size_t)handPos];
    std::string id = c[(size_t)h.defIdx].id;
    bool stealth = r.st.has(overdrive::Tag::STEALTH);
    bool heat = r.st.has(overdrive::Tag::OVERHEAT);
    bool dmg = r.st.has(overdrive::Tag::DAMAGED);
    int gain = 0;
    std::string msg;
    char buf[160];

    if (id == "barrel") {
        gain = 100;
        msg = "BARREL ROLL! stable +100";
    } else if (id == "graze") {
        r.st.charge = std::min(5, r.st.charge + 1);
        gain = 120;
        msg = "GRAZE DIVE! CHARGE+1";
    } else if (id == "reflect") {
        r.st.sync = true;
        gain = 120;
        msg = "REFLECT! SYNC gained (A route)";
    } else if (id == "debris") {
        r.st.addTag(overdrive::Tag::STEALTH);
        gain = 120;
        msg = "SMOKE! STEALTH gained";
    } else if (id == "burner") {
        r.st.addTag(overdrive::Tag::OVERHEAT);
        r.st.addTag(overdrive::Tag::DAMAGED);
        gain = 150;
        msg = "BURNER! OVERHEAT+DAMAGED";
    } else if (id == "chaff") {
        r.st.densityDown = true;
        gain = 100 + 50;
        msg = "CHAFF! density DOWN +150";
    } else if (id == "siphon") {
        r.st.charge = std::min(5, r.st.charge + 1);
        gain = 120;
        msg = "SIPHON! CHARGE+1";
    } else if (id == "phantom") {
        if (stealth) {
            gain = 460;
            r.phantomCrits++;
            msg = "PHANTOM! STEALTH crit +460";
        } else {
            gain = 80;
            msg = "phantom fizzle +80 (needs STEALTH)";
        }
    } else if (id == "limiter") {
        r.st.addTag(overdrive::Tag::DAMAGED);
        r.st.limiter = true;
        gain = 60;
        msg = "LIMITER OFF! DAMAGED, next x2";
    } else if (id == "pile") {
        if (heat) {
            gain = 350;
            r.pileBlasts++;
            msg = "PILE BUNKER! OVERHEAT blast +350";
        } else {
            gain = 90;
            msg = "pile poke +90 (needs OVERHEAT)";
        }
    } else if (id == "scan") {
        r.st.scanNext = true;
        gain = 80;
        msg = "SCAN! next hand 4 cards";
    } else if (id == "odcannon") {
        r.st.charge = 0;
        r.odUsed = true;
        gain = 600;
        msg = "OVERDRIVE!! CHARGE3 spent +600";
    }

    // ---- design.md synergy modifiers ----
    if (heat) {
        bool isAtk = (id == "pile" || id == "burner" || id == "phantom" || id == "odcannon");
        bool isDef = (id == "barrel" || id == "reflect" || id == "chaff");
        if (isAtk && (id == "pile" || id == "odcannon")) {
            // pile/OD already carry big numbers; OVERHEAT x2 handled via pileBlasts
            // path: pile base 350 is the tuned value, keep as-is to avoid runaway.
        } else if (isAtk) {
            gain *= 2;
            msg += " [OVERHEAT ATK x2]";
        } else if (isDef) {
            gain /= 2;
            msg += " [OVERHEAT def HALF]";
        }
    }
    if (dmg) {
        if (id == "pile") {
            gain += 80;
            msg += " [DAMAGED counter+]";
        } else if (id == "burner") {
            gain += 50;
            msg += " [捨て身 +50]";
        } else if (id == "chaff") {
            gain = (gain * 7) / 10;
            msg += " [DAMAGED evade -30%]";
        }
    }

    if (r.st.limiter && id != "limiter") {
        gain *= 2;
        r.st.limiter = false;
        msg += " [x2 LIMITER]";
    }
    r.score += gain;
    r.picks[id]++;
    snprintf(buf, sizeof(buf), "P%d %s", r.phase + 1, msg.c_str());
    r.log.push_back(buf);
    if (r.log.size() > 4) r.log.erase(r.log.begin());
    r.lastAction = msg;

    r.phase++;
    if (r.phase >= 5) {
        r.ending = LocalEnding(r);
    }
    return gain;
}

// ---- auto-sim policy (tuned so A/B/C all reachable; stratified demo) ----
int PolicyPick(Run &r, std::mt19937 &rng, int strat) {
    auto c = Cards();
    int best = -1, bestScore = -999;
    for (int i = 0; i < (int)r.hand.size(); i++) {
        if (r.hand[(size_t)i].sealed) continue;
        std::string id = c[(size_t)r.hand[(size_t)i].defIdx].id;
        int v = 10 + (int)(rng() % 5);
        if (id == "odcannon") v = (r.phase == 4) ? 200 : 100;
        else if (id == "pile")
            v = r.st.has(overdrive::Tag::OVERHEAT) ? 90 : 10;
        else if (id == "phantom")
            v = r.st.has(overdrive::Tag::STEALTH) ? 70 : 12;
        else if (id == "reflect")
            v = r.st.sync ? 22 : (r.phase <= 2 ? 70 : 45);
        else if (id == "debris")
            v = r.st.has(overdrive::Tag::STEALTH) ? 20 : 45;
        else if (id == "graze" || id == "siphon")
            v = (r.st.charge < 3) ? (r.phase >= 2 ? 80 : 65) : 25;
        else if (id == "burner")
            v = (!r.st.has(overdrive::Tag::OVERHEAT) && r.phase >= 1 && r.phase <= 3) ? 60 : 18;
        else if (id == "scan")
            v = (r.phase < 3) ? 45 : 15;
        else if (id == "chaff")
            v = r.st.has(overdrive::Tag::DAMAGED) ? 18 : 32;
        else if (id == "limiter")
            v = 20;
        else if (id == "barrel")
            v = 25;
        // strat for demo spread: 0=A-lean 1=B-lean 2=C-lean
        if (strat == 0) {
            if (id == "reflect" || id == "graze" || id == "siphon") v += 25;
        } else if (strat == 1) {
            if (id == "burner" || id == "pile") v += 25;
        } else if (strat == 2) {
            if (id == "debris" || id == "phantom") v += 25;
        }
        if (v > bestScore) {
            bestScore = v;
            best = i;
        }
    }
    return best < 0 ? 0 : best;
}

struct SimOut {
    int a = 0, b = 0, c = 0, aminus = 0;
    double avgScore = 0;
    double avgA = 0, avgB = 0, avgC = 0;
    double syncRate = 0, odRate = 0, critRate = 0, blastRate = 0;
    std::map<std::string, int> picks;
    std::map<std::string, double> scoreWhenPicked; // avg run score when card picked
    std::vector<std::string> notes;
};

SimOut AutoSimN(int N) {
    SimOut o;
    std::mt19937 rng(777);
    long total = 0, totA = 0, totB = 0, totC = 0;
    long syncN = 0, odN = 0, critN = 0, blastN = 0;
    std::map<std::string, long> sumScore;
    int stratCount[3] = {0, 0, 0};
    int stratEnd[3][4] = {};
    for (int k = 0; k < N; k++) {
        int strat = k % 3;
        stratCount[strat]++;
        Run r;
        DealHand(r, rng);
        while (r.phase < 5) {
            int p = PolicyPick(r, rng, strat);
            ApplyPick(r, p);
            if (r.phase < 5) DealHand(r, rng);
        }
        total += r.score;
        int ei = (r.ending == "A") ? 0 : (r.ending == "B") ? 1 : (r.ending == "C") ? 2 : 3;
        stratEnd[strat][ei]++;
        if (r.ending == "A") { o.a++; totA += r.score; }
        else if (r.ending == "B") { o.b++; totB += r.score; }
        else if (r.ending == "C") { o.c++; totC += r.score; }
        else { o.aminus++; }
        if (r.st.sync) syncN++;
        if (r.odUsed) odN++;
        if (r.phantomCrits > 0) critN++;
        if (r.pileBlasts > 0) blastN++;
        for (auto &kv : r.picks) {
            o.picks[kv.first]++;
            sumScore[kv.first] += r.score;
        }
    }
    o.avgScore = total / (double)N;
    o.avgA = o.a ? totA / (double)o.a : 0;
    o.avgB = o.b ? totB / (double)o.b : 0;
    o.avgC = o.c ? totC / (double)o.c : 0;
    o.syncRate = syncN * 100.0 / N;
    o.odRate = odN * 100.0 / N;
    o.critRate = critN * 100.0 / N;
    o.blastRate = blastN * 100.0 / N;
    for (auto &kv : o.picks)
        o.scoreWhenPicked[kv.first] = sumScore[kv.first] / (double)kv.second;

    // Balance notes (dynamic)
    char buf[256];
    snprintf(buf, sizeof(buf), "%d runs: A=%d A-=%d B=%d C=%d | avg %.0f (A%.0f/B%.0f/C%.0f)",
             N, o.a, o.aminus, o.b, o.c, o.avgScore, o.avgA, o.avgB, o.avgC);
    o.notes.push_back(buf);
    snprintf(buf, sizeof(buf), "SYNC %.0f%% OD %.0f%% PH-crit %.0f%% PILE-blast %.0f%%",
             o.syncRate, o.odRate, o.critRate, o.blastRate);
    o.notes.push_back(buf);
    double pileAvg = o.scoreWhenPicked.count("pile") ? o.scoreWhenPicked["pile"] : 0;
    double phAvg = o.scoreWhenPicked.count("phantom") ? o.scoreWhenPicked["phantom"] : 0;
    snprintf(buf, sizeof(buf), "Run score w/ PILE: %.0f vs w/ PHANTOM: %.0f.", pileAvg, phAvg);
    o.notes.push_back(buf);
    if (o.b >= N * 45 / 100)
        o.notes.push_back("TUNE: BURNER->PILE line dominates. Cut PILE 450->350.");
    else if (pileAvg > phAvg + 120)
        o.notes.push_back("TUNE: OVERHEAT/PILE outshines STEALTH. Buff phantom 400->460.");
    else if (o.a < N * 15 / 100)
        o.notes.push_back("TUNE: SYNC route rare. Boost REFLECT weight / keep SYNC.");
    else if (o.c < N * 10 / 100)
        o.notes.push_back("TUNE: C ending rare. Inject DEBRIS/PHANTOM earlier.");
    else if (o.odRate < 10)
        o.notes.push_back("TUNE: OD cannon rarely fires. Buff graze/siphon draw.");
    else {
        char sb[160];
        snprintf(sb, sizeof(sb), "STRAT A:(%d/%d/%d) B:(%d/%d/%d) C:(%d/%d/%d) each lean hits its route.",
                 stratEnd[0][0], stratEnd[0][1], stratEnd[0][2],
                 stratEnd[1][0], stratEnd[1][1], stratEnd[1][2],
                 stratEnd[2][0], stratEnd[2][1], stratEnd[2][2]);
        o.notes.push_back(sb);
    }
    (void)stratCount;
    return o;
}

// ---- drawing helpers (2D rects + text only) ----
void Bar(float x, float y, float w, float h, Color c) {
    DrawRectangle((int)x, (int)y, (int)w, (int)h, c);
}
void Box(float x, float y, float w, float h, Color fill, Color edge) {
    Bar(x, y, w, h, fill);
    DrawRectangleLines((int)x, (int)y, (int)w, (int)h, edge);
}
Color TagColor(overdrive::Tag t) {
    switch (t) {
    case overdrive::Tag::OVERHEAT: return ORANGE;
    case overdrive::Tag::STEALTH: return SKYBLUE;
    case overdrive::Tag::DAMAGED: return RED;
    case overdrive::Tag::SYNC: return GREEN;
    }
    return GRAY;
}

} // namespace

int main() {
    InitWindow(W, H, "BREAK THROUGH // OVERDRIVE - card_proto (synergy sim)");
    SetTargetFPS(60);

    std::mt19937 rng((unsigned)GetTime() * 7919u + 987654u);
    Run run;
    DealHand(run, rng);
    SimOut sim;
    bool showSim = false;
    std::string simMsg = "Press A: auto-simulate 500 runs";

    while (!WindowShouldClose()) {
        // ---- input: 1-4 keys ----
        if (run.phase < 5) {
            for (int k = 0; k < (int)run.hand.size() && k < 4; k++) {
                if (IsKeyPressed(KEY_ONE + k) && !run.hand[(size_t)k].sealed) {
                    ApplyPick(run, k);
                    if (run.phase < 5) DealHand(run, rng);
                }
            }
            // ---- input: click ----
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 m = GetMousePosition();
                int n = (int)run.hand.size();
                float cw = 290, chh = 340, gap = 16;
                float tw = n * cw + (n - 1) * gap;
                float x0 = (W - tw) / 2, y0 = 210;
                // sim button / restart button hit first
                Rectangle simBtn{(float)W - 330, (float)H - 64, 150, 40};
                Rectangle rstBtn{(float)W - 165, (float)H - 64, 140, 40};
                if (CheckCollisionPointRec(m, simBtn)) {
                    sim = AutoSimN(500);
                    showSim = true;
                } else if (CheckCollisionPointRec(m, rstBtn)) {
                    run = Run();
                    DealHand(run, rng);
                    showSim = false;
                } else {
                    for (int k = 0; k < n; k++) {
                        Rectangle rc{x0 + k * (cw + gap), y0, cw, chh};
                        if (CheckCollisionPointRec(m, rc) && !run.hand[(size_t)k].sealed) {
                            ApplyPick(run, k);
                            if (run.phase < 5) DealHand(run, rng);
                            break;
                        }
                    }
                }
            }
        } else {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 m = GetMousePosition();
                Rectangle simBtn{(float)W - 330, (float)H - 64, 150, 40};
                Rectangle rstBtn{(float)W - 165, (float)H - 64, 140, 40};
                if (CheckCollisionPointRec(m, simBtn)) {
                    sim = AutoSimN(500);
                    showSim = true;
                } else if (CheckCollisionPointRec(m, rstBtn)) {
                    run = Run();
                    DealHand(run, rng);
                    showSim = false;
                }
            }
        }
        if (IsKeyPressed(KEY_A)) {
            sim = AutoSimN(500);
            showSim = true;
        }
        if (IsKeyPressed(KEY_R)) {
            run = Run();
            DealHand(run, rng);
            showSim = false;
        }

        // ---- draw ----
        BeginDrawing();
        ClearBackground(Color{12, 14, 22, 255});

        // top bar
        Box(0, 0, W, 120, Color{20, 24, 36, 255}, DARKGRAY);
        DrawText("CARD SYNERGY SIM - pick 1 card per phase (click or 1-4)", 20, 12, 20, RAYWHITE);
        auto phases = Phases();
        // phase pips
        for (int i = 0; i < 5; i++) {
            Color pc = (i < run.phase) ? GREEN : (i == run.phase ? YELLOW : DARKGRAY);
            if (run.phase >= 5) pc = GREEN;
            Box(20 + i * 46, 42, 40, 26, pc, BLACK);
            char b[4];
            snprintf(b, sizeof(b), "P%d", i + 1);
            DrawText(b, 26 + i * 46, 48, 16, BLACK);
        }
        if (run.phase < 5)
            DrawText(phases[(size_t)run.phase].name.c_str(), 270, 44, 20, YELLOW);
        else
            DrawText(TextFormat("RUN COMPLETE - Ending %s", run.ending.c_str()), 270, 44, 22,
                    GOLD);
        // tag slots (max 2)
        DrawText("TAGS (max2):", 700, 16, 16, LIGHTGRAY);
        for (int i = 0; i < 2; i++) {
            if (i < (int)run.st.tags.size())
                Box(700 + i * 130, 38, 120, 30,
                    TagColor(run.st.tags[(size_t)i]), BLACK);
            else
                Box(700 + i * 130, 38, 120, 30, DARKGRAY, GRAY);
            const char *t = "EMPTY";
            if (i < (int)run.st.tags.size()) {
                std::string tn = overdrive::TagName(run.st.tags[(size_t)i]);
                DrawText(tn.c_str(), 706 + i * 130, 45, 16, BLACK);
            } else {
                DrawText(t, 706 + i * 130, 45, 16, GRAY);
            }
        }
        // charge + sync + score
        char cb[96];
        snprintf(cb, sizeof(cb), "CHARGE %d/3  %s  SYNC:%s  SCORE:%d", run.st.charge,
                 run.st.charge >= 3 ? "[OD READY]" : "", run.st.sync ? "ON" : "--",
                 run.score);
        DrawText(cb, 700, 76, 18, run.st.charge >= 3 ? GOLD : RAYWHITE);
        if (run.phase < 5) {
            DrawText(phases[(size_t)run.phase].op_text.c_str(), 20, 92, 16, LIGHTGRAY);
            // live ending forecast (local strict rule)
            std::string fc = LocalEnding(run);
            DrawText(TextFormat("FORECAST Ending %s: %s", fc.c_str(), EndingBlurb(fc)),
                     270, 70, 15, SKYBLUE);
        }

        // hand
        if (run.phase < 5) {
            int n = (int)run.hand.size();
            float cw = 290, chh = 340, gap = 16;
            float tw = n * cw + (n - 1) * gap;
            float x0 = (W - tw) / 2, y0 = 210;
            auto c = Cards();
            for (int k = 0; k < n; k++) {
                const HandCard &hc = run.hand[(size_t)k];
                const auto &d = c[(size_t)hc.defIdx];
                Color fill = Color{30, 34, 48, 255};
                Color edge = LIGHTGRAY;
                if (hc.sealed) {
                    fill = Color{40, 40, 44, 255};
                    edge = DARKGRAY;
                } else if (hc.boosted) {
                    edge = GREEN;
                    fill = Color{24, 48, 32, 255};
                }
                float x = x0 + k * (cw + gap);
                Box(x, y0, cw, chh, fill, edge);
                if (hc.boosted) DrawRectangleLinesEx(
                    Rectangle{x, y0, cw, chh}, 3, GREEN);
                char kn[8];
                snprintf(kn, sizeof(kn), "[%d]", k + 1);
                DrawText(kn, (int)x + 8, (int)y0 + 6, 18, GRAY);
                DrawText(d.name_en.c_str(), (int)x + 44, (int)y0 + 6, 19,
                         hc.sealed ? DARKGRAY : WHITE);
                DrawText(CardRule(d.id).c_str(), (int)x + 10, (int)y0 + 34, 16,
                         hc.sealed ? DARKGRAY : LIGHTGRAY);
                // effect / synergy line
                Color sc = hc.sealed ? MAROON
                           : hc.boosted ? GREEN
                                        : YELLOW;
                if (!hc.syn.empty())
                    DrawText(hc.syn.c_str(), (int)x + 10, (int)y0 + 60, 15, sc);
                // action text flavor
                DrawText(d.action_text.c_str(), (int)x + 10, (int)y0 + chh - 60, 18,
                         hc.sealed ? DARKGRAY : GOLD);
                DrawText(hc.sealed ? "SEALED - pick another" : "click / press key",
                         (int)x + 10, (int)y0 + chh - 32, 15, GRAY);
            }
        } else {
            // ending panel
            Box(300, 220, 560, 250, Color{24, 28, 44, 255}, GOLD);
            DrawText(TextFormat("ENDING %s", run.ending.c_str()), 340, 240, 44, GOLD);
            DrawText(EndingBlurb(run.ending), 340, 300, 17, RAYWHITE);
            DrawText(TextFormat("Final score: %d  (OD:%s SYNC:%s)", run.score,
                                run.odUsed ? "FIRED" : "--", run.st.sync ? "ON" : "--"),
                     340, 330, 20, YELLOW);
            const char *route = "";
            if (run.ending == "A") route = "Route: REFLECT>SYNC + GRAZE/SIPHON>OD. Ace!";
            else if (run.ending == "B") route = "Route: BURNER>OVERHEAT/DAMAGED>PILE. Scrap!";
            else if (run.ending == "C") route = "Route: DEBRIS>STEALTH>PHANTOM. Ghost!";
            else route = "Route: no tag focus. Try SYNC / HEAT / STEALTH lines.";
            DrawText(route, 340, 360, 15, SKYBLUE);
            DrawText("R: new run   A: auto-sim 500", 340, 400, 18, LIGHTGRAY);
        }

        // log
        DrawText("LOG:", 20, 570, 16, GRAY);
        for (int i = 0; i < (int)run.log.size(); i++)
            DrawText(run.log[(size_t)i].c_str(), 70, 570 + i * 20, 16, LIGHTGRAY);
        if (!run.lastAction.empty())
            DrawText(TextFormat("LAST: %s", run.lastAction.c_str()), 20, 545, 16, YELLOW);
        // synergy legend
        DrawText("Green=SYNERGY  Gray=SEALED  OVERHEAT: ATK x2 / DEF half", 20, 655, 15, GRAY);

        // sim panel (right-bottom)
        if (showSim) {
            Box(860, 360, 400, 230, Color{16, 22, 34, 255}, SKYBLUE);
            DrawText("AUTO-SIM 500 RUNS (A)", 875, 368, 18, SKYBLUE);
            int tot = std::max(1, sim.a + sim.aminus + sim.b + sim.c);
            struct E {
                const char *n;
                int v;
                Color col;
            };
            E es[4] = {{"A ", sim.a, GREEN},
                       {"A-", sim.aminus, DARKGREEN},
                       {"B ", sim.b, ORANGE},
                       {"C ", sim.c, SKYBLUE}};
            for (int i = 0; i < 4; i++) {
                DrawText(es[i].n, 875, 395 + i * 22, 16, RAYWHITE);
                float bw = 260.0f * es[i].v / tot;
                Bar(905, 395 + i * 22, bw, 16, es[i].col);
                DrawText(TextFormat("%d", es[i].v), 910 + (int)bw, 395 + i * 22, 16,
                         RAYWHITE);
            }
            for (int i = 0; i < (int)sim.notes.size() && i < 4; i++)
                DrawText(sim.notes[(size_t)i].c_str(), 875, 488 + i * 22, 12, YELLOW);
            (void)simMsg;
        } else {
            DrawText(simMsg.c_str(), 860, 560, 16, GRAY);
        }

        // buttons
        Box(W - 330, H - 64, 150, 40, Color{30, 60, 90, 255}, SKYBLUE);
        DrawText("[A] SIM x500", W - 318, H - 52, 18, WHITE);
        Box(W - 165, H - 64, 140, 40, Color{50, 50, 56, 255}, LIGHTGRAY);
        DrawText("[R] RESTART", W - 155, H - 52, 18, WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
