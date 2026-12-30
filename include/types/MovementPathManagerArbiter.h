// MovementPathManagerArbiter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementQueryPathingState.h"
#include "types/IMovementSetGoal.h"
#include "types/MovementArbiter.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
class IMovementPathManagerDataTracker;
struct MovementPathManagerUpdateData;

class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    // src: PC_PDB_2019
    enum PATH_MANAGER_STATE
    {
        PATH_MANAGER_STATE_IDLE,
        PATH_MANAGER_STATE_BUILDING_PATH,
        PATH_MANAGER_STATE_PROCESSING_PATH,
        PATH_MANAGER_STATE_COMPLETE,
        PATH_MANAGER_STATE_COUNT,
    };

    virtual ~MovementPathManagerArbiter();
    static const BSFixedString &QClassArbiterType();
    virtual void ClearGoal();
    void Update(const MovementPathManagerUpdateData &);
    void UpdateBuildingPath(const MovementPathManagerUpdateData &);
    void UpdateProcessingPath(const MovementPathManagerUpdateData &);
    void SetStaticPathState(bool);
    void CompletePath();
    void ClearPath(bool);

    BSTArray<IMovementPathManagerAgent *,BSTArrayHeapAllocator> pAgentsA;   // 0x28
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x40
    int eState;   // 0x48
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x58
    __declspec(align(8)) uint8_t spMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x60
    BSReadWriteLock Lock;   // 0x68
    unsigned int MyID;   // 0x70
    IMovementPathManagerDataTracker *pDataTracker;   // 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassArbiterSaveType();
    void ProcessAgentResult(int, bool &);
};   // 0x80
