# Proto A self-play fun check (code + headless test, 2026-12-05)

Target: `raylib_proto/src/main.cpp` (overdrive) + `common.hpp`.
Method: no display link yet (GLFW configure pending), so code walk + headless logic test
(`proto1/protoA_logic_test.cpp` → PASS: 12 cards, 5 phases, tag cap 2, A/B/C/A-).

## Scores (5-point scale, docs/fun_review.md)

1. **危機感 4/5** — AUTO 9s builds bullets (want=30×density, max 380), then full stop to
   x0.05 + WARNING banner. Clear dread beat. Minus: front-loaded spawn may look thin at P1.
2. **選択の意味 5/5** — every pick writes a tag/charge/sync/scan/density flag; hand shows
   synergy labels (STEALTH CRIT, OVERHEAT BLAST, SYNC opens A, charges OD, SEALED by
   DAMAGED). Phantom is rare without STEALTH, OD guaranteed at P5 with CHARGE3.
3. **爽快の落差 4/5** — bullets.clear() on pick + burst + timeScale back to 1.0 + action
   text. Minus: per-card 3D action is thin (beam only for odcannon/reflect, roll for
   barrel); cine work belongs to Proto B.
4. **2周目欲 4/5** — 4 endings via EndingFor (A: sync+charge / B: heat or damage /
   C: stealth / A- plain) all reachable; sealed-barrel and synergy labels invite reruns.
   Minus: A- feels like a consolation, needs a hook line.
5. **箱でも伝わるか 4/5** — boxes/spheres/cylinders only, phase-specific enemy layouts
   (fleet / debris+laser / rival / fortress / core), HUD tags + CHARGE + LAST. Minus: no
   letterbox/flash emphasis on the slow-mo moment yet.

## One fix (lowest axis is a tie at 4; pick crisis readability)
Add a phase banner + enemy layout change already present per phase, but P1's opening
spawn is sparse (30×1.0 trickle). Bump P1 opening density so the PV 0–8s grab lands:
in `SpawnBullets`, raise P1 want from 30 to ~45 for the first 3 seconds of AUTO.
One-line tune, no asset cost.

## Traceability
- Logic test: `proto1/protoA_logic_test.cpp` PASS (cards/phases/tags/endings).
- Syntax: `main.cpp` SYNTAX_OK vs fetched raylib headers.
- Full link: OK 2026-12-05 (build2, Ninja, MinGW GCC 16.2). overdrive.exe + card_proto.exe +
  cine_proto.exe all link. First-time raylib 5.5 fetch needs
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 under CMake 4.4. Windowed launch still needs a
  display (headless env, not smoke-run here).
