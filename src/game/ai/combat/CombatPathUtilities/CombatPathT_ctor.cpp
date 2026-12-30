#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathRequestMultiGoal.h"
#include "types/CombatPathDestinationLocations.h"


// Covered combat path with multiple goals and a list of destination locations.  src: RTTI (vtable/class key)
template <class TPath, class TRequest, class TDestination>
class CombatPathT {
public:
    virtual void slot0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t destinationsVftable;  // +0x78
    uint64_t destinations;         // +0x80
};

void CombatCoveredPath_ctor_Actor(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>* self, void* a2, void* a4);
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* self, void* source);

inline void* operator new(size_t, void* place) { return place; }

// Constructs a multi-goal covered path over a set of destination locations.  src: RTTI (vtable of CombatPathT)
typedef CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> MultiGoalCoveredPath;

MultiGoalCoveredPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(MultiGoalCoveredPath* self, void* apActor, void* arDestination, void* aParameters)
{
    CombatCoveredPath_ctor_Actor(self, apActor, aParameters);
    self->destinationsVftable = 0;
    BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(&self->destinations, arDestination);
    new (self) MultiGoalCoveredPath();
    return self;
}
