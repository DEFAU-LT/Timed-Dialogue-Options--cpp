#include "Utility.h"
#include "TimerManager.h"
#include "ConfigManager.h"
#include "DialogueWatcher.h"
#include "PrismaUI_API.h"
#include "json.hpp"
#include "Version.h" 

using json = nlohmann::json;
PRISMA_UI_API::IVPrismaUI1* PrismaUI = nullptr;
PrismaView g_TimedDialogueView = 0;
PrismaView g_SettingsView = 0;

void WritePrismaUIConfig()
{
    std::filesystem::path basePath = std::filesystem::current_path();
    std::filesystem::path targetPath = basePath / "Data" / "PrismaUI" / "PMCM";
    std::filesystem::create_directories(targetPath);
    std::filesystem::path filePath = targetPath / "TimedDialogueOptions.txt";

    json jsonContent = {
        { "id", "TimedDialogueOptions" },
        { "name", "Timed Dialogue Options" },
        { "pid", std::to_string(g_SettingsView) },
        { "desc", "Timed Dialogue Options settings." }
    };

    std::ofstream ofs(filePath, std::ios::trunc);
    if (ofs.is_open()) {
        ofs << jsonContent;
        ofs.close();
    }
}

void MessageHandler(SKSE::MessagingInterface::Message* a_msg) {
    
    switch (a_msg->type) {
        
        case SKSE::MessagingInterface::kPostLoad:
            break;
        case SKSE::MessagingInterface::kDataLoaded:
            {
                logger::info("kDataLoaded: Initializing framework components...");
                TimerManager::InstallHook();
                ConfigManager::GetSingleton()->LoadConfigs();
                DialogueWatcher::Register();  

                PrismaUI = static_cast<PRISMA_UI_API::IVPrismaUI1*>(
                    PRISMA_UI_API::RequestPluginAPI(PRISMA_UI_API::InterfaceVersion::V1)
                );

                if (PrismaUI) {
                    
                    g_TimedDialogueView = PrismaUI->CreateView("TDO/timer.html", [](PrismaView view) {
                        logger::info("Prisma UI: Timed Dialogue View Ready.");
                        auto config = ConfigManager::GetSingleton();
                        PrismaUI->InteropCall(view, "updateX", std::to_string(config->fTimerPosX).c_str());
                        PrismaUI->InteropCall(view, "updateY", std::to_string(config->fTimerPosY).c_str());
                        PrismaUI->InteropCall(view, "updateBarSize",
                            (std::to_string(config->fBarWidth) + "," + std::to_string(config->fBarHeight)).c_str());
                        PrismaUI->InteropCall(view, "updateBarColor", config->sBarColor.c_str());
                    });
                    g_SettingsView = PrismaUI->CreateView("TDO/settings.html", [](PrismaView view) {
                        logger::info("Settings View is ready.");
                        WritePrismaUIConfig();
                        
                        auto config = ConfigManager::GetSingleton();
                        json syncData = {
                            { "multiplier", config->fGlobalTimerMultiplier },
                            { "posX", config->fTimerPosX },
                            { "posY", config->fTimerPosY },
                            { "enabled", config->bEnabled },
                            { "debugMode", config->bDebugMode },
                            { "barWidth", config->fBarWidth },
                            { "barHeight", config->fBarHeight },
                            { "barColor", config->sBarColor }
                        };
                        PrismaUI->InteropCall(view, "syncSettings", syncData.dump().c_str());
                        PrismaUI->Hide(view);
                    });

                    PrismaUI->RegisterJSListener(g_SettingsView, "TDO_Bridge", [](const char* jsonParams) {
                        try {
                            auto data = json::parse(jsonParams);
                            std::string action = data.value("action", "");

                            if (action == "liveMove") {
                                std::string axis = data.value("axis", "Y");
                                std::string val = data.value("value", "20");
                                if (PrismaUI && g_TimedDialogueView) {
                                    if (axis == "X") {
                                        PrismaUI->InteropCall(g_TimedDialogueView, "updateX", val.c_str());
                                    } else {
                                        PrismaUI->InteropCall(g_TimedDialogueView, "updateY", val.c_str());
                                    }
                                }
                            }
                            else if (action == "save") {
                                auto config = ConfigManager::GetSingleton();
                                config->fGlobalTimerMultiplier = data.value("multiplier", 1.0f);
                                config->fTimerPosY = (float)data.value("posY", 20);
                                config->fTimerPosX = (float)data.value("posX", 50);
                                config->bDebugMode = data.value("debugMode", false);
                                config->fBarWidth = data.value("barWidth", 400.0f);
                                config->fBarHeight = data.value("barHeight", 7.0f);
                                config->sBarColor = data.value("barColor", std::string("#FFFFFF"));
                                bool wasEnabled = config->bEnabled;
                                config->bEnabled = data.value("enabled", true);
                                config->SaveGlobalINI();
                                if (wasEnabled && !config->bEnabled) {
                                    TimerManager::GetSingleton()->Reset();
                                }
                                if (PrismaUI && g_TimedDialogueView) {
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateX", std::to_string(config->fTimerPosX).c_str());
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateY", std::to_string(config->fTimerPosY).c_str());
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateBarSize",
                                        (std::to_string(config->fBarWidth) + "," + std::to_string(config->fBarHeight)).c_str());
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateBarColor", config->sBarColor.c_str());
                                }
                                logger::info("Settings saved. Enabled: {}, Debug: {}, Pos: ({}, {}), Multiplier: {}", 
                                    config->bEnabled, config->bDebugMode, config->fTimerPosX, config->fTimerPosY, config->fGlobalTimerMultiplier);
                            }
                            else if (action == "togglePreview") {
                                std::string state = data.value("value", "false");
                                if (PrismaUI && g_TimedDialogueView) {
                                    PrismaUI->InteropCall(g_TimedDialogueView, "setPreviewMode", state.c_str());
                                }
                            }
                            else if (action == "liveBarSize") {
                                float w = data.value("width", 400.0f);
                                float h = data.value("height", 7.0f);
                                if (PrismaUI && g_TimedDialogueView) {
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateBarSize",
                                        (std::to_string(w) + "," + std::to_string(h)).c_str());
                                }
                            }
                            else if (action == "liveBarColor") {
                                std::string color = data.value("value", "#FFFFFF");
                                if (PrismaUI && g_TimedDialogueView) {
                                    PrismaUI->InteropCall(g_TimedDialogueView, "updateBarColor", color.c_str());
                                }
                            }
                        } catch (const std::exception& e) {
                            logger::error("TDO Bridge Error: {}", e.what());
                        }
                    });
                }         
            }
            break;
        case SKSE::MessagingInterface::kNewGame:
        case SKSE::MessagingInterface::kPostLoadGame:
            //logger::info("Game load detected. Reloading Timed Dialogue Options settings from INI file...");            
            break;
    }
}

extern "C" DLLEXPORT bool SKSEAPI SKSEPlugin_Load(const SKSE::LoadInterface* a_skse) {
    
    SetupLog();
    logger::info("Log setup complete. SKSEPlugin_Load started.");
    logger::info("Initializing SKSE...");
    SKSE::Init(a_skse);
    logger::info("SKSE initialization complete.");

    logger::info("Allocating trampoline...");
    SKSE::AllocTrampoline(128);
    logger::info("Trampoline allocation complete.");

    logger::info("Registering SKSE message listener...");
    auto* messaging = SKSE::GetMessagingInterface();
    if (!messaging || !messaging->RegisterListener("SKSE", MessageHandler)) {
        logger::critical("Could not register SKSE Message Listener!");
        return false;
    }
    logger::info("SKSE message listener registered.");
    
    logger::info("{} has loaded successfully.", Version::PROJECT);
    return true;
}