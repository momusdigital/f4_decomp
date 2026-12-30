// Functions of bspathfinding/PathFollowerStateKeepLastDirection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"

// @f4 0x142569090  bspathfinding/PathFollowerStateKeepLastDirection.cpp:65
namespace ns_PathFollowerStateKeepLastDirection_Update {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiUnknown00; // meaning unknown
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& src) : pPtr(src.pPtr) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiUnknown00);
    }
    ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiUnknown00))
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& src) {
        if (src.pPtr != pPtr) {
            T* previous = pPtr;
            if (src.pPtr)
                _InterlockedIncrement(&src.pPtr->uiUnknown00);
            pPtr = src.pPtr;
            if (previous && !_InterlockedDecrement(&previous->uiUnknown00))
                delete previous;
        }
        return *this;
    }
    T* pPtr;
};

template<unsigned N> class BSTSmallArrayHeapAllocator;
template<> class BSTSmallArrayHeapAllocator<4> {
public:
    unsigned uiUnknown00; // meaning unknown
    void* uiUnknown08; // meaning unknown
};


class BSPathingCell;
class BSNavmeshInfo;

class BSPathingStart : public BSPathingLocation {
public:
    float uiUnknown30; // meaning unknown
};

class BSPathingGoal {
public:
    NiPoint3 uiUnknown00; // meaning unknown
    float uiUnknown0C; // meaning unknown
    BSPathingLocation uiUnknown10; // meaning unknown
    float uiUnknown40; // meaning unknown
    float uiUnknown44; // meaning unknown
    float uiUnknown48; // meaning unknown
};

class BSPathingAvoidNodeArray;
class BSPathingRestrictions {
public:
    BSPathingAvoidNodeArray* uiUnknown00; // meaning unknown
    float uiUnknown08; // meaning unknown
    float uiUnknown0C; // meaning unknown
    float uiUnknown10; // meaning unknown
    float uiUnknown14; // meaning unknown
};



class MovementActorAvoidanceParameters {
public:
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<4>> uiUnknown00; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
static_assert(offsetof(BSPathingRequest, spDefaultParameters) == 0x100, "request layout");
struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    const BSTSmartPointer<BSPathingRequest> spRequest;
};

struct MovementTweenerAgentOutputData;
struct ICheckEndReachedFunctor {
    virtual ~ICheckEndReachedFunctor();
    virtual bool UnknownVirtual08(const PathFollowerStateUpdateData&) const;
};

class MovementVector {
public:
    enum TYPE : int {};
    void SetDirection(const NiPoint3&);
    MovementVector(TYPE type, const NiPoint3& direction, float speed) : uiUnknown10(speed) {
        if (type == 0)
            static_cast<NiPoint3&>(uiUnknown00) = direction;
        else if (type == 1)
            SetDirection(direction);
    }
    MovementVector(const MovementVector& rhs)
        : uiUnknown00(rhs.uiUnknown00), uiUnknown10(rhs.uiUnknown10) {}
    NiPoint3A uiUnknown00; // meaning unknown
    float uiUnknown10; // meaning unknown
};

template<class T> struct WeightedModifier;
template<> struct WeightedModifier<NiPoint3> {
    float uiUnknown00; // meaning unknown
    NiPoint3 uiUnknown04; // meaning unknown
    WeightedModifier& operator=(const WeightedModifier& other) {
        uiUnknown00 = other.uiUnknown00;
        uiUnknown04.x = other.uiUnknown04.x;
        uiUnknown04.y = other.uiUnknown04.y;
        uiUnknown04.z = other.uiUnknown04.z;
        return *this;
    }
};

template<> struct WeightedModifier<MovementVector> {
    float uiUnknown00; // meaning unknown
    MovementVector uiUnknown10; // meaning unknown
};

template<> struct WeightedModifier<BSTSmartPointer<IMovementParameters>> {
    float uiUnknown00; // meaning unknown
    BSTSmartPointer<IMovementParameters> uiUnknown08; // meaning unknown
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
    WeightedModifier<MovementVector> Translation;
    WeightedModifier<NiPoint3> Angle;
    WeightedModifier<BSTSmartPointer<IMovementParameters>> spParameters;
};

class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    enum PATH_FOLLOWER_STATE_RESULT : int {};
};

class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData&, MovementPlannerAgentReturnDataSmallDelta&, MovementTweenerAgentOutputData&);
    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};
extern const float real_3f800000;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

// src: PC_PDB_2019 0x142569090
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT PathFollowerStateKeepLastDirection::Update(const PathFollowerStateUpdateData& arData, MovementPlannerAgentReturnDataSmallDelta& arReturnPlannerData, MovementTweenerAgentOutputData&)
{
    const MovementVector movement(static_cast<MovementVector::TYPE>(0), LastDirectionEuler, fLastSpeed);
    WeightedModifier<MovementVector> translation = { real_3f800000, movement };
    arReturnPlannerData.Translation = translation;
    WeightedModifier<NiPoint3> angle = { 0.5f, NiPoint3_INFINITY_POINT3 };
    arReturnPlannerData.Angle = angle;
    if (arData.spRequest.pPtr) {
        WeightedModifier<BSTSmartPointer<IMovementParameters>> parameters = {
            1.0f, arData.spRequest.pPtr->spDefaultParameters
        };
        arReturnPlannerData.spParameters = parameters;
    }
    return pCheckEndReachedFunctor && pCheckEndReachedFunctor->UnknownVirtual08(arData)
        ? static_cast<PATH_FOLLOWER_STATE_RESULT>(1)
        : static_cast<PATH_FOLLOWER_STATE_RESULT>(0);
}
}   // namespace ns_PathFollowerStateKeepLastDirection_Update
