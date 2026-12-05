#pragma once

#include "RE/B/BSContainer.h"
#include "RE/B/BSLock.h"
#include "RE/B/BSTEvent.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	namespace BSResource::Archive2
	{
		class StreamOpenedEvent;
	}

	class NiPoint3A;
	class Sky;
	class TESActorBase;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESWorldSpace;

	struct PositionPlayerEvent;

	class __declspec(novtable) TES :
		public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,  // 000
		public BSTEventSink<PositionPlayerEvent>                       // 008
	{
	public:
		SF_RTTI_VTABLE(TES);

		struct GridCellEntry
		{
			std::byte      pad00[0x14];  // 00
			std::uint32_t  state;        // 14
			std::byte      pad18[0x18];  // 18
			TESObjectCELL* cell;         // 30
		};
		static_assert(offsetof(GridCellEntry, state) == 0x14);
		static_assert(offsetof(GridCellEntry, cell) == 0x30);

		virtual ~TES();  // 00

		// override (BSTEventSink<BSResource::Archive2::StreamOpenedEvent>)
		BSEventNotifyControl ProcessEvent(const BSResource::Archive2::StreamOpenedEvent& a_event, BSTEventSource<BSResource::Archive2::StreamOpenedEvent>* a_eventSource) override;  // 01 - { return BSEventNotifyControl::kContinue; }

		// override (BSTEventSink<PositionPlayerEvent>)
		BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& a_event, BSTEventSource<PositionPlayerEvent>* a_eventSource) override;  // 01

		[[nodiscard]] static TES* GetSingleton()
		{
			static REL::Relocation<TES**> singleton{ ID::TES::Singleton };
			return *singleton;
		}

		void ForEachReferenceInRange(const NiPoint3A& a_origin, float a_radius, std::function<BSContainer::ForEachResult(const NiPointer<TESObjectREFR>&)> a_callback) const;

		std::uint16_t GetDeadCount(TESActorBase* a_actorBase)
		{
			using func_t = decltype(&TES::GetDeadCount);
			static REL::Relocation<func_t> func{ ID::TES::GetDeadCount };
			return func(this, a_actorBase);
		}

		// members
		std::byte               pad010[0x20];   // 010
		GridCellEntry**         gridCells;      // 030
		std::byte               pad038[0xC];    // 038
		std::uint32_t           gridCellCount;  // 044
		std::byte               pad048[0x8];    // 048
		mutable BSReadWriteLock gridLock;       // 050
		std::byte               pad058[0x90];   // 058
		TESObjectCELL*          interiorCell;   // 0E8
		std::byte               pad0F0[80];     // 0F0
		Sky*                    sky;            // 140
		std::byte               pad148[64];     // 148
		TESWorldSpace*          worldSpace;     // 188
		void*                   unk190;         // 190
	};
	static_assert(offsetof(TES, gridCells) == 0x30);
	static_assert(offsetof(TES, gridCellCount) == 0x44);
	static_assert(offsetof(TES, gridLock) == 0x50);
	static_assert(offsetof(TES, interiorCell) == 0xE8);
	static_assert(offsetof(TES, sky) == 0x140);
	static_assert(offsetof(TES, worldSpace) == 0x188);
}
