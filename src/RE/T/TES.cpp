#include "RE/T/TES.h"

#include "RE/T/TESObjectCELL.h"
#include "RE/T/TESWorldSpace.h"

namespace RE
{
	void TES::ForEachReferenceInRange(const NiPoint3A& a_origin, float a_radius, std::function<BSContainer::ForEachResult(const NiPointer<TESObjectREFR>&)> a_callback) const
	{
		if (interiorCell) {
			interiorCell->ForEachReferenceInRange(a_origin, a_radius, std::move(a_callback));
			return;
		}

		{
			const BSAutoReadLock lock(gridLock);
			for (std::uint32_t i = 0; gridCells && i < gridCellCount; ++i) {
				const auto* entry = gridCells[i];
				if (!entry) {
					continue;
				}

				const auto state = (entry->state >> 28) & 7;
				if ((state != 3 && state != 4) || !entry->cell || !entry->cell->IsAttached()) {
					continue;
				}

				auto result = BSContainer::ForEachResult::kContinue;
				entry->cell->ForEachReferenceInRange(a_origin, a_radius, [&](const auto& a_ref) {
					result = a_callback(a_ref);
					return result;
				});
				if (result == BSContainer::ForEachResult::kStop) {
					return;
				}
			}
		}

		if (worldSpace) {
			if (auto* cell = worldSpace->GetPersistentCell(true)) {
				cell->ForEachReferenceInRange(a_origin, a_radius, std::move(a_callback));
			}
		}
	}
}
