#include "ConfigManager.h"

void ConfigManager::LoadConfigs() {
    LoadGlobalINI();
    LoadModderData();
}

void ConfigManager::SaveGlobalINI() {
    CSimpleIniA ini;
    ini.SetUnicode();
    
    
    ini.SetBoolValue("Settings", "bEnabled", bEnabled);
    ini.SetBoolValue("Settings", "bDebugMode", bDebugMode);
    ini.SetDoubleValue("Settings", "fGlobalTimerMultiplier", static_cast<double>(fGlobalTimerMultiplier));
    ini.SetDoubleValue("Settings", "fTimerPosY", (double)fTimerPosY);
    ini.SetDoubleValue("Settings", "fTimerPosX", (double)fTimerPosX);
    ini.SetDoubleValue("Settings", "fBarWidth", (double)fBarWidth);
    ini.SetDoubleValue("Settings", "fBarHeight", (double)fBarHeight);
    ini.SetValue("Settings", "sBarColor", sBarColor.c_str());
    
    
    ini.SaveFile(L"Data/SKSE/Plugins/TDO_Global.ini");
}

void ConfigManager::LoadGlobalINI() {
    CSimpleIniA ini;
    ini.SetUnicode();
    
    const char* iniPath = "Data/SKSE/Plugins/TDO_Global.ini";
    SI_Error rc = ini.LoadFile(iniPath);

    if (rc < 0) {
        // if the ini doesn't exist, create one
        logger::info("Global INI not found. Creating default...");
        ini.SetBoolValue("Settings", "bEnabled", true);
        ini.SetBoolValue("Settings", "bDebugMode", false);
        ini.SetDoubleValue("Settings", "fGlobalTimerMultiplier", 1.0);
        ini.SetDoubleValue("Settings", "fTimerPosX", 50.0);
        ini.SetDoubleValue("Settings", "fTimerPosY", 20.0);
        ini.SetDoubleValue("Settings", "fBarWidth", 400.0);
        ini.SetDoubleValue("Settings", "fBarHeight", 7.0);
        ini.SetValue("Settings", "sBarColor", "#FFFFFF");
        ini.SaveFile(iniPath);

        bEnabled = true;
        bDebugMode = false;
        fGlobalTimerMultiplier = 1.0f;
        fTimerPosX = 50.0f;
        fTimerPosY = 20.0f;
        fBarWidth = 400.0f;
        fBarHeight = 7.0f;
        sBarColor = "#FFFFFF";
    } else {
        // Read values from existing file
        bEnabled = ini.GetBoolValue("Settings", "bEnabled", true);
        bDebugMode = ini.GetBoolValue("Settings", "bDebugMode", false);
        fGlobalTimerMultiplier = static_cast<float>(ini.GetDoubleValue("Settings", "fGlobalTimerMultiplier", 1.0));
        fTimerPosX = (float)ini.GetDoubleValue("Settings", "fTimerPosX", 50.0);
        fTimerPosY = (float)ini.GetDoubleValue("Settings", "fTimerPosY", 20.0);
        fBarWidth = (float)ini.GetDoubleValue("Settings", "fBarWidth", 400.0);
        fBarHeight = (float)ini.GetDoubleValue("Settings", "fBarHeight", 7.0);
        sBarColor = ini.GetValue("Settings", "sBarColor", "#FFFFFF");
        logger::info("Global INI loaded successfully. Debug mode: {} enabled: {}", bDebugMode, bEnabled);
    }
}

void ConfigManager::LoadModderData() {
    timedTopics.clear();
    
    std::filesystem::path configDir("Data/SKSE/Plugins/TDO_Data");
    
    if (!std::filesystem::exists(configDir)) {
        std::filesystem::create_directories(configDir);
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(configDir)) {
        
        if (entry.path().extension().string() == ".txt") { 
            std::ifstream file(entry.path());
            std::string line;
            while (std::getline(file, line)) {
                if (line.empty() || line.starts_with('#') || line.starts_with(';')) continue;

                std::istringstream iss(line);
                std::string hexFormID, durationStr;
                
                if (std::getline(iss, hexFormID, '=') && std::getline(iss, durationStr)) {
                    try {
                        RE::FormID formID = std::stoul(hexFormID, nullptr, 16);
                        float duration = std::stof(durationStr);
                        timedTopics[formID] = duration;
                        logger::info("Loaded Timed Topic: {:X} ({} seconds)", formID, duration);
                    } catch (...) {
                        logger::error("Failed to parse line: {}", line);
                    }
                }
            }
        }
    }
}