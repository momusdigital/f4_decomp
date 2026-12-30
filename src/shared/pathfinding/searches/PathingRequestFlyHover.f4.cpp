// Functions of shared/pathfinding/searches/PathingRequestFlyHover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/IMovementParameters.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/PathingRequest.h"

// @f4 0x140793ca0  shared/pathfinding/searches/PathingRequestFlyHover.cpp:25
namespace ns_PathingRequestFlyHover_ctor {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
template<class T> struct RequestPointer { T* pObject; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSPathingAvoidNodeArray;
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
class TESIdleForm;
class PathingRequestFly : public PathingRequest {
public:
    unsigned int hRef;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;
    PathingRequestFly();
};
extern NiPoint3 NiPoint3_ZERO;
class PathingRequestFlyHover : public PathingRequestFly {
public:
    NiPoint3 HoverLocation;
    RequestArray<BSPathingGoal> ProspectiveGoalsA;
    PathingRequestFlyHover();
    virtual ~PathingRequestFlyHover();
};
static_assert(sizeof(PathingRequestFly) == 352, "PathingRequestFly layout");
// src: PC_PDB_2019 0x140793ca0
PathingRequestFlyHover::PathingRequestFlyHover() : HoverLocation(NiPoint3_ZERO) {}
}   // namespace ns_PathingRequestFlyHover_ctor

// @f4 0x140794940  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A point.  src: PC_PDB_2019 (layout)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A place on the navmeshes.  src: PC_PDB_2019 BSPathingLocation (layout), f4decomp_symbols.json (copy constructor)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path search should end.  src: PC_PDB_2019 BSPathingGoal (layout)
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// A BSTArray<BSPathingGoal, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::Add  src: PC_PDB_2019 0x140794940
    uint32_t BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(const BSPathingGoal& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown_Array::BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(const BSPathingGoal& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingGoal));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BSPathingGoal*>(data) + index) BSPathingGoal(aValue);
    }
    return index;
}

}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add

// @f4 0x140794ac0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ConstructDefaultItems {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

extern void BSPathingLocation_ctor(BSPathingLocation*);
class BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
public:
    BSPathingGoal() : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(FLT_MAX) {
        BSPathingLocation_ctor(&Location);
        fZDelta = FLT_MAX;
        fGoalRadius = FLT_MAX;
        fNormalizedSpeedAtGoal = 0.0f;
        Location.uiClientData = 0;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};
template<>
// src: PC_PDB_2019 0x140794ac0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    BSPathingGoal* next = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingGoal;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ConstructDefaultItems
