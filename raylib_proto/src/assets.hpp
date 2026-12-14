#pragma once
#include "raylib.h"

// Step4: asset ownership extracted from g1_side.cpp.
// Owns texture/audio globals loaded at startup plus SaveShot.
// gT_* and gTileTex/gHasTile load/unload stay in g1_side.cpp.

extern Texture2D texBg;
extern Texture2D texBgVoidCore;
extern Texture2D texLogo;
extern Texture2D texBoss;
extern Texture2D texBossBattle;
extern Texture2D texCgSink;
extern Texture2D texRina;
extern Texture2D texRival;
extern Texture2D texRinaSmile;
extern Texture2D texRinaAngry;
extern Texture2D texRinaSad;
extern Texture2D texRivalAngry;
extern Texture2D texRivalSmile;
extern Texture2D texRinaSerious;
extern Texture2D texNebula;
extern Texture2D texTileR;
extern Texture2D texTileB;
extern Texture2D texTileG;
extern Texture2D texTileP;
extern Texture2D texSelf;
extern Texture2D texEn0;
extern Texture2D texEn1;
extern Texture2D texEn2;
extern Texture2D texVignette;

extern bool hasBg;
extern bool hasBgVoidCore;
extern bool hasLogo;
extern bool hasBoss;
extern bool hasBossBattle;
extern bool hasCgSink;
extern bool hasRina;
extern bool hasRival;
extern bool hasRinaSmile;
extern bool hasRinaAngry;
extern bool hasRinaSad;
extern bool hasRivalAngry;
extern bool hasRivalSmile;
extern bool hasRinaSerious;
extern bool hasNebula;
extern bool hasTileR;
extern bool hasTileB;
extern bool hasTileG;
extern bool hasTileP;
extern bool hasSelf;
extern bool hasEn0;
extern bool hasEn1;
extern bool hasEn2;
extern bool hasVignette;

extern Sound seDecide;
extern Sound seDraft;
extern Sound seLaser;
extern Sound seBomb;
extern Sound seShow;
extern bool hasSeDecide;
extern bool hasSeDraft;
extern bool hasSeLaser;
extern bool hasSeBomb;
extern bool hasSeShow;

extern Music bgm;
extern bool hasBgm;
extern bool hasAudio;

void LoadAssets();
void UnloadAssets();
void SaveShot(const char *name);
