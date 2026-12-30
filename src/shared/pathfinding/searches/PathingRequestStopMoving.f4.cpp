// Functions of shared/pathfinding/searches/PathingRequestStopMoving in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "shared/IBSTCreator.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"

// @f4 0x140798ff0  bssystem/bstcreatefactory.h:110
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingAvoidNodeArray;



struct BSPathingRequest {
    const void* vtable;
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*);

class PathingRequest : public BSPathingRequest {
protected:
    PathingRequest() { PathingRequest_ctor(this); }
    ~PathingRequest();
};
extern const void* const PathingRequestStopMoving_vftable[];

class PathingRequestStopMoving : public PathingRequest {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    PathingRequestStopMoving()
    {
        vtable = PathingRequestStopMoving_vftable;
        BSPathingGoal& goal = Goal;
        goal.Location.uiClientData &= ~1;
        goal.Location.uiClientData |= 2;
        goal.fGoalRadius = FLT_MAX;
        ActorAttributes.uiFlags |= 0x200;
    }
};

template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x140798ff0
BSPathingRequest* BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::Create() const
{
    return new PathingRequestStopMoving;
}
