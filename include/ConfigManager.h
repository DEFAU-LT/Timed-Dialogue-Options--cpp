#pragma once
#include "PCH.h"
#include "Utility.h"
#include <SimpleIni.h>

class ConfigManager {
public:
    static ConfigManager* GetSingleton() {
        static ConfigManager singleton;
        return &singleton;
    }

    void LoadConfigs();
    void SaveGlobalINI();

    // Global INI settings
    bool bEnabled = true;
    bool bDebugMode = false;
    float fGlobalTimerMultiplier = 1.0f;
    float fTimerPosY = 20.0f;
    float fTimerPosX = 50.0f;
    float fBarWidth = 400.0f;
    float fBarHeight = 7.0f;
    std::string sBarColor = "#FFFFFF";

    // Modder-defined topics: FormID -> seconds
    std::unordered_map<RE::FormID, float> timedTopics;

private:
    ConfigManager() = default;
    ~ConfigManager() = default;
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    void LoadGlobalINI();
    void LoadModderData();
};