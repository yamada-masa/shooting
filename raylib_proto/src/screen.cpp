#include "screen.hpp"
#include <algorithm>
#include <cmath>

static RenderTexture2D sScreenRT;
static bool sScreenReady = false;

static void ScreenRect(float *dx, float *dy, float *dw, float *dh, float *scale) {
    float s = std::min((float)SCREEN_WINDOW_W / SCREEN_LOGICAL_W,
                       (float)SCREEN_WINDOW_H / SCREEN_LOGICAL_H);
    float w = SCREEN_LOGICAL_W * s, h = SCREEN_LOGICAL_H * s;
    if (dx) *dx = (SCREEN_WINDOW_W - w) * 0.5f;
    if (dy) *dy = (SCREEN_WINDOW_H - h) * 0.5f;
    if (dw) *dw = w;
    if (dh) *dh = h;
    if (scale) *scale = s;
}

void ScreenInit(const char *title) {
    InitWindow(SCREEN_WINDOW_W, SCREEN_WINDOW_H, title);
    sScreenRT = LoadRenderTexture(SCREEN_LOGICAL_W, SCREEN_LOGICAL_H);
    sScreenReady = true;
}

void ScreenClose() {
    if (sScreenReady) UnloadRenderTexture(sScreenRT);
    sScreenReady = false;
}

void ScreenBeginDraw() {
    BeginTextureMode(sScreenRT);
}

void ScreenEndDraw() {
    EndTextureMode();
    float dx, dy, dw, dh;
    ScreenRect(&dx, &dy, &dw, &dh, nullptr);
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(sScreenRT.texture,
                   Rectangle{0, 0, (float)SCREEN_LOGICAL_W, (float)-SCREEN_LOGICAL_H},
                   Rectangle{dx, dy, dw, dh}, Vector2{0, 0}, 0, WHITE);
    EndDrawing();
}

Vector2 ScreenMouse() {
    Vector2 m = GetMousePosition();
    float dx, dy, s;
    ScreenRect(&dx, &dy, nullptr, nullptr, &s);
    if (s <= 0) return m;
    return Vector2{(m.x - dx) / s, (m.y - dy) / s};
}

void ScreenSaveShot(const char *name) {
    if (!sScreenReady) return;
    Image img = LoadImageFromTexture(sScreenRT.texture);
    ImageFlipVertical(&img);
    ExportImage(img, TextFormat("shots/%s", name));
    UnloadImage(img);
}
