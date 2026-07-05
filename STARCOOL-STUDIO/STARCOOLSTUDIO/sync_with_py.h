#pragma once

#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include "../include.h"
#include "json.hpp"

using json = nlohmann::json;

#define FIFO_PATH "C:/" PACKAGE_NAME "/imgui/sync"

inline std::map<std::string, bool> sync_bool = {
    {"bAIM", false},
    {"bAIM_IgnoreBots", false},
    {"bAIM_CheckVisibility", false},
    {"bAIM_IgnoreKnocked", false},
    {"bAIM_SnapLine", false},
    {"bAIM_DrawFov", false},
    {"bAIM_NoTargetHideFov", false},

    {"bESP", false},
    {"bESP_Line", false},
    {"bESP_LineBots", false},
    {"bESP_Skeleton", false},
    {"bESP_Box", false},
    {"bESP_Health", false},
    {"bESP_Name", false},
    {"bESP_Distance", false},
    {"bESP_TeamID", false},
    {"bESP_DangerCircle", false},
    {"bESP_Count", false},
    {"bWall", true},

    {"bBulletTrack", false},
    {"bXray", false},
    {"bSkinHack", false},
    {"bSpeed", false},
    {"bSlide", false},
    {"bNoRecoil", false},
    {"bNoSpread", false},
    {"bLessRecoil", true},
};

inline std::map<std::string, float> sync_float = {
    {"fAIM_Fov", 100.0f},
    {"fSpeed", 1.0f},
    {"fAIM_FovOffsetY", 1.0f},
    {"fESP_LineThickness", 1.0f},
    {"fAIM_SnapStrength", 0.1f},
    {"fBulletTrack_Probability", 70.0f},
    {"fHeight", 0.0f},
    {"fWidth", 0.0f}
};

inline std::map<std::string, int> sync_int = {
    {"iAIM_TargetBone", 1},
    {"iAIM_Trigger", 0},
    {"iESP_Point", 0},
    {"iBulletTrack_TargetBone", 0},
};

static const char* targetBone[] = { "Head", "Chest", "L Hand", "R Hand", "L Foot", "R Foot", "Pelvis" };
static const char* aimbotTrigger[] = { "Aim+Shoot", "Aim", "Shoot", "Always" };
static const char* espPoint[] = { "Bottom", "Center", "Top" };

inline void sync_with_py() {
    json j = json::object();
    
    for (const auto& pair : sync_bool)  j[pair.first] = pair.second;
    for (const auto& pair : sync_float) j[pair.first] = pair.second;
    for (const auto& pair : sync_int)   j[pair.first] = pair.second;
    
    std::string serialized = j.dump();
    
    std::ofstream file(FIFO_PATH);
    if (file.is_open()) {
        file << serialized << std::endl;
        file.close();
    }
}
