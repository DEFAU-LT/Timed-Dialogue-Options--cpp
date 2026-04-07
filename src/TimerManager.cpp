#include "TimerManager.h"
#include "ConfigManager.h"
#include "PrismaUI_API.h"

extern PRISMA_UI_API::IVPrismaUI1* PrismaUI;
extern PrismaView g_TimedDialogueView;

void TimerManager::InstallHook() {
    
    auto vtableID = RE::DialogueMenu::VTABLE;
    REL::Relocation<std::uintptr_t> vTable(vtableID[0]);
    
    _AdvanceMovie = vTable.write_vfunc(0x05, Hook_AdvanceMovie);
    
    logger::info("TimerManager: AdvanceMovie hook installed successfully.");
}

void TimerManager::Reset() {
    StopTimer();
    lastSeenFormID = 0;
}

void TimerManager::StartTimer(float a_duration) {
    fTargetTime = a_duration;
    fTimeElapsed = 0.0f;
    bIsTimerActive = true;

    if (PrismaUI && g_TimedDialogueView) {
        std::string durationStr = std::to_string(a_duration);
        PrismaUI->InteropCall(g_TimedDialogueView, "startTimerUI", durationStr.c_str());
    }
}

void TimerManager::StopTimer() {
    if (bIsTimerActive) {
        bIsTimerActive = false;
        fTimeElapsed = 0.0f;
        lastSeenFormID = 0;

        if (PrismaUI && g_TimedDialogueView) {
            PrismaUI->InteropCall(g_TimedDialogueView, "stopTimerUI", "");
        }
    }
}

void TimerManager::NotifyTopicChanged(RE::FormID a_formID) {
    if (a_formID != lastSeenFormID) {
        lastSeenFormID = a_formID;

        auto& timedTopics = ConfigManager::GetSingleton()->timedTopics;
        auto it = timedTopics.find(a_formID);
        
        if (it != timedTopics.end()) {
            float duration = it->second * ConfigManager::GetSingleton()->fGlobalTimerMultiplier;
            logger::info("Timed Topic Matched! FormID: {:X} — Starting timer for {} seconds.", a_formID, duration);
            StartTimer(duration);
        } else {
            StopTimer();
        }
    }
}

void TimerManager::Hook_AdvanceMovie(RE::IMenu* a_this, float a_interval, std::uint32_t a_currentTime) {
    
    _AdvanceMovie(a_this, a_interval, a_currentTime);

    auto timer = GetSingleton();
    auto topicManager = RE::MenuTopicManager::GetSingleton();

    if (topicManager && topicManager->currentTopicInfo) {
        RE::FormID currentFormID = topicManager->currentTopicInfo->GetFormID();

        if (currentFormID != timer->lastSeenFormID) {
            timer->lastSeenFormID = currentFormID;

            if (ConfigManager::GetSingleton()->bDebugMode) {
                logger::info("DEBUG [Runtime]: NPC is speaking. FormID: {:X}", currentFormID);
            }

            if (!ConfigManager::GetSingleton()->bEnabled) {
                timer->StopTimer();
                return;
            }

            auto& timedTopics = ConfigManager::GetSingleton()->timedTopics;
            auto it = timedTopics.find(currentFormID);

            if (it != timedTopics.end()) {
                float duration = it->second * ConfigManager::GetSingleton()->fGlobalTimerMultiplier;
                logger::info("Timed Topic Matched! FormID: {:X} — Starting timer for {} seconds.", currentFormID, duration);
                timer->StartTimer(duration);
            } else {
                timer->StopTimer();
            }
        }
    }

    if (timer->bIsTimerActive) {
        timer->fTimeElapsed += a_interval;

        if (timer->fTimeElapsed >= timer->fTargetTime) {
            timer->StopTimer(); 
            logger::info("TimerManager: Time is up! Forcing selection.");

            if (a_this->uiMovie) {
                
                const char* indexPath = "_root.DialogueMenu_mc.TopicListHolder.List_mc.selectedIndex";
                const char* functionPath = "_root.DialogueMenu_mc.onSelectionClick";

                RE::GFxValue selectedIndex;
                bool hasIndex = a_this->uiMovie->GetVariable(&selectedIndex, indexPath);
                
                // If no index is selected default to the first option
                if (!hasIndex || !selectedIndex.IsNumber() || selectedIndex.GetNumber() < 0) {
                    RE::GFxValue defaultIndex(0);
                    a_this->uiMovie->SetVariable(indexPath, defaultIndex);
                }

                a_this->uiMovie->InvokeNoReturn(functionPath, nullptr, 0);
            }
        }
    }
}