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

		const float minX = a_origin.x - a_radius;
		const float maxX = a_origin.x + a_radius;
		const float minY = a_origin.y - a_radius;
		const float maxY = a_origin.y + a_radius;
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

				constexpr float cellSize = 100.0F;
				const auto*     exterior = entry->cell->IsExterior() ? entry->cell->cellData.exterior : nullptr;
				const auto      cellMin = exterior ? exterior->worldOrigin : NiPoint2{};
				if (!(cellMin.x < maxX && cellMin.x + cellSize > minX &&
						cellMin.y < maxY && cellMin.y + cellSize > minY)) {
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
