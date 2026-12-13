#pragma once
#include <vector>

// Step5a: GameState aggregation type. Currently declared for the split;
// g1_side.cpp still owns the actual main() locals. Migration to gs.*
// access happens in later Step5 sub-steps (5b..5f).
struct GameState {
    int hp = 100;
    int score = 0;
    int draftIdx = 0;
    std::vector<int> wall;
    std::vector<int> myTiles, bossTiles, thirdTiles, allyTiles;
};
