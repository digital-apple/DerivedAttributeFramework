#pragma once

#include "Settings.h"

namespace Scripts
{
	using EventResult = RE::BSEventNotifyControl;

	class Events final : public RE::BSTEventSink<RE::TESQuestStartStopEvent>
	{
	public:
		static Events* GetSingleton();
		static void Register();
		static void Unregister();

	private:
		EventResult ProcessEvent(const RE::TESQuestStartStopEvent* Event, RE::BSTEventSource<RE::TESQuestStartStopEvent>*) override;

		Events() = default;
		Events(const Events&) = delete;
		Events(Events&&) = delete;

		~Events() override = default;

		Events& operator=(const Events&) = delete;
		Events& operator=(Events&&) = delete;
	};

	inline static void Disable()
	{
		const auto data_handler = RE::TESDataHandler::GetSingleton();

		if (!data_handler) {
			ERROR("Scripts::Disable ~ Failed to access TESDataHandler!");

			return;
		}

		const auto requiem_loaded = data_handler->GetLoadedModIndex("Requiem.esp");

		if (!requiem_loaded.has_value()) {
			INFO("Scripts::Disable ~ Requiem.esp was not found... Ignoring request");

			return;
		}

		const auto REQ_CoreScripts_AttributeSystem = data_handler->LookupForm<RE::TESQuest>(0xAD3B24, "Requiem.esp");

		if (!REQ_CoreScripts_AttributeSystem) {
			ERROR("Scripts::Disable ~ Failed to find Quest <REQ_CoreScripts_AttributeSystem>!");

			return;
		}

		const auto VM = RE::BSScript::Internal::VirtualMachine::GetSingleton();

		if (!VM) {
			ERROR("Scripts::Disable ~ Failed to access the Virtual Machine!");

			return;
		}

		REQ_CoreScripts_AttributeSystem->Stop();

		RE::BGSBaseAlias* AttributeSystem = nullptr;

		for (std::uint32_t i = 0; i < REQ_CoreScripts_AttributeSystem->aliases.size(); i++) {
			const auto& alias = REQ_CoreScripts_AttributeSystem->aliases[i];

			if (alias && alias->aliasName == "AttributeSystem") {
				AttributeSystem = alias;
			}
		}

		if (!AttributeSystem) {
			ERROR("Scripts::Disable ~ Failed to find Reference Alias: <AttributeSystem>!");

			return;
		}

		const auto handle_policy = VM->GetObjectHandlePolicy();
		auto handle = handle_policy ? handle_policy->GetHandleForObject(AttributeSystem->GetVMTypeID(), AttributeSystem) : RE::VMHandle{};

		if (!handle) {
			return;
		}

		RE::BSTSmartPointer<RE::BSScript::Object> REQ_AttributeSystem;

		if (VM->FindBoundObject(handle, "REQ_AttributeSystem", REQ_AttributeSystem)) {
			VM->UnbindObject(REQ_AttributeSystem);

			INFO("Scripts::Disable ~ Unbound REQ_AttributeSystem!");
		}
	}
}