#pragma once
#include <vector>

// Step5a: GameState aggregation type.
// Step5d: State enum + progression fields (st/stateT/frame/stageNo/timeAcc)
// are owned here as well.
enum State { ST_TITLE, ST_STORY, ST_FLY, ST_DRAFT, ST_ACTION, ST_BOSS, ST_SPECIAL, ST_DISCARD, ST_DEBRIEF, ST_ENDING, ST_GAMEOVER };

struct GameState {
    int hp = 100;
    int score = 0;
    int draftIdx = 0;
    std::vector<int> wall;
    std::vector<int> myTiles, bossTiles, thirdTiles, allyTiles;

    State st = ST_TITLE;
    float stateT = 0;
    int frame = 0;
    int stageNo = 1;
    float timeAcc = 0;

    // Step5e: mahjong draft/discard progression
    int offer[9] = {0};
    bool picked[9] = {false};
    int pickCount = 0, cursor = 4;
    float draftT = 0, confirmT = 0;
    bool confirmed = false;
    int confirmCool = 0;
    float discardT = 0;
    int discardCursor = 0;
    int discardTurnsLeft = 0;

    // Step5f: STG combat / supply state (video static locals and shot flags excluded)
    float px = 240, py = 360;
    float shootT = 0, spawnT = 0, capT = 3;
    int xp = 0; float xpTickT = 0;
    int shieldCharges = 0; float shieldRegenT = 0;
    float turretT = 0;
    float rearSpawnT = 6.0f, rearWarnT = 0; bool rearReady = false;
    int atkBoost = 0;
    float shieldT = 0, dodgeT = 0;
    int cmdStock = 0;
    float freezeT = 0;
    int barrierStock = 0;
    bool paused = false;
};
