#pragma once
#include "raylib.h"
#include <vector>

extern Texture2D gTileTex[4];
extern bool gHasTile[4];
extern Texture2D gT_BandDark, gT_BandBlue, gT_GaugeBg, gT_GaugeBar;
extern Texture2D gT_HpBack, gT_HpBar, gT_Star, gT_Glow;
extern Texture2D gT_BSelf, gT_BFoe, gT_Cap, gT_BossBack;
extern Texture2D gT_Beam, gT_Sel, gT_SelW, gT_BossBat, gT_Ground, gT_PanelDark;

void TexDraw(Texture2D tt, float x, float y, float w, float h, Color tint);
void TexSolid(float x, float y, float w, float h, Color c);
void TexGlow(float cx, float cy, float r, Color c);
void TexGlow2(float cx, float cy, float r, Color c1, Color c2);
void TexDot(float cx, float cy, float r, Color c);
void TexRing(float cx, float cy, float r, Color c);
void TexStar(float x, float y, float s, Color c);
void TexDarkPanel(float x, float y, float w, float h, Color tint);
void TexBluePanel(float x, float y, float w, float h, Color tint);
void TexGradV(float x, float y, float w, float h, Color tp, Color bt);
void TexGradH(float x, float y, float w, float h, Color l, Color r);
void TexFrame(float x, float y, float w, float h, Color c);
void TexTri(float x0, float y0, float x1, float y1, float x2, float y2, Color c);
void DrawChipTile(Font font, int tileId, float x, float y, float w, float h, bool ghost);
void DrawMahjongTile(Font font, int tileId, float x, float y, float w, float h, bool ghost);
float DrawHandMahjong(Font font, const std::vector<int> &tiles, float x0, float y0, float tw, float th);
