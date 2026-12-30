// MovementAgentActorAvoider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryActorAvoidance.h"
#include "types/MovementAgent.h"
#include "types/MovementAvoidancePriority.h"

struct AvoidActorInfo;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;

class BSFixedString;
class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance
{
public:
    virtual ~MovementAgentActorAvoider();
    virtual void Init(BSPathingStreamRead &);
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    void UpdateAvoidActors(float);
    bool IsActorOverlappingPath(const AvoidActorInfo &) const;

    unsigned int MyID;   // 0x30
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x38
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x40
    BSTArray<AvoidActorInfo,BSTArrayHeapAllocator> AvoidActorsA;   // 0x48
    MovementAvoidancePriority Priority;   // 0x60
    int eState;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x70
