#pragma once
#include "RE/B/BSTSmartPointer.h"

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class BSAnimationGraphManager;

	class __declspec(novtable) IAnimationGraphManagerHolder
	{
	public:
		SF_RTTI(IAnimationGraphManagerHolder);

		virtual ~IAnimationGraphManagerHolder();  // 00

		// add
		// Allows a handled event to be reported to the graph's BSAnimationGraphEvent sinks.
		virtual bool          NotifyAnimationGraphImpl(const BSFixedString& a_eventName, bool a_notifyGraphEventSinks = true);                                    // 01
		virtual void          Unk_02();                                                                                                                           // 02
		virtual bool          GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);                                             // 03
		virtual void          Unk_04();                                                                                                                           // 04
		virtual void          Unk_05();                                                                                                                           // 05
		virtual void          Unk_06();                                                                                                                           // 06
		virtual bool          UnkFlag();                                                                                                                          // 07 - [Actor/Player: checks that flag 128 is not set on *(this + 0x448)] [Ref: Always False]
		virtual void          Unk_08();                                                                                                                           // 08
		virtual void          Unk_09();                                                                                                                           // 09
		virtual void          Unk_0A();                                                                                                                           // 0A
		virtual void          Unk_0B();                                                                                                                           // 0B
		virtual void          Unk_0C();                                                                                                                           // 0C
		virtual void          Unk_0D();                                                                                                                           // 0D
		virtual std::uint32_t GetGraphVariableCacheSize() const { return 0; }                                                                                     // 0E
		virtual void          Unk_0F();                                                                                                                           // 0F
		virtual void          Unk_10();                                                                                                                           // 10
		virtual bool          ShouldUpdateAnimation();                                                                                                            // 11
		virtual bool          GetGraphVariableImplFloat(const BSFixedString& a_variable, float& a_out) const;                                                     // 12
		virtual bool          GetGraphVariableImplInt(const BSFixedString& a_variable, std::int32_t& a_out) const;                                                // 13
		virtual bool          GetGraphVariableImplBool(const BSFixedString& a_variable, bool& a_out) const;                                                       // 14
		virtual void          PreUpdateAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const { return; }   // 15
		virtual void          PostUpdateAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const { return; }  // 16
		virtual void          PreLoadAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) { return; }           // 17
		virtual void          PostLoadAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) { return; }          // 18

		// Both setters update the holder's graphs. Passing true also visits its dependent managers.
		// A missing variable can still return true. Use the matching getter to verify its value.
		bool SetGraphVariableFloat(const BSFixedString& a_variable, float a_value, bool a_includeDependentManagers = false)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetGraphVariableFloat);
			static REL::Relocation<func_t> func{ ID::IAnimationGraphManagerHolder::SetGraphVariableFloat };
			return func(this, a_variable, a_value, a_includeDependentManagers);
		}

		bool SetGraphVariableInt(const BSFixedString& a_variable, std::int32_t a_value, bool a_includeDependentManagers = false)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetGraphVariableInt);
			static REL::Relocation<func_t> func{ ID::IAnimationGraphManagerHolder::SetGraphVariableInt };
			return func(this, a_variable, a_value, a_includeDependentManagers);
		}
	};
	static_assert(sizeof(IAnimationGraphManagerHolder) == 0x8);
}
