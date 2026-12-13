#pragma once
#include "raylib.h"

// RES-FHD-1 Option B: logical 1280x720 framebuffer scaled to a 1920x1080 window.
// All game code keeps using logical W/H and ScreenMouse(); shot saves stay logical.
static const int SCREEN_LOGICAL_W = 1280;
static const int SCREEN_LOGICAL_H = 720;
static const int SCREEN_WINDOW_W = 1920;
static const int SCREEN_WINDOW_H = 1080;

void ScreenInit(const char *title);
void ScreenClose();
void ScreenBeginDraw();
void ScreenEndDraw();
Vector2 ScreenMouse();
void ScreenSaveShot(const char *name);
