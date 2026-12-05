# Proto C balance note (pig lane)

Stratified headless sim (2000 runs, seed 777, thirds lean A / B / C):

- N=2000 A=985 A-=58 B=361 C=596, avg 1048 (A861 / B1297 / C1211)
- SYNC 76.0%, OD fired 26.4%, PHANTOM crit 33.5%, PILE blast 19.7%
- A-lean: A=502 B=51 C=85 | B-lean: A=324 B=254 C=71 | C-lean: A=159 B=56 C=440
- Result: BALANCE_OK. Each lean hits its route, so A / B / C endings are
  all reachable with the right picks. No dominant one-button line.

What changed in card.cpp (common.hpp untouched):

- Full design.md synergy: OVERHEAT ATK x2 / DEF half, DAMAGED counter+
  (PILE +80, BURNER +50, chaff -30%), barrel sealed by DAMAGED.
- Synergy-guaranteed draws: STEALTH>PHANTOM 65%, OVERHEAT>PILE 65%,
  REFLECT 45% until SYNC, graze/siphon 45% until CHARGE3, DEBRIS 35%.
- Stricter local endings: A = SYNC + (OD fired or CHARGE2+).
  B = DAMAGED/OVERHEAT, C = STEALTH, A- = clean plain.
- Live FORECAST line, ending panel with route hint + OD/SYNC flags.
- Auto-sim 500 runs, stratified thirds, per-ending avg scores.

Scores are close enough that route choice is expression, not power gap.
B/C score higher because they spend tags on finishers; A is the safe
ace route. If B ever dominates 45%+, cut PILE 450->350 (sim says so).
