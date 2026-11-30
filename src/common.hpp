#pragma once

inline geode::Hook* g_hkCreateWithKey = nullptr;
inline geode::Hook* g_hkIntKeyToFrame = nullptr;

constexpr auto SHORT_ROD_ID = 15;
constexpr auto TALL_ROD_ID = 17;
constexpr auto ROD_BALL_ID = 37;

bool isRod(int id);
void enableHooks(bool enable);