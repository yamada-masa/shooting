#include "texdraw.hpp"
#include "forms.hpp"
#include "jp.hpp"
#include <cstdio>

// ---- 隠し論理: 34種 (表記はチップのみ) ----
static Color ChipColor(int c) {
    if (c == 0) return Color{200, 50, 55, 255};
    if (c == 1) return Color{50, 110, 220, 255};
    if (c == 2) return Color{45, 165, 95, 255};
    return Color{150, 90, 230, 255};
}
static Color ChipDark(int c) {
    if (c == 0) return Color{90, 18, 22, 255};
    if (c == 1) return Color{18, 40, 95, 255};
    if (c == 2) return Color{16, 70, 42, 255};
    return Color{60, 30, 110, 255};
}

Texture2D gTileTex[4] = {0};
bool gHasTile[4] = {false, false, false, false};

Texture2D gT_BandDark = {0}, gT_BandBlue = {0}, gT_GaugeBg = {0}, gT_GaugeBar = {0};
Texture2D gT_HpBack = {0}, gT_HpBar = {0}, gT_Star = {0}, gT_Glow = {0};
Texture2D gT_BSelf = {0}, gT_BFoe = {0}, gT_Cap = {0}, gT_BossBack = {0};
Texture2D gT_Beam = {0}, gT_Sel = {0}, gT_SelW = {0}, gT_BossBat = {0}, gT_Ground = {0}, gT_PanelDark = {0};
void TexDraw(Texture2D tt, float x, float y, float w, float h, Color tint) {
    if (tt.id == 0 || w <= 0 || h <= 0) return;
    DrawTexturePro(tt, {0, 0, (float)tt.width, (float)tt.height}, {x, y, w, h}, {0, 0}, 0, tint);
}
void TexSolid(float x, float y, float w, float h, Color c) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    // beam_v2: rows14-16 white core (rows2-5 mauve edge)
    Rectangle src = {0, 14, (float)gT_Beam.width, 3};
    DrawTexturePro(gT_Beam, src, {x, y, w, h}, {0, 0}, 0, c);
}
void TexGlow(float cx, float cy, float r, Color c) {
    if (gT_Glow.id == 0 || r <= 0) return;
    DrawTexturePro(gT_Glow, {0, 0, (float)gT_Glow.width, (float)gT_Glow.height}, {cx - r, cy - r, r * 2, r * 2}, {0, 0}, 0, c);
}
void TexGlow2(float cx, float cy, float r, Color c1, Color c2) { (void)c2; TexGlow(cx, cy, r, c1); }
void TexDot(float cx, float cy, float r, Color c) { TexGlow(cx, cy, r, c); }
void TexRing(float cx, float cy, float r, Color c) {
    if (gT_Cap.id != 0 && r > 0) { TexDraw(gT_Cap, cx - r, cy - r, r * 2, r * 2, c); return; }
    TexGlow(cx, cy, r, c);
}
void TexStar(float x, float y, float s, Color c) {
    if (gT_Star.id == 0 || s <= 0) return;
    DrawTexturePro(gT_Star, {0, 0, (float)gT_Star.width, (float)gT_Star.height}, {x, y, s, s}, {0, 0}, 0, c);
}
void TexDarkPanel(float x, float y, float w, float h, Color tint) {
    if (gT_BandDark.id != 0 && w > 0 && h > 0) {
        Rectangle src = {0, 8, (float)gT_BandDark.width, (float)(gT_BandDark.height - 16)};
        if (src.height < 1) src.height = (float)gT_BandDark.height;
        DrawTexturePro(gT_BandDark, src, {x, y, w, h}, {0, 0}, 0, tint);
    } else if (gT_PanelDark.id != 0 && w > 0 && h > 0) TexDraw(gT_PanelDark, x, y, w, h, tint); else TexSolid(x, y, w, h, tint);
}
void TexBluePanel(float x, float y, float w, float h, Color tint) {
    if (gT_BandBlue.id != 0 && w > 0 && h > 0) {
        Rectangle src = {0, 8, (float)gT_BandBlue.width, (float)(gT_BandBlue.height - 16)};
        if (src.height < 1) src.height = (float)gT_BandBlue.height;
        DrawTexturePro(gT_BandBlue, src, {x, y, w, h}, {0, 0}, 0, tint);
    } else if (gT_PanelDark.id != 0 && w > 0 && h > 0) TexDraw(gT_PanelDark, x, y, w, h, tint); else TexSolid(x, y, w, h, tint);
}
void TexGradV(float x, float y, float w, float h, Color tp, Color bt) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    const int N = 8;
    for (int i = 0; i < N; i++) {
        float t0 = (float)i / N, t1 = (float)(i + 1) / N;
        float m = (t0 + t1) * 0.5f;
        Color c = {(unsigned char)(tp.r + (bt.r - tp.r) * m), (unsigned char)(tp.g + (bt.g - tp.g) * m), (unsigned char)(tp.b + (bt.b - tp.b) * m), (unsigned char)(tp.a + (bt.a - tp.a) * m)};
        TexSolid(x, y + h * t0, w, h / N + 1, c);
    }
}
void TexGradH(float x, float y, float w, float h, Color l, Color r) {
    if (gT_Beam.id == 0 || w <= 0 || h <= 0) return;
    const int N = 8;
    for (int i = 0; i < N; i++) {
        float t0 = (float)i / N, t1 = (float)(i + 1) / N;
        float m = (t0 + t1) * 0.5f;
        Color c = {(unsigned char)(l.r + (r.r - l.r) * m), (unsigned char)(l.g + (r.g - l.g) * m), (unsigned char)(l.b + (r.b - l.b) * m), (unsigned char)(l.a + (r.a - l.a) * m)};
        TexSolid(x + w * t0, y, w / N + 1, h, c);
    }
}
void TexFrame(float x, float y, float w, float h, Color c) {
    bool gold = (c.r == 255 && c.g == 215 && c.b == 0) || (c.r == 255 && c.g == 215 && c.b == 90);
    if (gold && gT_Sel.id != 0 && w >= 200 && h >= 120) { TexDraw(gT_Sel, x, y, w, h, c); return; }
    if (gT_SelW.id != 0 && w >= 200 && h >= 120) { TexDraw(gT_SelW, x, y, w, h, (c.r == 255 && c.g == 255 && c.b == 255) ? WHITE : c); return; }
    TexSolid(x, y, w, 3, c); TexSolid(x, y + h - 3, w, 3, c); TexSolid(x, y, 3, h, c); TexSolid(x + w - 3, y, 3, h, c);
}
void TexTri(float x0, float y0, float x1, float y1, float x2, float y2, Color c) {
    float ymin = y0; if (y1 < ymin) ymin = y1; if (y2 < ymin) ymin = y2;
    float ymax = y0; if (y1 > ymax) ymax = y1; if (y2 > ymax) ymax = y2;
    if (ymax <= ymin) return;
    const int N = 12;
    for (int i = 0; i < N; i++) {
        float ya = ymin + (ymax - ymin) * i / N;
        float yb = ymin + (ymax - ymin) * (i + 1) / N;
        float xs[3] = {x0, x1, x2}, ys[3] = {y0, y1, y2};
        float xl = 1e9, xr = -1e9;
        float ym = (ya + yb) * 0.5f;
        for (int e = 0; e < 3; e++) {
            float ax = xs[e], ay = ys[e], bx = xs[(e + 1) % 3], by = ys[(e + 1) % 3];
            if ((ay <= ym && by > ym) || (by <= ym && ay > ym)) {
                float tt = (ym - ay) / (by - ay);
                float xi = ax + (bx - ax) * tt;
                if (xi < xl) xl = xi;
                if (xi > xr) xr = xi;
            }
        }
        if (xr > xl) TexSolid(xl, ya, xr - xl, yb - ya + 1, c);
    }
}

void DrawChipTile(Font font, int tileId, float x, float y, float w, float h, bool ghost) {
    int tc = TileColor(tileId);
    Color top = ChipColor(tc);
    if (ghost) top = Fade(top, 0.35f);
    if (tc >= 0 && tc < 4 && gHasTile[tc]) {
        Color tint = ghost ? Fade(WHITE, 0.45f) : WHITE;
        DrawTexturePro(gTileTex[tc], {0, 0, (float)gTileTex[tc].width, (float)gTileTex[tc].height}, {(float)(int)x, (float)(int)y, (float)(int)w, (float)(int)h}, {0, 0}, 0, tint);
    } else {
        TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), {16, 24, 52, 255});
        TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)(h * 0.28f)), top);
        TexFrame((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), ghost ? GRAY : WHITE);
    }
    jp::TextC(font, ColorName(tc), (int)(x + w / 2), (int)(y + 1), (int)(h * 0.2f), BLACK);
    // MJ-5: 指令の大字は英字化（A〜G）。数牌の一〜九と衝突させない。判定はTileNumのまま不変
    char big[16];
    if (tc == 3) { const char *abc[7] = {"A", "B", "C", "D", "E", "F", "G"}; int n = TileNum(tileId); snprintf(big, sizeof(big), "%s", abc[n >= 1 && n <= 7 ? n - 1 : 0]); }
    else snprintf(big, sizeof(big), "%s", KanjiNum(TileNum(tileId)));
    jp::TextC(font, big, (int)(x + w / 2), (int)(y + h * 0.28f), (int)(h * 0.42f), ghost ? GRAY : WHITE);
}
// ST-7: 全面麻雀モード用。同一矩形のまま牌表記に差し替え（紅＝萬子・蒼＝筒子・翡翠＝索子・指令＝字牌）
static const char *MahjongSuit(int c) {
    if (c == 0) return "萬";
    if (c == 1) return "筒";
    if (c == 2) return "索";
    return "字";
}
void DrawMahjongTile(Font font, int tileId, float x, float y, float w, float h, bool ghost) {
    int tc = TileColor(tileId), tn = TileNum(tileId);
    TexSolid((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), {240, 235, 220, 255});
    TexFrame((float)((int)x), (float)((int)y), (float)((int)w), (float)((int)h), ghost ? GRAY : BLACK);
    if (tc < 3) {
        char big[16]; snprintf(big, sizeof(big), "%s", KanjiNum(tn));
        jp::TextC(font, big, (int)(x + w / 2), (int)(y + 2), (int)(h * 0.45f), BLACK);
        jp::TextC(font, MahjongSuit(tc), (int)(x + w / 2), (int)(y + h * 0.55f), (int)(h * 0.3f), tc == 0 ? RED : (tc == 1 ? BLUE : GREEN));
    } else {
        const char *ji[7] = {"東", "南", "西", "北", "白", "發", "中"};
        jp::TextC(font, ji[tn - 1], (int)(x + w / 2), (int)(y + h * 0.2f), (int)(h * 0.5f), tn >= 5 ? RED : BLACK);
    }
}
float DrawHandMahjong(Font font, const std::vector<int> &tiles, float x0, float y0, float tw, float th) {
    std::vector<int> s = SortedTiles(tiles);
    float x = x0;
    for (size_t i = 0; i < s.size(); i++) {
        DrawChipTile(font, s[i], x, y0, tw, th, false);
        x += tw + 3;
    }
    if (s.empty()) jp::Text(font, "???", (int)x0, (int)(y0 + th / 3), 18, GRAY);
    return x;
}
