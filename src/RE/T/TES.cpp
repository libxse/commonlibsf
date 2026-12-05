#include "RE/T/TES.h"

#include <exception>

namespace RE
{
	namespace
	{
		using ReferenceCallback = std::function<BSContainer::ForEachResult(const NiPointer<TESObjectREFR>&)>;

		struct RadiusVisitor
		{
			RadiusVisitor(const NiPoint3A& a_origin, float a_radius, const ReferenceCallback& a_callback) :
				origin(std::addressof(a_origin)),
				radius(a_radius),
				radiusSquared(a_radius * a_radius),
				callback(a_callback)
			{}

			virtual ~RadiusVisitor() = default;

			virtual BSContainer::ForEachResult Visit(const NiPointer<TESObjectREFR>& a_ref) noexcept
			{
				try {
					return callback(a_ref);
				} catch (...) {
					error = std::current_exception();
					return BSContainer::ForEachResult::kStop;
				}
			}

			const NiPoint3A*         origin;
			float                    radius;
			float                    radiusSquared;
			bool                     pointDistance{ true };
			bool                     xyOnly{ false };
			const ReferenceCallback& callback;
			std::exception_ptr       error;
		};
		static_assert(offsetof(RadiusVisitor, origin) == 0x08);
		static_assert(offsetof(RadiusVisitor, radius) == 0x10);
		static_assert(offsetof(RadiusVisitor, radiusSquared) == 0x14);
		static_assert(offsetof(RadiusVisitor, pointDistance) == 0x18);
		static_assert(offsetof(RadiusVisitor, xyOnly) == 0x19);
	}

	void TES::ForEachReferenceInRange(const NiPoint3A& a_origin, float a_radius, ReferenceCallback a_callback) const
	{
		RadiusVisitor visitor(a_origin, a_radius, a_callback);
		auto*         visitorPtr = std::addressof(visitor);

		using func_t = BSContainer::ForEachResult (*)(const TES*, RadiusVisitor* const*, const NiPoint3A*, float);
		static REL::Relocation<func_t> func{ ID::TES::ForEachReferenceInRange };
		func(this, std::addressof(visitorPtr), std::addressof(a_origin), a_radius);

		if (visitor.error) {
			std::rethrow_exception(visitor.error);
		}
	}
}
