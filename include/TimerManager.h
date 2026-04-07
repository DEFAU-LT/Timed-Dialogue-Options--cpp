#pragma once
#include "PCH.h"
#include "Utility.h"

class TimerManager {
public:
    static TimerManager* GetSingleton() {
        static TimerManager singleton;
        return &singleton;
    }

    static void InstallHook();

    void StartTimer(float a_duration);
    void StopTimer();
    void Reset();
    void NotifyTopicChanged(RE::FormID a_formID);

    bool IsTimerActive() const { return bIsTimerActive; }

private:
    TimerManager() = default;
    ~TimerManager() = default;
    TimerManager(const TimerManager&) = delete;
    TimerManager& operator=(const TimerManager&) = delete;

    
    static void Hook_AdvanceMovie(RE::IMenu* a_this, float a_interval, std::uint32_t a_currentTime);
    
    static inline REL::Relocation<decltype(&Hook_AdvanceMovie)> _AdvanceMovie;

    bool bIsTimerActive = false;
    float fTimeElapsed = 0.0f;
    float fTargetTime = 0.0f;
    RE::FormID lastSeenFormID = 0;
};