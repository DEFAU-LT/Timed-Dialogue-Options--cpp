#include "DialogueWatcher.h"
#include "ConfigManager.h"
#include "TimerManager.h"

void DialogueWatcher::Register() {
    auto ui = RE::UI::GetSingleton();
    if (ui) {
        ui->AddEventSink<RE::MenuOpenCloseEvent>(GetSingleton());
        SKSE::log::info("DialogueWatcher registered to UI events.");
    }
    auto scriptEvents = RE::ScriptEventSourceHolder::GetSingleton();
    if (scriptEvents) {
        scriptEvents->AddEventSink<RE::TESTopicInfoEvent>(GetSingleton());
    }
    SKSE::log::info("DialogueWatcher registered to script events.");
}

RE::BSEventNotifyControl DialogueWatcher::ProcessEvent(const RE::MenuOpenCloseEvent* a_event, [[maybe_unused]] RE::BSTEventSource<RE::MenuOpenCloseEvent>* a_eventSource) {
    if (!a_event || !ConfigManager::GetSingleton()->bEnabled) {
        return RE::BSEventNotifyControl::kContinue;
    }

    if (a_event->menuName == RE::DialogueMenu::MENU_NAME) {
        if (!a_event->opening) {
            TimerManager::GetSingleton()->Reset();
        }
    }

    return RE::BSEventNotifyControl::kContinue;
}

RE::BSEventNotifyControl DialogueWatcher::ProcessEvent(const RE::TESTopicInfoEvent* a_event, RE::BSTEventSource<RE::TESTopicInfoEvent>* a_eventSource) {
    if (!a_event || !ConfigManager::GetSingleton()->bEnabled) return RE::BSEventNotifyControl::kContinue;

    // isStarting == false means that the NPC just finished speaking...i think.
    if (!a_event->isStarting) {
        RE::FormID currentFormID = a_event->topicInfoID;
        
        if (ConfigManager::GetSingleton()->bDebugMode) {
            SKSE::log::info("DEBUG [Engine Event]: NPC finished speaking. FormID: {:X}", currentFormID);
        }

        
        TimerManager::GetSingleton()->NotifyTopicChanged(currentFormID);
    }

    return RE::BSEventNotifyControl::kContinue;
}