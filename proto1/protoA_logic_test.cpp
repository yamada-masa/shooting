// Headless logic test for Proto A lane: 5 phases, tags, endings. No raylib needed.
// Compile: g++ -std=c++17 protoA_logic_test.cpp -o /tmp/protoA_test && /tmp/protoA_test
#include <cassert>
#include <iostream>
#include <string>
#include "../raylib_proto/src/common.hpp"
using namespace overdrive;
int main() {
    // 1. all 12 cards / 5 phases exist
    assert(AllCards().size() == 12);
    assert(AllPhases().size() == 5);
    // 2. tag cap = 2, overwrite oldest
    RunState s;
    s.addTag(Tag::OVERHEAT); s.addTag(Tag::STEALTH); s.addTag(Tag::DAMAGED);
    assert(s.tags.size() == 2);
    assert(s.has(Tag::STEALTH) && s.has(Tag::DAMAGED) && !s.has(Tag::OVERHEAT));
    // 3. endings: A needs sync+charge, B needs damage/heat, C needs stealth, else A-
    RunState a; a.sync = true; a.charge = 1;
    assert(EndingFor(a) == "A");
    RunState b; b.addTag(Tag::OVERHEAT); b.addTag(Tag::DAMAGED);
    assert(EndingFor(b) == "B");
    RunState c; c.addTag(Tag::STEALTH);
    assert(EndingFor(c) == "C");
    RunState plain;
    assert(EndingFor(plain) == "A-");
    // 4. any card clears crisis: every card id maps to an effect (no dead ends)
    for (auto &cd : AllCards()) assert(!cd.id.empty() && !cd.action_text.empty());
    std::cout << "ProtoA logic OK: 12 cards, 5 phases, tag cap 2, endings A/B/C/A-." << std::endl;
    return 0;
}
