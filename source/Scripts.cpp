#include "Scripts.h"

namespace Scripts
{
    Events* Events::GetSingleton()
    {
        static Events singleton;

        return std::addressof(singleton);
    }

    void Events::Register()
    {
        const auto events = RE::ScriptEventSourceHolder::GetSingleton();

        if (!events) {
            return;
        }

        events->GetEventSource<RE::TESQuestStartStopEvent>()->AddEventSink(GetSingleton());

        INFO("Scripts::Events::Register ~ Registered for TESQuestStartStopEvent");
    }

    void Events::Unregister()
    {
        const auto events = RE::ScriptEventSourceHolder::GetSingleton();

        if (!events) {
            return;
        }

        events->GetEventSource<RE::TESQuestStartStopEvent>()->RemoveEventSink(GetSingleton());

        INFO("Scripts::Events::Unregister ~ Unregistered for TESQuestStartStopEvent");
    }

    EventResult Events::ProcessEvent(const RE::TESQuestStartStopEvent* Event, RE::BSTEventSource<RE::TESQuestStartStopEvent>*)
    {
        if (!Event) {
            return EventResult::kContinue;
        }

        const auto data_handler = RE::TESDataHandler::GetSingleton();

        if (!data_handler) {
            return EventResult::kContinue;
        }

        const auto REQ_Quest_Installation = data_handler->LookupFormID(0xAD3AF6, "Requiem.esp");

        if (REQ_Quest_Installation == Event->formID) {
            if (!Event->started) {
                Scripts::Disable();

                Unregister();
            }
        }

        return EventResult::kContinue;
    }
}