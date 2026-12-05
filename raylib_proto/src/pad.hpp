#pragma once
// コントローラー + キーボード 共通入力
// 方針: パッド優先、なければキーボード。XInput / DirectInput を意識せず raylib 層だけ使う。
#include "raylib.h"
#include <cmath>

namespace pad {

inline bool Any() { return IsGamepadAvailable(0); }
inline const char *Name() { return Any() ? GetGamepadName(0) : "キーボード"; }

// 左スティック + 十字 + WASD/矢印 をまとめた移動ベクトル (-1..1)
struct Move { float x, y; };

inline Move Get(float dead = 0.25f) {
    Move m{0, 0};
    if (Any()) {
        m.x = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
        m.y = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);
        if (fabsf(m.x) < dead) m.x = 0;
        if (fabsf(m.y) < dead) m.y = 0;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT)) m.x = -1;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) m.x = 1;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP)) m.y = -1;
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN)) m.y = 1;
    }
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) m.x = -1;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) m.x = 1;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) m.y = -1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) m.y = 1;
    return m;
}

// 決定: Aボタン / Z / Enter / Space / クリック
inline bool Decide() {
    if (Any()) {
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) return true;
        if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT)) return true; // START
    }
    return IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
           IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}
inline bool DecideDown() {
    if (Any()) {
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) return true;
    }
    return IsKeyDown(KEY_Z) || IsKeyDown(KEY_ENTER) || IsKeyDown(KEY_SPACE) ||
           IsMouseButtonDown(MOUSE_LEFT_BUTTON);
}
// キャンセル: Bボタン / X / Esc
inline bool Cancel() {
    if (Any() && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) return true;
    return IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE);
}
// 特殊: Yボタン / C (ボムや必殺に使う)
inline bool Special() {
    if (Any() && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_UP)) return true;
    return IsKeyPressed(KEY_C) || IsKeyPressed(KEY_LEFT_SHIFT);
}
// ポーズ: START / P
inline bool Pause() {
    if (Any() && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT)) return true;
    return IsKeyPressed(KEY_P);
}

} // namespace pad
