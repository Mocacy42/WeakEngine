// InputDefs.h
#pragma once

// 1. 定义统一的键码枚举
// 顺序不重要，但最好按逻辑分组
enum class KeyCode : short  {
    None = 0,

    // 字母 A-Z
    A = 1, B, C, D, E, F, G, H, I, J, K, L, M, 
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    // 数字 0-9
    D0 = 100, D1, D2, D3, D4, D5, D6, D7, D8, D9,

    // 功能键
    F1 = 200, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

    // 控制键
    Space = 300,
    Enter,
    Escape,
    Backspace,
    Tab,
    LeftShift, RightShift,
    LeftCtrl,  RightCtrl,
    LeftAlt,   RightAlt,

    // 方向键
    Up = 400, Down, Left, Right,

    // 鼠标 (也可以单独用 MouseButton 枚举，但放这里也行)
    MouseLeft = 500, MouseRight, MouseMiddle,

    Unknown = 9999
};