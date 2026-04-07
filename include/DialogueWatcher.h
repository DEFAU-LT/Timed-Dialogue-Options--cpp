#pragma once
#include "PCH.h"
#include "Utility.h"

namespace RE {
    struct TESTopicInfoEvent {
        void* speaker;             // 00: speaker pointer
        RE::FormID topicInfoID;    // 08: formID
        bool isStarting;           // 0C: true when NPC starts speaking.
    };
}


class DialogueWatcher : 
public RE::BSTEventSink<RE::MenuOpenCloseEvent>,
public RE::BSTEventSink<RE::TESTopicInfoEvent>
{
public:
    static DialogueWatcher* GetSingleton() {
        static DialogueWatcher singleton;
        return &singleton;
    }

    static void Register();

    RE::BSEventNotifyControl ProcessEvent(const RE::MenuOpenCloseEvent* a_event, [[maybe_unused]] RE::BSTEventSource<RE::MenuOpenCloseEvent>* a_eventSource) override;
    RE::BSEventNotifyControl ProcessEvent(const RE::TESTopicInfoEvent* a_event, [[maybe_unused]] RE::BSTEventSource<RE::TESTopicInfoEvent>* a_eventSource) override;

private:
    DialogueWatcher() = default;
    ~DialogueWatcher() = default;
    DialogueWatcher(const DialogueWatcher&) = delete;
    DialogueWatcher& operator=(const DialogueWatcher&) = delete;
};